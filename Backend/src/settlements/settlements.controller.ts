import { Body, Controller, Get, Param, ParseUUIDPipe, Post } from '@nestjs/common';
import { IsIn, IsNumber, IsObject, IsOptional, IsString, IsUUID, Length, Min } from 'class-validator';
import { SettlementsService } from './settlements.service';

class CreateSettlementDto {
  @IsUUID()
  ownerCharacterId: string;

  @IsString()
  @Length(2, 100)
  regionId: string;

  @IsOptional()
  @IsString()
  @Length(1, 100)
  settlementName?: string;
}

class AddStructureDto {
  @IsString()
  @Length(1, 100)
  structureType: string;

  @IsObject()
  transform: Record<string, unknown>;

  @IsNumber()
  @Min(0)
  health: number;

  @IsOptional()
  @IsObject()
  structureData?: Record<string, unknown>;

  @IsOptional()
  @IsUUID()
  actorCharacterId?: string;
}

class GrantPermissionDto {
  @IsUUID()
  characterId: string;

  @IsIn(['owner', 'builder', 'member'])
  role: 'owner' | 'builder' | 'member';
}

@Controller('settlements')
export class SettlementsController {
  constructor(private readonly settlementsService: SettlementsService) {}

  @Post()
  create(@Body() dto: CreateSettlementDto) {
    return this.settlementsService.createSettlement(
      dto.ownerCharacterId,
      dto.regionId,
      dto.settlementName,
    );
  }

  @Get(':id/structures')
  listStructures(@Param('id', ParseUUIDPipe) settlementId: string) {
    return this.settlementsService.listStructures(settlementId);
  }

  @Post(':id/structures')
  addStructure(
    @Param('id', ParseUUIDPipe) settlementId: string,
    @Body() dto: AddStructureDto,
  ) {
    return this.settlementsService.addStructure(
      settlementId,
      dto.structureType,
      dto.transform,
      dto.health,
      dto.structureData,
      dto.actorCharacterId,
    );
  }

  @Post(':id/permissions')
  grantPermission(
    @Param('id', ParseUUIDPipe) settlementId: string,
    @Body() dto: GrantPermissionDto,
  ) {
    return this.settlementsService.grantPermission(settlementId, dto.characterId, dto.role);
  }

  @Get(':id/permissions')
  listPermissions(@Param('id', ParseUUIDPipe) settlementId: string) {
    return this.settlementsService.listPermissions(settlementId);
  }
}
