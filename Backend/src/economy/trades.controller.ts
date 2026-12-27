import { Body, Controller, Post } from '@nestjs/common';
import { IsInt, IsString, IsUUID, Length, Min } from 'class-validator';
import { TradesService } from './trades.service';

class TradeTransferDto {
  @IsString()
  @Length(4, 120)
  idempotencyKey: string;

  @IsUUID()
  fromCharacterId: string;

  @IsUUID()
  toCharacterId: string;

  @IsString()
  @Length(1, 100)
  itemId: string;

  @IsInt()
  @Min(1)
  quantity: number;

  @IsInt()
  @Min(0)
  targetSlotIndex: number;
}

@Controller('trades')
export class TradesController {
  constructor(private readonly tradesService: TradesService) {}

  @Post('transfer')
  transfer(@Body() dto: TradeTransferDto) {
    return this.tradesService.transferItem(dto);
  }
}
