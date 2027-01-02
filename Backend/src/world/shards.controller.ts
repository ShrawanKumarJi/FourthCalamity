import { Body, Controller, Get, Param, Post, Query } from '@nestjs/common';
import { IsInt, IsNumber, IsString, Length, Max, Min } from 'class-validator';
import { Public, RequireServerKey } from '../auth/public.decorator';
import { ShardsService } from './shards.service';

class HeartbeatDto {
  @IsString()
  @Length(2, 100)
  shardId: string;

  @IsString()
  @Length(2, 100)
  regionId: string;

  @IsString()
  @Length(1, 255)
  host: string;

  @IsInt()
  @Min(1)
  @Max(65535)
  port: number;

  @IsInt()
  @Min(0)
  playerCount: number;

  @IsInt()
  @Min(1)
  @Max(500)
  maxPlayers: number;
}

class PresenceDto {
  @IsString()
  @Length(2, 100)
  characterId: string;

  @IsString()
  @Length(1, 64)
  displayName: string;

  @IsString()
  @Length(2, 64)
  regionId: string;

  @IsString()
  @Length(2, 32)
  factionId: string;

  @IsNumber()
  @Min(-50000)
  @Max(50000)
  x: number;

  @IsNumber()
  @Min(-50000)
  @Max(50000)
  y: number;

  @IsNumber()
  @Min(-50000)
  @Max(50000)
  z: number;
}

@Controller('shards')
export class ShardsController {
  constructor(private readonly shardsService: ShardsService) {}

  @RequireServerKey()
  @Post('heartbeat')
  heartbeat(@Body() dto: HeartbeatDto) {
    return this.shardsService.recordHeartbeat(dto);
  }

  @Public()
  @Get()
  list(@Query('regionId') regionId = 'ashlands') {
    return this.shardsService.listActiveByRegion(regionId);
  }

  @Post(':shardId/presence')
  recordPresence(@Param('shardId') shardId: string, @Body() dto: PresenceDto) {
    return this.shardsService.upsertPresence({ ...dto, shardId });
  }

  @Get(':shardId/presence')
  listPresence(@Param('shardId') shardId: string, @Query('regionId') regionId?: string) {
    return this.shardsService.listPresence(shardId, regionId);
  }
}
