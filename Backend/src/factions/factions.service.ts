import { ConflictException, Injectable, NotFoundException } from '@nestjs/common';
import { randomUUID } from 'crypto';
import { DatabaseService } from '../persistence/database.service';

export interface FactionRow {
  id: string;
  faction_name: string;
  created_at: string;
}

export interface FactionMemberRow {
  faction_id: string;
  character_id: string;
  role: string;
}

@Injectable()
export class FactionsService {
  constructor(private readonly db: DatabaseService) {}

  async createFaction(factionName: string, founderCharacterId: string) {
    return this.db.withTransaction(async (client) => {
      const existing = await client.query(
        `SELECT id FROM factions WHERE faction_name = $1`,
        [factionName],
      );
      if (existing.rowCount && existing.rowCount > 0) {
        throw new ConflictException(`Faction '${factionName}' already exists.`);
      }

      const factionId = randomUUID();
      const factionRes = await client.query<FactionRow>(
        `INSERT INTO factions (id, faction_name)
         VALUES ($1, $2)
         RETURNING id, faction_name, created_at`,
        [factionId, factionName],
      );

      await client.query(
        `INSERT INTO faction_members (faction_id, character_id, role)
         VALUES ($1, $2, 'leader')`,
        [factionId, founderCharacterId],
      );

      return factionRes.rows[0];
    });
  }

  async addMember(factionId: string, characterId: string, role = 'member'): Promise<FactionMemberRow> {
    const factionCheck = await this.db.query(`SELECT id FROM factions WHERE id = $1`, [factionId]);
    if (factionCheck.rowCount === 0) {
      throw new NotFoundException(`Faction '${factionId}' not found.`);
    }

    const res = await this.db.query<FactionMemberRow>(
      `INSERT INTO faction_members (faction_id, character_id, role)
       VALUES ($1, $2, $3)
       ON CONFLICT (faction_id, character_id) DO UPDATE SET role = EXCLUDED.role
       RETURNING faction_id, character_id, role`,
      [factionId, characterId, role],
    );
    return res.rows[0];
  }

  async listFactions() {
    const res = await this.db.query(
      `SELECT f.id, f.faction_name, f.created_at, COUNT(fm.character_id)::int AS member_count
       FROM factions f
       LEFT JOIN faction_members fm ON fm.faction_id = f.id
       GROUP BY f.id
       ORDER BY f.created_at DESC`,
    );
    return res.rows;
  }

  async listMembers(factionId: string): Promise<FactionMemberRow[]> {
    const res = await this.db.query<FactionMemberRow>(
      `SELECT faction_id, character_id, role
       FROM faction_members
       WHERE faction_id = $1
       ORDER BY role ASC, character_id ASC`,
      [factionId],
    );
    return res.rows;
  }
}
