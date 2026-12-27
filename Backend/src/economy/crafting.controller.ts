import { Body, Controller, Get, Post } from '@nestjs/common';
import { IsInt, IsString, IsUUID, Length, Min } from 'class-validator';
import { Public } from '../auth/public.decorator';
import { CraftingService } from './crafting.service';

class ExecuteCraftDto {
  @IsString()
  @Length(4, 120)
  idempotencyKey: string;

  @IsUUID()
  characterId: string;

  @IsString()
  @Length(1, 100)
  recipeId: string;

  @IsInt()
  @Min(0)
  outputSlotIndex: number;
}

@Controller('crafting')
export class CraftingController {
  constructor(private readonly craftingService: CraftingService) {}

  @Public()
  @Get('recipes')
  listRecipes() {
    return this.craftingService.listRecipes();
  }

  @Post('execute')
  executeCraft(@Body() dto: ExecuteCraftDto) {
    return this.craftingService.executeCraft(dto);
  }
}
