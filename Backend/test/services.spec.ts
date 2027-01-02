import { describe, it } from 'node:test';
import assert from 'node:assert/strict';
import { ConflictException, ForbiddenException } from '@nestjs/common';
import { AuthService } from '../src/auth/auth.service';
import { InventoryService, InventoryRow } from '../src/inventory/inventory.service';
import { ShardsService, ShardHeartbeat } from '../src/world/shards.service';
import type { DatabaseService } from '../src/persistence/database.service';
import type { RedisService } from '../src/persistence/redis.service';

describe('AuthService', () => {
  it('blocks dev-login when NODE_ENV=production', async () => {
    const prevEnv = process.env.NODE_ENV;
    process.env.NODE_ENV = 'production';
    try {
      const service = new AuthService({} as DatabaseService, {} as RedisService);
      await assert.rejects(() => service.devLogin('eos:user-1'), ForbiddenException);
    } finally {
      process.env.NODE_ENV = prevEnv;
    }
  });

  it('upserts account and stores session in Redis', async () => {
    const prevEnv = process.env.NODE_ENV;
    process.env.NODE_ENV = 'development';
    let storedKey = '';
    const db = {
      query: async () => ({
        rows: [{ id: 'acc-1', provider_id: 'eos:user-1', created_at: '2026-01-01T00:00:00Z' }],
      }),
    } as unknown as DatabaseService;
    const redis = {
      setJson: async (key: string) => {
        storedKey = key;
      },
    } as unknown as RedisService;

    try {
      const service = new AuthService(db, redis);
      const res = await service.devLogin('eos:user-1');
      assert.equal(res.account.id, 'acc-1');
      assert.ok(res.sessionToken.length === 48);
      assert.equal(storedKey, `session:${res.sessionToken}`);
    } finally {
      process.env.NODE_ENV = prevEnv;
    }
  });

  it('verifies and revokes Redis-backed session tokens', async () => {
    const store = new Map<string, unknown>([
      ['session:tok-ok', { accountId: 'acc-1', providerId: 'eos:user-1' }],
    ]);
    const redis = {
      getJson: async (k: string) => store.get(k) ?? null,
      deleteKey: async (k: string) => (store.delete(k) ? 1 : 0),
    } as unknown as RedisService;

    const service = new AuthService({} as DatabaseService, redis);
    const verified = await service.verifySession('tok-ok');
    assert.equal(verified.accountId, 'acc-1');

    const out = await service.logout('tok-ok');
    assert.equal(out.revoked, true);
    await assert.rejects(() => service.verifySession('tok-ok'));
  });
});

describe('InventoryService', () => {
  it('rejects stacking a different item into an occupied slot', async () => {
    const existing: InventoryRow = {
      id: 'inv-1',
      character_id: 'char-1',
      item_id: 'scrap_metal',
      quantity: 5,
      slot_index: 0,
      metadata: {},
    };
    const db = {
      withTransaction: async (fn: (client: unknown) => Promise<unknown>) =>
        fn({
          query: async () => ({ rowCount: 1, rows: [existing] }),
        }),
    } as unknown as DatabaseService;

    const service = new InventoryService(db);
    await assert.rejects(
      () => service.addItem('char-1', 'water_bottle', 1, 0),
      ConflictException,
    );
  });

  it('stacks matching item quantity atomically', async () => {
    let calls = 0;
    const db = {
      withTransaction: async (fn: (client: unknown) => Promise<unknown>) =>
        fn({
          query: async (_sql: string, params: unknown[]) => {
            calls += 1;
            if (calls === 1) {
              return {
                rowCount: 1,
                rows: [
                  {
                    id: 'inv-1',
                    character_id: 'char-1',
                    item_id: 'scrap_metal',
                    quantity: 5,
                    slot_index: 0,
                    metadata: {},
                  },
                ],
              };
            }
            return {
              rowCount: 1,
              rows: [
                {
                  id: 'inv-1',
                  character_id: 'char-1',
                  item_id: 'scrap_metal',
                  quantity: 5 + Number(params[0]),
                  slot_index: 0,
                  metadata: {},
                },
              ],
            };
          },
        }),
    } as unknown as DatabaseService;

    const service = new InventoryService(db);
    const updated = await service.addItem('char-1', 'scrap_metal', 3, 0);
    assert.equal(updated.quantity, 8);
  });
});

