import { ForbiddenException, Injectable } from '@nestjs/common';
import { DatabaseService } from '../persistence/database.service';

@Injectable()
export class TerritoriesService {
  constructor(private readonly db: DatabaseService) {}

  async listByRegion(regionId = 'ashlands') {
    const res = await this.db.query(
      `SELECT t.zone_id, t.region_id, t.faction_id, f.faction_name, t.claimed_by_character_id, t.claimed_at
       FROM territory_claims t
       JOIN factions f ON f.id = t.faction_id
       WHERE t.region_id = $1
       ORDER BY t.zone_id ASC`,
      [regionId],
    );
    return res.rows;
  }

  /**
   * Claims a strategic zone for a faction. Only faction leaders/officers are authorized.
   */
  async claimZone(zoneId: string, regionId: string, factionId: string, actorCharacterId: string) {
    return this.db.withTransaction(async (client) => {
      const mem = await client.query<{ role: string }>(
        `SELECT role FROM faction_members WHERE faction_id = $1 AND character_id = $2`,
        [factionId, actorCharacterId],
      );
      const role = mem.rows[0]?.role;
      if (role !== 'leader' && role !== 'officer') {
        throw new ForbiddenException(
          `Only faction leaders or officers can claim territory (current role: ${role ?? 'none'}).`,
        );
      }

      const res = await client.query(
        `INSERT INTO territory_claims (zone_id, region_id, faction_id, claimed_by_character_id, claimed_at)
         VALUES ($1, $2, $3, $4, NOW())
         ON CONFLICT (zone_id) DO UPDATE
           SET region_id = EXCLUDED.region_id,
               faction_id = EXCLUDED.faction_id,
               claimed_by_character_id = EXCLUDED.claimed_by_character_id,
               claimed_at = NOW()
         RETURNING zone_id, region_id, faction_id, claimed_by_character_id, claimed_at`,
        [zoneId, regionId, factionId, actorCharacterId],
      );
      return res.rows[0];
    });
  }
}
