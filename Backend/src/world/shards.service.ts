import { Injectable } from '@nestjs/common';
import { RedisService } from '../persistence/redis.service';

export interface ShardHeartbeat {
  shardId: string;
  regionId: string;
  host: string;
  port: number;
  playerCount: number;
  maxPlayers: number;
  updatedAt?: string;
}

@Injectable()
export class ShardsService {
  private readonly shardTtl = Number(process.env.SHARD_TTL_SECONDS ?? 30);

  constructor(private readonly redis: RedisService) {}

  async recordHeartbeat(payload: ShardHeartbeat): Promise<ShardHeartbeat> {
    const entry: ShardHeartbeat = {
      ...payload,
      updatedAt: new Date().toISOString(),
    };
    await this.redis.setJson(`shard:${payload.shardId}`, entry, this.shardTtl);
    await this.redis.addToSet(`shards:region:${payload.regionId}`, payload.shardId);
    return entry;
  }

  async listActiveByRegion(regionId: string): Promise<ShardHeartbeat[]> {
    const setKey = `shards:region:${regionId}`;
    const shardIds = await this.redis.getSetMembers(setKey);
    const active: ShardHeartbeat[] = [];

    for (const shardId of shardIds) {
      const data = await this.redis.getJson<ShardHeartbeat>(`shard:${shardId}`);
      if (data) {
        active.push(data);
      } else {
        await this.redis.removeFromSet(setKey, shardId);
      }
    }

    return active;
  }
}
