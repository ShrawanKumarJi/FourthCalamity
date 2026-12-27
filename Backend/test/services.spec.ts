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
