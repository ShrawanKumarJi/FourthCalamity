import { ConflictException, Injectable, NotFoundException } from '@nestjs/common';
import { DatabaseService } from '../persistence/database.service';

@Injectable()
export class ResearchService {
  constructor(private readonly db: DatabaseService) {}

  async listCatalog(regionId?: string) {
    if (regionId) {
      const res = await this.db.query(
        `SELECT discovery_id, region_id, discovery_type, title, xp_reward
         FROM discovery_definitions WHERE region_id = $1 ORDER BY discovery_id ASC`,
        [regionId],
      );
      return res.rows;
    }
    const res = await this.db.query(
      `SELECT discovery_id, region_id, discovery_type, title, xp_reward
       FROM discovery_definitions ORDER BY region_id ASC, discovery_id ASC`,
    );
    return res.rows;
  }

  async listCharacterDiscoveries(characterId: string) {
    const res = await this.db.query(
      `SELECT cd.discovery_id, d.region_id, d.discovery_type, d.title, d.xp_reward, cd.discovered_at
       FROM character_discoveries cd
       JOIN discovery_definitions d ON d.discovery_id = cd.discovery_id
       WHERE cd.character_id = $1
       ORDER BY cd.discovered_at DESC`,
      [characterId],
    );
    return res.rows;
  }

  /**
   * Records a discovery once per character and atomically awards the server-owned XP reward.
   */
  async recordDiscovery(characterId: string, discoveryId: string) {
    return this.db.withTransaction(async (client) => {
      const defRes = await client.query<{ discovery_id: string; title: string; xp_reward: number }>(
        `SELECT discovery_id, title, xp_reward FROM discovery_definitions WHERE discovery_id = $1`,
        [discoveryId],
      );
      if (defRes.rowCount === 0) {
        throw new NotFoundException(`Discovery '${discoveryId}' not found.`);
      }
      const def = defRes.rows[0];

      const ins = await client.query(
        `INSERT INTO character_discoveries (character_id, discovery_id)
         VALUES ($1, $2)
         ON CONFLICT (character_id, discovery_id) DO NOTHING
         RETURNING discovered_at`,
        [characterId, discoveryId],
      );
      if (ins.rowCount === 0) {
        throw new ConflictException(`Character already unlocked discovery '${discoveryId}'.`);
      }

      const charUpdate = await client.query<{ experience: string }>(
        `UPDATE characters
         SET experience = experience + $1, updated_at = NOW()
         WHERE id = $2
         RETURNING experience`,
        [def.xp_reward, characterId],
      );
      if (charUpdate.rowCount === 0) {
        throw new NotFoundException(`Character '${characterId}' not found.`);
      }

      return {
        characterId,
        discoveryId: def.discovery_id,
        title: def.title,
        xpAwarded: def.xp_reward,
        totalExperience: Number(charUpdate.rows[0].experience),
      };
    });
  }
}
