import { Module } from '@nestjs/common';
import { DatabaseService } from './persistence/database.service';
import { RedisService } from './persistence/redis.service';
import { HealthController } from './health/health.controller';
import { AuthController } from './auth/auth.controller';
import { AuthService } from './auth/auth.service';
import { CharactersController } from './characters/characters.controller';
import { CharactersService } from './characters/characters.service';
import { InventoryController } from './inventory/inventory.controller';
import { InventoryService } from './inventory/inventory.service';
import { SettlementsController } from './settlements/settlements.controller';
import { SettlementsService } from './settlements/settlements.service';
import { ShardsController } from './world/shards.controller';
import { ShardsService } from './world/shards.service';

@Module({
  controllers: [
    HealthController,
    AuthController,
    CharactersController,
    InventoryController,
    SettlementsController,
    ShardsController,
  ],
  providers: [
    DatabaseService,
    RedisService,
    AuthService,
    CharactersService,
    InventoryService,
    SettlementsService,
    ShardsService,
  ],
})
export class AppModule {}
