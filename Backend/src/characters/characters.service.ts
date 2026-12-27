import { Injectable, NotFoundException } from '@nestjs/common';
import { randomUUID } from 'crypto';
import { DatabaseService } from '../persistence/database.service';

export interface CharacterRow {
  id: string;
  account_id: string;
  character_name: string;
  level: number;
  experience: string;
  region_id: string;
  position_x: number;
  position_y: number;
  position_z: number;
  health: number;
  stamina: number;
  hunger: number;
  hydration: number;
  radiation: number;
  updated_at: string;
}

export interface UpdateCharacterStateInput {
  regionId?: string;
  positionX?: number;
  positionY?: number;
  positionZ?: number;
  health?: number;
  stamina?: number;
  hunger?: number;
  hydration?: number;
  radiation?: number;
}

const CHAR_COLS = `id, account_id, character_name, level, experience, region_id,
                   position_x, position_y, position_z,
                   health, stamina, hunger, hydration, radiation, updated_at`;

@Injectable()
export class CharactersService {
  constructor(private readonly db: DatabaseService) {}

  async create(accountId: string, characterName: string, regionId = 'ashlands'): Promise<CharacterRow> {
    const id = randomUUID();
    const result = await this.db.query<CharacterRow>(
      `INSERT INTO characters (id, account_id, character_name, region_id)
       VALUES ($1, $2, $3, $4)
       RETURNING ${CHAR_COLS}`,
      [id, accountId, characterName, regionId],
    );
    return result.rows[0];
  }

  async findById(characterId: string): Promise<CharacterRow> {
    const result = await this.db.query<CharacterRow>(
      `SELECT ${CHAR_COLS} FROM characters WHERE id = $1`,
      [characterId],
    );
    if (result.rowCount === 0) {
      throw new NotFoundException(`Character '${characterId}' not found.`);
    }
    return result.rows[0];
  }

  async updateState(characterId: string, input: UpdateCharacterStateInput): Promise<CharacterRow> {
    const result = await this.db.query<CharacterRow>(
      `UPDATE characters
       SET region_id  = COALESCE($1, region_id),
           position_x = COALESCE($2, position_x),
           position_y = COALESCE($3, position_y),
           position_z = COALESCE($4, position_z),
           health     = COALESCE($5, health),
           stamina    = COALESCE($6, stamina),
           hunger     = COALESCE($7, hunger),
           hydration  = COALESCE($8, hydration),
           radiation  = COALESCE($9, radiation),
           updated_at = NOW()
       WHERE id = $10
       RETURNING ${CHAR_COLS}`,
      [
        input.regionId ?? null,
        input.positionX ?? null,
        input.positionY ?? null,
        input.positionZ ?? null,
        input.health ?? null,
        input.stamina ?? null,
        input.hunger ?? null,
        input.hydration ?? null,
        input.radiation ?? null,
        characterId,
      ],
    );
    if (result.rowCount === 0) {
      throw new NotFoundException(`Character '${characterId}' not found.`);
    }
    return result.rows[0];
  }
}
