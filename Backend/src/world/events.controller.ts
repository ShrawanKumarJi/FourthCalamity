import { Body, Controller, Get, Post, Query } from '@nestjs/common';
import { IsInt, IsObject, IsOptional, IsString, Length, Min } from 'class-validator';
import { WorldEventsService } from './events.service';

class StartWorldEventDto {
  @IsString()
  @Length(2, 100)
  regionId: string;

  @IsString()
  @Length(2, 64)
  eventType: string;

  @IsInt()
  @Min(0)
  calamityPhase: number;

  @IsOptional()
  @IsObject()
  payload?: Record<string, unknown>;
}

@Controller('world-events')
export class WorldEventsController {
  constructor(private readonly worldEventsService: WorldEventsService) {}

  @Post()
  start(@Body() dto: StartWorldEventDto) {
    return this.worldEventsService.startEvent(
      dto.regionId,
      dto.eventType,
      dto.calamityPhase,
      dto.payload,
    );
  }

  @Get()
  list(@Query('regionId') regionId = 'ashlands') {
    return this.worldEventsService.listByRegion(regionId);
  }
}
