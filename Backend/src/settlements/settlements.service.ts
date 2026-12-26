import { Injectable } from '@nestjs/common';
import { randomUUID } from 'crypto';
import { DatabaseService } from '../persistence/database.service';

@Injectable()
export class SettlementsService {
  constructor(private readonly db: DatabaseService) {}

  async createSettlement(ownerCharacterId: string, regionId: string, settlementName?: string) {
    const result = await this.db.query(
      `INSERT INTO settlements (id, owner_character_id, region_id, settlement_name)
       VALUES ($1, $2, $3, $4)
       RETURNING id, owner_character_id, region_id, settlement_name, created_at`,
      [randomUUID(), ownerCharacterId, regionId, settlementName ?? null],
    );
    return result.rows[0];
  }

  async addStructure(
    settlementId: string,
    structureType: string,
    transform: Record<string, unknown>,
    health: number,
    structureData: Record<string, unknown> = {},
  ) {
    return this.db.withTransaction(async (client) => {
      const result = await client.query(
        `INSERT INTO settlement_structures (id, settlement_id, structure_type, transform, health, structure_data)
         VALUES ($1, $2, $3, $4::jsonb, $5, $6::jsonb)
         RETURNING id, settlement_id, structure_type, transform, health, structure_data`,
        [
          randomUUID(),
          settlementId,
          structureType,
          JSON.stringify(transform),
          health,
          JSON.stringify(structureData),
        ],
      );
      return result.rows[0];
    });
  }
}