describe('ShardsService', () => {
  it('prunes expired shards from the region set on lookup', async () => {
    const store = new Map<string, ShardHeartbeat>();
    const sets = new Map<string, Set<string>>();
    const removed: string[] = [];

    const redis = {
      setJson: async (key: string, val: ShardHeartbeat) => {
        store.set(key, val);
      },
      addToSet: async (key: string, member: string) => {
        if (!sets.has(key)) sets.set(key, new Set());
        sets.get(key)!.add(member);
      },
      getSetMembers: async (key: string) => [...(sets.get(key) ?? [])],
      getJson: async (key: string) => store.get(key) ?? null,
      removeFromSet: async (key: string, member: string) => {
        removed.push(member);
        sets.get(key)?.delete(member);
      },
    } as unknown as RedisService;

    const service = new ShardsService(redis);
    await service.recordHeartbeat({
      shardId: 'ashlands-a',
      regionId: 'ashlands',
      host: '127.0.0.1',
      port: 7777,
      playerCount: 4,
      maxPlayers: 32,
    });
    sets.get('shards:region:ashlands')!.add('ashlands-stale');

    const active = await service.listActiveByRegion('ashlands');
    assert.equal(active.length, 1);
    assert.equal(active[0].shardId, 'ashlands-a');
    assert.deepEqual(removed, ['ashlands-stale']);
  });
});

import { BadRequestException, NotFoundException } from '@nestjs/common';
import { TradesService } from '../src/economy/trades.service';
import { TransfersService, TransferTokenPayload } from '../src/world/transfers.service';

describe('TradesService', () => {
  it('rejects self-transfers immediately', async () => {
    const service = new TradesService({} as DatabaseService);
    await assert.rejects(
      () =>
        service.transferItem({
          idempotencyKey: 'tx-self-1',
          fromCharacterId: 'char-1',
          toCharacterId: 'char-1',
          itemId: 'scrap_metal',
          quantity: 1,
          targetSlotIndex: 0,
        }),
      BadRequestException,
    );
  });
});

describe('TransfersService', () => {
  it('allows claiming a single-use token only once', async () => {
    const tokens = new Map<string, TransferTokenPayload>();
    const db = {
      query: async () => ({ rowCount: 1, rows: [{ id: 'char-1', region_id: 'dead_cities' }] }),
    } as unknown as DatabaseService;
    const redis = {
      setJson: async (k: string, v: TransferTokenPayload) => {
        tokens.set(k, v);
      },
      consumeJson: async (k: string) => {
        const val = tokens.get(k) ?? null;
        tokens.delete(k);
        return val;
      },
    } as unknown as RedisService;

    const service = new TransfersService(db, redis);
    const { transferToken } = await service.prepareTransfer(
      'char-1',
      'ashlands-a',
      'dead_cities',
      { x: 1, y: 2, z: 3 },
    );

    const claimed = await service.claimTransfer(transferToken);
    assert.equal(claimed.destinationRegionId, 'dead_cities');
    await assert.rejects(() => service.claimTransfer(transferToken), NotFoundException);
  });
});

import { UnauthorizedException } from '@nestjs/common';
import type { ExecutionContext } from '@nestjs/common';
import type { Reflector } from '@nestjs/core';
import {
  extractBearerToken,
  parseCorsOriginOption,
  resolveAuthEnforcement,
  timingSafeKeyEquals,
} from '../src/auth/security-config';
import { IS_PUBLIC_KEY, REQUIRE_SERVER_KEY } from '../src/auth/public.decorator';
import { AuthenticatedRequest, SessionGuard } from '../src/auth/session.guard';

function makeContext(headers: Record<string, string>): { ctx: ExecutionContext; req: AuthenticatedRequest } {
  const req: AuthenticatedRequest = { headers };
  const ctx = {
    getHandler: () => () => undefined,
    getClass: () => class Dummy {},
    switchToHttp: () => ({ getRequest: () => req }),
  } as unknown as ExecutionContext;
  return { ctx, req };
}

function makeReflector(meta: Record<string, boolean>): Reflector {
  return {
    getAllAndOverride: (key: string) => meta[key] ?? false,
  } as unknown as Reflector;
}

