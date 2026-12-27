import { Injectable, NotFoundException } from '@nestjs/common';
import { randomBytes } from 'crypto';
import { DatabaseService } from '../persistence/database.service';
import { RedisService } from '../persistence/redis.service';

export interface TransferTokenPayload {
  characterId: string;
  sourceShardId: string;
  destinationRegionId: string;
  position: { x: number; y: number; z: number };
  issuedAt: string;
}

@Injectable()
export class TransfersService {
  private readonly transferTtlSeconds = Number(process.env.TRANSFER_TTL_SECONDS ?? 60);

  constructor(
    private readonly db: DatabaseService,
    private readonly redis: RedisService,
  ) {}

  /**
   * Step 1-5 of the Cross-Server Travel Protocol:
   * Commits character snapshot to PostgreSQL and issues a single-use Redis handoff token.
   */
  async prepareTransfer(
    characterId: string,
    sourceShardId: string,
    destinationRegionId: string,
    position: { x: number; y: number; z: number },
  ) {
    const updated = await this.db.query(
      `UPDATE characters
       SET region_id = $1, position_x = $2, position_y = $3, position_z = $4, updated_at = NOW()
       WHERE id = $5
       RETURNING id, region_id`,
      [destinationRegionId, position.x, position.y, position.z, characterId],
    );
    if (updated.rowCount === 0) {
      throw new NotFoundException(`Character '${characterId}' not found.`);
    }

    const transferToken = randomBytes(24).toString('hex');
    const payload: TransferTokenPayload = {
      characterId,
      sourceShardId,
      destinationRegionId,
      position,
      issuedAt: new Date().toISOString(),
    };
    await this.redis.setJson(`transfer:${transferToken}`, payload, this.transferTtlSeconds);
    return { transferToken, expiresInSeconds: this.transferTtlSeconds, payload };
  }

  /**
   * Step 6-7: Atomically consumes the single-use transfer token via Redis GETDEL.
   * Rejects replayed or expired tokens.
   */
  async claimTransfer(transferToken: string): Promise<TransferTokenPayload> {
    const payload = await this.redis.consumeJson<TransferTokenPayload>(`transfer:${transferToken}`);
    if (!payload) {
      throw new NotFoundException('Transfer token is invalid, expired, or already claimed.');
    }
    return payload;
  }
}
