import { Body, Controller, Get, Param, ParseUUIDPipe, Post } from '@nestjs/common';
import { IsIn, IsOptional, IsString, IsUUID, Length } from 'class-validator';
import { Public } from '../auth/public.decorator';
import { FactionsService } from './factions.service';

class CreateFactionDto {
  @IsString()
  @Length(2, 100)
  factionName: string;

  @IsUUID()
  founderCharacterId: string;
}

class AddFactionMemberDto {
  @IsUUID()
  characterId: string;

  @IsOptional()
  @IsIn(['leader', 'officer', 'member'])
  role?: string;
}

@Controller('factions')
export class FactionsController {
  constructor(private readonly factionsService: FactionsService) {}

  @Public()
  @Get()
  listFactions() {
    return this.factionsService.listFactions();
  }

  @Post()
  create(@Body() dto: CreateFactionDto) {
    return this.factionsService.createFaction(dto.factionName, dto.founderCharacterId);
  }

  @Post(':id/members')
  addMember(
    @Param('id', ParseUUIDPipe) factionId: string,
    @Body() dto: AddFactionMemberDto,
  ) {
    return this.factionsService.addMember(factionId, dto.characterId, dto.role ?? 'member');
  }

  @Get(':id/members')
  listMembers(@Param('id', ParseUUIDPipe) factionId: string) {
    return this.factionsService.listMembers(factionId);
  }
}
