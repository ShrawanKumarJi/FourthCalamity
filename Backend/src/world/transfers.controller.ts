import { Body, Controller, Post } from '@nestjs/common';
import { IsNumber, IsString, IsUUID, Length } from 'class-validator';
import { RequireServerKey } from '../auth/public.decorator';
import { TransfersService } from './transfers.service';

class PrepareTransferDto {
  @IsUUID()
  characterId: string;

  @IsString()
  @Length(2, 100)
  sourceShardId: string;

  @IsString()
  @Length(2, 100)
  destinationRegionId: string;

  @IsNumber()
  positionX: number;

  @IsNumber()
  positionY: number;

  @IsNumber()
  positionZ: number;
}

class ClaimTransferDto {
  @IsString()
  @Length(16, 128)
  transferToken: string;
}

@RequireServerKey()
@Controller('transfers')
export class TransfersController {
  constructor(private readonly transfersService: TransfersService) {}

  @Post('prepare')
  prepare(@Body() dto: PrepareTransferDto) {
    return this.transfersService.prepareTransfer(
      dto.characterId,
      dto.sourceShardId,
      dto.destinationRegionId,
      { x: dto.positionX, y: dto.positionY, z: dto.positionZ },
    );
  }

  @Post('claim')
  claim(@Body() dto: ClaimTransferDto) {
    return this.transfersService.claimTransfer(dto.transferToken);
  }
}
