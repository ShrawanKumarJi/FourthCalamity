import { Injectable, NotFoundException } from '@nestjs/common';
import { randomUUID } from 'crypto';
import { DatabaseService } from '../persistence/database.service';

export interface WorldEventRow {
  id: string;
  region_id: string;
  event_type: string;
  calamity_phase: number;
  payload: Record<string, unknown>;
  started_at: string;
  ended_at: string | null;
}

@Injectable()
export class WorldEventsService {
  constructor(private readonly db: DatabaseService) {}

  async startEvent(
    regionId: string,
    eventType: string,
    calamityPhase: number,
    payload: Record<string, unknown> = {},
  ): Promise<WorldEventRow> {
    const res = await this.db.query<WorldEventRow>(
      `INSERT INTO world_events (id, region_id, event_type, calamity_phase, payload)
       VALUES ($1, $2, $3, $4, $5::jsonb)
       RETURNING id, region_id, event_type, calamity_phase, payload, started_at, ended_at`,
      [randomUUID(), regionId, eventType, calamityPhase, JSON.stringify(payload)],
    );
    return res.rows[0];
  }

  async endEvent(eventId: string): Promise<WorldEventRow> {
    const res = await this.db.query<WorldEventRow>(
      `UPDATE world_events
       SET ended_at = NOW()
       WHERE id = $1
       RETURNING id, region_id, event_type, calamity_phase, payload, started_at, ended_at`,
      [eventId],
    );
    if (res.rowCount === 0) {
      throw new NotFoundException(`World event '${eventId}' not found.`);
    }
    return res.rows[0];
  }

  async listByRegion(regionId: string, limit = 20): Promise<WorldEventRow[]> {
    const safeLimit = Math.max(1, Math.min(100, limit));
    const res = await this.db.query<WorldEventRow>(
      `SELECT id, region_id, event_type, calamity_phase, payload, started_at, ended_at
       FROM world_events
       WHERE region_id = $1
       ORDER BY started_at DESC
       LIMIT $2`,
      [regionId, safeLimit],
    );
    return res.rows;
  }
}
