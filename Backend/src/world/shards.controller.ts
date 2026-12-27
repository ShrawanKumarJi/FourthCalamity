import { Body, Controller, Get, Post, Query } from '@nestjs/common';
import { IsInt, IsString, Length, Max, Min } from 'class-validator';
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
}
