import { Body, Controller, Get, Param, ParseUUIDPipe, Post } from '@nestjs/common';
import { IsOptional, IsString, IsUUID, Length } from 'class-validator';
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
}
