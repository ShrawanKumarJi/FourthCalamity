import { Controller, Get } from '@nestjs/common';
import { RequireServerKey } from '../auth/public.decorator';
import { DatabaseService } from '../persistence/database.service';
import { ShardsService } from '../world/shards.service';

@RequireServerKey()
@Controller('admin')
export class AdminController {
  constructor(
    private readonly db: DatabaseService,
    private readonly shardsService: ShardsService,
  ) {}

  @Get('overview')
  async overview() {
    const countsRes = await this.db.query<{
      accounts: string;
      characters: string;
      settlements: string;
      structures: string;
      factions: string;
      active_events: string;
      transactions: string;
    }>(
      `SELECT
         (SELECT COUNT(*) FROM accounts)              AS accounts,
         (SELECT COUNT(*) FROM characters)            AS characters,
         (SELECT COUNT(*) FROM settlements)           AS settlements,
         (SELECT COUNT(*) FROM settlement_structures) AS structures,
         (SELECT COUNT(*) FROM factions)              AS factions,
         (SELECT COUNT(*) FROM world_events WHERE ended_at IS NULL) AS active_events,
         (SELECT COUNT(*) FROM item_transactions)     AS transactions`,
    );

    const recentEvents = await this.db.query(
      `SELECT id, region_id, event_type, calamity_phase, started_at, ended_at
       FROM world_events
       ORDER BY started_at DESC
       LIMIT 10`,
    );

    const recentTransactions = await this.db.query(
      `SELECT id, tx_type, character_id, item_id, quantity_delta, created_at
       FROM item_transactions
       ORDER BY created_at DESC
       LIMIT 10`,
    );

    const activeShards = await this.shardsService.listActiveByRegion('ashlands');
    const c = countsRes.rows[0];

    return {
      counts: {
        accounts: Number(c.accounts),
        characters: Number(c.characters),
        settlements: Number(c.settlements),
        structures: Number(c.structures),
        factions: Number(c.factions),
        activeEvents: Number(c.active_events),
        transactions: Number(c.transactions),
      },
      activeShards,
      recentEvents: recentEvents.rows,
      recentTransactions: recentTransactions.rows,
      timestamp: new Date().toISOString(),
    };
  }
}
