import { ForbiddenException, Injectable } from '@nestjs/common';
import { randomUUID } from 'crypto';
import { DatabaseService } from '../persistence/database.service';

@Injectable()
export class SettlementsService {
  constructor(private readonly db: DatabaseService) {}

  async createSettlement(ownerCharacterId: string, regionId: string, settlementName?: string) {
    return this.db.withTransaction(async (client) => {
      const settlementId = randomUUID();
      const result = await client.query(
        `INSERT INTO settlements (id, owner_character_id, region_id, settlement_name)
         VALUES ($1, $2, $3, $4)
         RETURNING id, owner_character_id, region_id, settlement_name, created_at`,
        [settlementId, ownerCharacterId, regionId, settlementName ?? null],
      );
      await client.query(
        `INSERT INTO settlement_permissions (settlement_id, character_id, role)
         VALUES ($1, $2, 'owner')`,
        [settlementId, ownerCharacterId],
      );
      return result.rows[0];
    });
  }

  async grantPermission(settlementId: string, characterId: string, role: 'owner' | 'builder' | 'member') {
    const result = await this.db.query(
      `INSERT INTO settlement_permissions (settlement_id, character_id, role)
       VALUES ($1, $2, $3)
       ON CONFLICT (settlement_id, character_id) DO UPDATE SET role = EXCLUDED.role
       RETURNING settlement_id, character_id, role, granted_at`,
      [settlementId, characterId, role],
    );
    return result.rows[0];
  }

  async listPermissions(settlementId: string) {
    const result = await this.db.query(
      `SELECT settlement_id, character_id, role, granted_at
       FROM settlement_permissions
       WHERE settlement_id = $1
       ORDER BY role ASC`,
      [settlementId],
    );
    return result.rows;
  }

  async listStructures(settlementId: string) {
    const result = await this.db.query(
      `SELECT id, settlement_id, structure_type, transform, health, structure_data
       FROM settlement_structures
       WHERE settlement_id = $1
       ORDER BY id ASC`,
      [settlementId],
    );
    return result.rows;
  }

  async addStructure(
    settlementId: string,
    structureType: string,
    transform: Record<string, unknown>,
    health: number,
    structureData: Record<string, unknown> = {},
    actorCharacterId?: string,
  ) {
    return this.db.withTransaction(async (client) => {
      if (actorCharacterId) {
        const perm = await client.query<{ role: string }>(
          `SELECT role FROM settlement_permissions WHERE settlement_id = $1 AND character_id = $2`,
          [settlementId, actorCharacterId],
        );
        const role = perm.rows[0]?.role;
        if (role !== 'owner' && role !== 'builder') {
          throw new ForbiddenException(
            `Character '${actorCharacterId}' lacks build permission for settlement '${settlementId}'.`,
          );
        }
      }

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
