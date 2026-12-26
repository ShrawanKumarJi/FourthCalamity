import { Body, Controller, Get, Param, ParseUUIDPipe, Post } from '@nestjs/common';
import { IsInt, IsObject, IsOptional, IsString, Length, Min } from 'class-validator';
import { InventoryService } from './inventory.service';

class AddItemDto {
  @IsString()
  @Length(1, 100)
  itemId: string;

  @IsInt()
  @Min(1)
  quantity: number;

  @IsInt()
  @Min(0)
  slotIndex: number;

  @IsOptional()
  @IsObject()
  metadata?: Record<string, unknown>;
}

@Controller('characters/:characterId/inventory')
export class InventoryController {
  constructor(private readonly inventoryService: InventoryService) {}

  @Get()
  list(@Param('characterId', ParseUUIDPipe) characterId: string) {
    return this.inventoryService.listByCharacter(characterId);
  }

  @Post('items')
  addItem(
    @Param('characterId', ParseUUIDPipe) characterId: string,
    @Body() dto: AddItemDto,
  ) {
    return this.inventoryService.addItem(
      characterId,
      dto.itemId,
      dto.quantity,
      dto.slotIndex,
      dto.metadata,
    );
  }
}
