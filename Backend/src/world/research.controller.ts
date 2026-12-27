import { Body, Controller, Get, Param, ParseUUIDPipe, Post, Query } from '@nestjs/common';
import { IsString, IsUUID, Length } from 'class-validator';
import { Public } from '../auth/public.decorator';
import { ResearchService } from './research.service';

class RecordDiscoveryDto {
  @IsUUID()
  characterId: string;

  @IsString()
  @Length(2, 100)
  discoveryId: string;
}

@Controller('research')
export class ResearchController {
  constructor(private readonly researchService: ResearchService) {}

  @Public()
  @Get('catalog')
  listCatalog(@Query('regionId') regionId?: string) {
    return this.researchService.listCatalog(regionId);
  }

  @Get('characters/:id')
  listCharacter(@Param('id', ParseUUIDPipe) characterId: string) {
    return this.researchService.listCharacterDiscoveries(characterId);
  }

  @Post('discover')
  discover(@Body() dto: RecordDiscoveryDto) {
    return this.researchService.recordDiscovery(dto.characterId, dto.discoveryId);
  }
}
