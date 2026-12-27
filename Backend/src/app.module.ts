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
import { TradesController } from './economy/trades.controller';
import { TradesService } from './economy/trades.service';
import { TransfersController } from './world/transfers.controller';
import { TransfersService } from './world/transfers.service';
import { FactionsController } from './factions/factions.controller';
import { FactionsService } from './factions/factions.service';
import { WorldEventsController } from './world/events.controller';
import { WorldEventsService } from './world/events.service';
import { CraftingController } from './economy/crafting.controller';
import { CraftingService } from './economy/crafting.service';
import { AdminController } from './admin/admin.controller';

@Module({
  controllers: [
    HealthController,
    AuthController,
    CharactersController,
    InventoryController,
    SettlementsController,
    ShardsController,
    TradesController,
    TransfersController,
    FactionsController,
    WorldEventsController,
    CraftingController,
    AdminController,
  ],
  providers: [
    DatabaseService,
    RedisService,
    AuthService,
    CharactersService,
    InventoryService,
    SettlementsService,
    ShardsService,
    TradesService,
    TransfersService,
    FactionsService,
    WorldEventsService,
    CraftingService,
  ],
})
export class AppModule {}