describe('security-config & SessionGuard', () => {
  it('forces strict auth enforcement in production and supports timing-safe key check', () => {
    assert.equal(resolveAuthEnforcement({ NODE_ENV: 'production', AUTH_ENFORCEMENT: 'optional' }), 'strict');
    assert.equal(resolveAuthEnforcement({ NODE_ENV: 'development', AUTH_ENFORCEMENT: 'strict' }), 'strict');
    assert.equal(resolveAuthEnforcement({ NODE_ENV: 'development' }), 'optional');
    assert.equal(timingSafeKeyEquals('secret-123', 'secret-123'), true);
    assert.equal(timingSafeKeyEquals('secret-123', 'secret-124'), false);
    assert.equal(timingSafeKeyEquals('short', 'much-longer-key'), false);
    assert.equal(extractBearerToken('Bearer abc123'), 'abc123');
    assert.equal(extractBearerToken('Basic abc123'), undefined);
    assert.deepEqual(parseCorsOriginOption({ CORS_ALLOWED_ORIGINS: 'https://a.example, https://b.example' }), [
      'https://a.example',
      'https://b.example',
    ]);
    assert.equal(parseCorsOriginOption({ NODE_ENV: 'production' }), false);
  });

  it('allows @Public() routes without credentials even in strict mode', async () => {
    const prevAuth = process.env.AUTH_ENFORCEMENT;
    process.env.AUTH_ENFORCEMENT = 'strict';
    try {
      const guard = new SessionGuard(makeReflector({ [IS_PUBLIC_KEY]: true }), {} as AuthService);
      const { ctx } = makeContext({});
      assert.equal(await guard.canActivate(ctx), true);
    } finally {
      process.env.AUTH_ENFORCEMENT = prevAuth;
    }
  });

  it('rejects unauthenticated requests in strict mode and validates Bearer / X-Server-Key', async () => {
    const prevAuth = process.env.AUTH_ENFORCEMENT;
    const prevKey = process.env.BACKEND_SERVER_KEY;
    process.env.AUTH_ENFORCEMENT = 'strict';
    process.env.BACKEND_SERVER_KEY = 'srv-test-key-012345';

    const auth = {
      verifySession: async (token: string) => {
        if (token === 'valid-tok') return { accountId: 'acc-1', providerId: 'p-1' };
        throw new UnauthorizedException('Invalid token');
      },
    } as unknown as AuthService;

    try {
      // Missing credentials -> 401
      const userGuard = new SessionGuard(makeReflector({}), auth);
      await assert.rejects(() => userGuard.canActivate(makeContext({}).ctx), UnauthorizedException);

      // Valid Bearer token -> allowed on normal protected route
      const okBearer = makeContext({ authorization: 'Bearer valid-tok' });
      assert.equal(await userGuard.canActivate(okBearer.ctx), true);
      assert.equal(okBearer.req.fcAuthType, 'session');

      // Invalid Bearer token -> 401
      await assert.rejects(
        () => userGuard.canActivate(makeContext({ authorization: 'Bearer bad' }).ctx),
        UnauthorizedException,
      );

      // @RequireServerKey() rejects player Bearer token with 403
      const serverGuard = new SessionGuard(makeReflector({ [REQUIRE_SERVER_KEY]: true }), auth);
      await assert.rejects(
        () => serverGuard.canActivate(makeContext({ authorization: 'Bearer valid-tok' }).ctx),
        ForbiddenException,
      );

      // @RequireServerKey() rejects wrong X-Server-Key with 401
      await assert.rejects(
        () => serverGuard.canActivate(makeContext({ 'x-server-key': 'wrong-key' }).ctx),
        UnauthorizedException,
      );

      // @RequireServerKey() accepts matching X-Server-Key
      const okServer = makeContext({ 'x-server-key': 'srv-test-key-012345' });
      assert.equal(await serverGuard.canActivate(okServer.ctx), true);
      assert.equal(okServer.req.fcAuthType, 'server_key');
    } finally {
      process.env.AUTH_ENFORCEMENT = prevAuth;
      process.env.BACKEND_SERVER_KEY = prevKey;
    }
  });
});

import { FixedWindowRateLimiter } from '../src/common/rate-limiter.middleware';
import { resolveRequestId } from '../src/common/request-logger.middleware';

