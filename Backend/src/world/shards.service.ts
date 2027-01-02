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

export interface PlayerPresence {
  shardId: string;
  characterId: string;
  displayName: string;
  regionId: string;
  factionId: string;
  x: number;
  y: number;
  z: number;
  updatedAt?: string;
}

@Injectable()
export class ShardsService {
  private readonly shardTtl = Number(process.env.SHARD_TTL_SECONDS ?? 30);
  private readonly presenceTtl = Number(process.env.PRESENCE_TTL_SECONDS ?? 15);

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

  async upsertPresence(payload: PlayerPresence): Promise<PlayerPresence> {
    const entry: PlayerPresence = {
      ...payload,
      updatedAt: new Date().toISOString(),
    };
    const key = `presence:${payload.shardId}:${payload.characterId}`;
    await this.redis.setJson(key, entry, this.presenceTtl);
    await this.redis.addToSet(`presence:members:${payload.shardId}`, payload.characterId);
    return entry;
  }

  async listPresence(shardId: string, regionId?: string): Promise<PlayerPresence[]> {
    const setKey = `presence:members:${shardId}`;
    const characterIds = await this.redis.getSetMembers(setKey);
    const active: PlayerPresence[] = [];

    for (const characterId of characterIds) {
      const entry = await this.redis.getJson<PlayerPresence>(`presence:${shardId}:${characterId}`);
      if (!entry) {
        await this.redis.removeFromSet(setKey, characterId);
        continue;
      }
      if (!regionId || entry.regionId === regionId) {
        active.push(entry);
      }
    }

    return active;
  }
}
