import { Injectable, OnModuleDestroy } from '@nestjs/common';
import Redis from 'ioredis';

@Injectable()
export class RedisService implements OnModuleDestroy {
  private readonly client: Redis;

  constructor() {
    this.client = new Redis(process.env.REDIS_URL ?? 'redis://localhost:6379', {
      lazyConnect: true,
      maxRetriesPerRequest: 2,
    });
  }

  async ensureConnected(): Promise<void> {
    if (this.client.status === 'wait' || this.client.status === 'close') {
      await this.client.connect();
    }
  }

  async setJson(key: string, value: unknown, ttlSeconds: number): Promise<void> {
    await this.ensureConnected();
    await this.client.set(key, JSON.stringify(value), 'EX', ttlSeconds);
  }

  async getJson<T>(key: string): Promise<T | null> {
    await this.ensureConnected();
    const raw = await this.client.get(key);
    return raw ? (JSON.parse(raw) as T) : null;
  }

  /** Atomically reads and deletes a key (Redis GETDEL) for single-use transfer tokens. */
  async consumeJson<T>(key: string): Promise<T | null> {
    await this.ensureConnected();
    const raw = await this.client.getdel(key);
    return raw ? (JSON.parse(raw) as T) : null;
  }

  async deleteKey(key: string): Promise<number> {
    await this.ensureConnected();
    return this.client.del(key);
  }

  async addToSet(key: string, member: string): Promise<void> {
    await this.ensureConnected();
    await this.client.sadd(key, member);
  }

  async getSetMembers(key: string): Promise<string[]> {
    await this.ensureConnected();
    return this.client.smembers(key);
  }

  async removeFromSet(key: string, member: string): Promise<void> {
    await this.ensureConnected();
    await this.client.srem(key, member);
  }

  async ping(): Promise<string> {
    await this.ensureConnected();
    return this.client.ping();
  }

  async onModuleDestroy(): Promise<void> {
    if (this.client.status !== 'wait' && this.client.status !== 'end') {
      await this.client.quit();
    }
  }
}