describe('RateLimiter & RequestLogger', () => {
  it('throttles requests past window limit and resets after window expires', () => {
    const limiter = new FixedWindowRateLimiter(10_000, 2);
    assert.equal(limiter.check('1.2.3.4', 1000).allowed, true);
    assert.equal(limiter.check('1.2.3.4', 1100).remaining, 0);
    const blocked = limiter.check('1.2.3.4', 1200);
    assert.equal(blocked.allowed, false);
    assert.ok(blocked.retryAfterSeconds >= 1);

    // Different IP is unaffected
    assert.equal(limiter.check('5.6.7.8', 1200).allowed, true);

    // Original IP resets after window expires
    assert.equal(limiter.check('1.2.3.4', 12_000).allowed, true);
  });

  it('preserves safe X-Request-Id headers and replaces unsafe ones', () => {
    assert.equal(resolveRequestId('req-abc_123.ok'), 'req-abc_123.ok');
    const generated = resolveRequestId('bad header with spaces\n\r');
    assert.match(generated, /^[0-9a-f-]{36}$/);
  });
});

import { createHmac, createSign, generateKeyPairSync } from 'crypto';
import { ServiceUnavailableException } from '@nestjs/common';
import { JwtVerifier } from '../src/auth/jwt-verifier';

function b64urlJson(obj: unknown): string {
  return Buffer.from(JSON.stringify(obj), 'utf8').toString('base64url');
}

function signHs256(header: unknown, payload: unknown, secret: string): string {
  const input = `${b64urlJson(header)}.${b64urlJson(payload)}`;
  const sig = createHmac('sha256', secret).update(input).digest('base64url');
  return `${input}.${sig}`;
}

function signRs256(header: unknown, payload: unknown, privateKeyPem: string): string {
  const input = `${b64urlJson(header)}.${b64urlJson(payload)}`;
  const signer = createSign('RSA-SHA256');
  signer.update(input);
  signer.end();
  return `${input}.${signer.sign(privateKeyPem, 'base64url')}`;
}

describe('JwtVerifier & AuthService.exchangeIdToken', () => {
  const now = 1_800_000_000;

  it('verifies valid HS256 JWT and enforces exp/iss/aud/alg rules', async () => {
    const secret = 'unit-test-hmac-secret-very-strong';
    const verifier = new JwtVerifier({
      hs256Secret: secret,
      issuer: 'https://auth.fourthcalamity.example',
      audience: 'fc-game-api',
      providerPrefix: 'eos',
    });

    const valid = signHs256(
      { alg: 'HS256', typ: 'JWT' },
      { sub: 'player-42', iss: 'https://auth.fourthcalamity.example', aud: 'fc-game-api', exp: now + 300 },
      secret,
    );
    const claims = await verifier.verify(valid, now);
    assert.equal(claims.sub, 'player-42');

    // Tampered signature
    await assert.rejects(() => verifier.verify(`${valid.slice(0, -2)}xx`, now), UnauthorizedException);

    // alg: none rejected
    const noneTok = `${b64urlJson({ alg: 'none' })}.${b64urlJson({ sub: 'p', exp: now + 300 })}.sig`;
    await assert.rejects(() => verifier.verify(noneTok, now), UnauthorizedException);

    // Expired token rejected
    const expired = signHs256(
      { alg: 'HS256' },
      { sub: 'p', iss: 'https://auth.fourthcalamity.example', aud: 'fc-game-api', exp: now - 120 },
      secret,
    );
    await assert.rejects(() => verifier.verify(expired, now), UnauthorizedException);

    // Missing exp rejected
    const noExp = signHs256(
      { alg: 'HS256' },
      { sub: 'p', iss: 'https://auth.fourthcalamity.example', aud: 'fc-game-api' },
      secret,
    );
    await assert.rejects(() => verifier.verify(noExp, now), UnauthorizedException);

    // Wrong issuer & audience rejected
    const badIss = signHs256({ alg: 'HS256' }, { sub: 'p', iss: 'https://evil', aud: 'fc-game-api', exp: now + 300 }, secret);
    await assert.rejects(() => verifier.verify(badIss, now), UnauthorizedException);

    const badAud = signHs256({ alg: 'HS256' }, { sub: 'p', iss: 'https://auth.fourthcalamity.example', aud: 'other', exp: now + 300 }, secret);
    await assert.rejects(() => verifier.verify(badAud, now), UnauthorizedException);
  });

  it('verifies RS256 JWT with RSA public key and rejects HS256 algorithm confusion', async () => {
    const { publicKey, privateKey } = generateKeyPairSync('rsa', { modulusLength: 2048 });
    const publicPem = publicKey.export({ type: 'spki', format: 'pem' }).toString();
    const privatePem = privateKey.export({ type: 'pkcs8', format: 'pem' }).toString();

    const verifier = new JwtVerifier({ publicKeyPem: publicPem, providerPrefix: 'eos' });
    const tok = signRs256({ alg: 'RS256', typ: 'JWT' }, { sub: 'eos-user-99', exp: now + 300 }, privatePem);
    const claims = await verifier.verify(tok, now);
    assert.equal(claims.sub, 'eos-user-99');

    // Attempted HS256 confusion using public PEM as HMAC secret must fail
    const confused = signHs256({ alg: 'HS256' }, { sub: 'attacker', exp: now + 300 }, publicPem);
    await assert.rejects(() => verifier.verify(confused, now), UnauthorizedException);
  });

  it('fails closed with 503 when no JWT verification source is configured', async () => {
    const unconfigured = new JwtVerifier({});
    await assert.rejects(() => unconfigured.verify('a.b.c', now), ServiceUnavailableException);
  });

  it('exchanges a verified JWT for a Redis session even when NODE_ENV=production', async () => {
    const prevEnv = process.env.NODE_ENV;
    process.env.NODE_ENV = 'production';
    const secret = 'prod-exchange-test-secret';
    const verifier = new JwtVerifier({ hs256Secret: secret, providerPrefix: 'eos' });
    let savedProvider = '';
    const db = {
      query: async (_sql: string, params: unknown[]) => {
        savedProvider = String(params[1]);
        return { rows: [{ id: 'acc-jwt-1', provider_id: savedProvider, created_at: '2026-01-01T00:00:00Z' }] };
      },
    } as unknown as DatabaseService;
    const redis = { setJson: async () => undefined } as unknown as RedisService;

    try {
      const auth = new AuthService(db, redis, verifier);
      const idToken = signHs256({ alg: 'HS256' }, { sub: 'abc-777', exp: Math.floor(Date.now() / 1000) + 300 }, secret);
      const out = await auth.exchangeIdToken(idToken);
      assert.equal(savedProvider, 'eos:abc-777');
      assert.equal(out.account.id, 'acc-jwt-1');
      assert.equal(out.sessionToken.length, 48);
    } finally {
      process.env.NODE_ENV = prevEnv;
    }
  });
});

