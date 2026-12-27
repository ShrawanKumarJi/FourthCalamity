import { Body, Controller, Get, Post, Query } from '@nestjs/common';
import { IsString, IsUUID, Length } from 'class-validator';
import { Public } from '../auth/public.decorator';
import { TerritoriesService } from './territories.service';

class ClaimZoneDto {
  @IsString()
  @Length(2, 100)
  zoneId: string;

  @IsString()
  @Length(2, 100)
  regionId: string;

  @IsUUID()
  factionId: string;

  @IsUUID()
  actorCharacterId: string;
}

@Controller('territories')
export class TerritoriesController {
  constructor(private readonly territoriesService: TerritoriesService) {}

  @Public()
  @Get()
  list(@Query('regionId') regionId = 'ashlands') {
    return this.territoriesService.listByRegion(regionId);
  }

  @Post('claim')
  claim(@Body() dto: ClaimZoneDto) {
    return this.territoriesService.claimZone(
      dto.zoneId,
      dto.regionId,
      dto.factionId,
      dto.actorCharacterId,
    );
  }
}
