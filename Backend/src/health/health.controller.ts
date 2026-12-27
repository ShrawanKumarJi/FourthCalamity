import { Controller, Get, ServiceUnavailableException } from '@nestjs/common';
import { Public } from '../auth/public.decorator';
import { DatabaseService } from '../persistence/database.service';
import { RedisService } from '../persistence/redis.service';

@Public()
@Controller('health')
export class HealthController {
  constructor(
    private readonly db: DatabaseService,
    private readonly redis: RedisService,
  ) {}

  @Get()
  async check() {
    let postgres = 'down';
    let redis = 'down';

    try {
      await this.db.ping();
      postgres = 'up';
    } catch {
      postgres = 'down';
    }

    try {
      const pong = await this.redis.ping();
      redis = pong === 'PONG' ? 'up' : 'down';
    } catch {
      redis = 'down';
    }

    const status = postgres === 'up' && redis === 'up' ? 'ok' : 'degraded';
    const payload = {
      status,
      service: 'fourth-calamity-backend',
      dependencies: { postgres, redis },
      timestamp: new Date().toISOString(),
    };

    if (status !== 'ok') {
      throw new ServiceUnavailableException(payload);
    }

    return payload;
  }
}