describe('ShardsService presence', () => {
  it('stores presence in Redis, filters by region, and prunes expired members', async () => {
    const kv = new Map<string, unknown>();
    const sets = new Map<string, Set<string>>();
    const removed: string[] = [];
    const redis = {
      setJson: async (k: string, v: unknown) => { kv.set(k, v); },
      getJson: async (k: string) => (kv.has(k) ? kv.get(k) : null),
      addToSet: async (k: string, m: string) => {
        if (!sets.has(k)) sets.set(k, new Set());
        sets.get(k)!.add(m);
      },
      getSetMembers: async (k: string) => Array.from(sets.get(k) ?? []),
      removeFromSet: async (k: string, m: string) => {
        sets.get(k)?.delete(m);
        removed.push(m);
      },
    } as unknown as RedisService;

    const { ShardsService } = await import('../src/world/shards.service');
    const svc = new ShardsService(redis);
    await svc.upsertPresence({
      shardId: 'ashlands-local',
      characterId: 'char-1',
      displayName: 'Runner-1',
      regionId: 'ashlands',
      factionId: 'vanguard',
      x: 1, y: 0, z: 2,
    });
    await svc.upsertPresence({
      shardId: 'ashlands-local',
      characterId: 'char-2',
      displayName: 'Runner-2',
      regionId: 'broken_metro',
      factionId: 'genesis',
      x: 3, y: 0, z: 4,
    });
    // Simulate expired char-3 remaining in the member set
    sets.get('presence:members:ashlands-local')!.add('char-3');

    const ashlandsOnly = await svc.listPresence('ashlands-local', 'ashlands');
    assert.equal(ashlandsOnly.length, 1);
    assert.equal(ashlandsOnly[0].characterId, 'char-1');
    assert.deepEqual(removed, ['char-3']);

    const allActive = await svc.listPresence('ashlands-local');
    assert.equal(allActive.length, 2);
  });
});
