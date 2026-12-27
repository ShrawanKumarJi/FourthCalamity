import { Body, Controller, Get, Param, ParseUUIDPipe, Post, Query } from '@nestjs/common';
import { IsInt, IsObject, IsOptional, IsString, Length, Min } from 'class-validator';
import { Public } from '../auth/public.decorator';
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

  @Post(':id/end')
  end(@Param('id', ParseUUIDPipe) eventId: string) {
    return this.worldEventsService.endEvent(eventId);
  }

  @Public()
  @Get()
  list(@Query('regionId') regionId = 'ashlands') {
    return this.worldEventsService.listByRegion(regionId);
  }
}
