import { Body, Controller, Get, Param, ParseUUIDPipe, Patch, Post } from '@nestjs/common';
import { IsNumber, IsOptional, IsString, IsUUID, Length, Max, Min } from 'class-validator';
import { CharactersService } from './characters.service';

class CreateCharacterDto {
  @IsUUID()
  accountId: string;

  @IsString()
  @Length(2, 40)
  characterName: string;

  @IsOptional()
  @IsString()
  @Length(2, 100)
  regionId?: string;
}

class UpdateCharacterStateDto {
  @IsOptional() @IsString() @Length(2, 100) regionId?: string;
  @IsOptional() @IsNumber() positionX?: number;
  @IsOptional() @IsNumber() positionY?: number;
  @IsOptional() @IsNumber() positionZ?: number;
  @IsOptional() @IsNumber() @Min(0) @Max(100) health?: number;
  @IsOptional() @IsNumber() @Min(0) @Max(100) stamina?: number;
  @IsOptional() @IsNumber() @Min(0) @Max(100) hunger?: number;
  @IsOptional() @IsNumber() @Min(0) @Max(100) hydration?: number;
  @IsOptional() @IsNumber() @Min(0) @Max(100) radiation?: number;
}

@Controller('characters')
export class CharactersController {
  constructor(private readonly charactersService: CharactersService) {}

  @Post()
  create(@Body() dto: CreateCharacterDto) {
    return this.charactersService.create(dto.accountId, dto.characterName, dto.regionId);
  }

  @Get(':id')
  findById(@Param('id', ParseUUIDPipe) id: string) {
    return this.charactersService.findById(id);
  }

  @Patch(':id/state')
  updateState(
    @Param('id', ParseUUIDPipe) id: string,
    @Body() dto: UpdateCharacterStateDto,
  ) {
    return this.charactersService.updateState(id, dto);
  }
}
