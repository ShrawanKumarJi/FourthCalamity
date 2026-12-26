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
  updated_at: string;
}

@Injectable()
export class CharactersService {
  constructor(private readonly db: DatabaseService) {}

  async create(accountId: string, characterName: string, regionId = 'ashlands'): Promise<CharacterRow> {
    const id = randomUUID();
    const result = await this.db.query<CharacterRow>(
      `INSERT INTO characters (id, account_id, character_name, region_id)
       VALUES ($1, $2, $3, $4)
       RETURNING id, account_id, character_name, level, experience, region_id,
                 position_x, position_y, position_z, updated_at`,
      [id, accountId, characterName, regionId],
    );
    return result.rows[0];
  }

  async findById(characterId: string): Promise<CharacterRow> {
    const result = await this.db.query<CharacterRow>(
      `SELECT id, account_id, character_name, level, experience, region_id,
              position_x, position_y, position_z, updated_at
       FROM characters
       WHERE id = $1`,
      [characterId],
    );
    if (result.rowCount === 0) {
      throw new NotFoundException(`Character '${characterId}' not found.`);
    }
    return result.rows[0];
  }
}
