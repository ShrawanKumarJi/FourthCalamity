import { ForbiddenException, Inject, Injectable, Optional, UnauthorizedException } from '@nestjs/common';
import { randomUUID, randomBytes } from 'crypto';
import { DatabaseService } from '../persistence/database.service';
import { RedisService } from '../persistence/redis.service';
import { JwtVerifier, loadJwtConfigFromEnv } from './jwt-verifier';

export interface AccountRow {
  id: string;
  provider_id: string;
  created_at: string;
}

export interface SessionPayload {
  accountId: string;
  providerId: string;
}

@Injectable()
export class AuthService {
  private readonly sessionTtl = Number(process.env.SESSION_TTL_SECONDS ?? 86400);
  private readonly jwtVerifier: JwtVerifier;

  constructor(
    private readonly db: DatabaseService,
    private readonly redis: RedisService,
    @Optional() @Inject(JwtVerifier) jwtVerifier?: JwtVerifier,
  ) {
    this.jwtVerifier = jwtVerifier ?? new JwtVerifier(loadJwtConfigFromEnv());
  }

  async devLogin(providerId: string): Promise<{ account: AccountRow; sessionToken: string }> {
    if (process.env.NODE_ENV === 'production') {
      throw new ForbiddenException('dev-login is disabled in production.');
    }
    return this.mintSessionForProvider(providerId);
  }

  async exchangeIdToken(idToken: string): Promise<{ account: AccountRow; sessionToken: string }> {
    const claims = await this.jwtVerifier.verify(idToken);
    const providerId = `${this.jwtVerifier.providerPrefix}:${claims.sub!.trim()}`;
    return this.mintSessionForProvider(providerId);
  }

  private async mintSessionForProvider(
    providerId: string,
  ): Promise<{ account: AccountRow; sessionToken: string }> {
    const accountId = randomUUID();
    const result = await this.db.query<AccountRow>(
      `INSERT INTO accounts (id, provider_id)
       VALUES ($1, $2)
       ON CONFLICT (provider_id) DO UPDATE SET provider_id = EXCLUDED.provider_id
       RETURNING id, provider_id, created_at`,
      [accountId, providerId],
    );

    const account = result.rows[0];
    const sessionToken = randomBytes(24).toString('hex');
    await this.redis.setJson(
      `session:${sessionToken}`,
      { accountId: account.id, providerId: account.provider_id } satisfies SessionPayload,
      this.sessionTtl,
    );

    return { account, sessionToken };
  }

  async verifySession(token?: string): Promise<SessionPayload> {
    if (!token) {
      throw new UnauthorizedException('Missing Bearer session token.');
    }
    const payload = await this.redis.getJson<SessionPayload>(`session:${token}`);
    if (!payload) {
      throw new UnauthorizedException('Invalid or expired session token.');
    }
    return payload;
  }

  async logout(token?: string): Promise<{ revoked: boolean }> {
    if (!token) {
      return { revoked: false };
    }
    const deleted = await this.redis.deleteKey(`session:${token}`);
    return { revoked: deleted > 0 };
  }
}
