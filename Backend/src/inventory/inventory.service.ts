import { ConflictException, Injectable } from '@nestjs/common';
import { randomUUID } from 'crypto';
import { DatabaseService } from '../persistence/database.service';

export interface InventoryRow {
  id: string;
  character_id: string;
  item_id: string;
  quantity: number;
  slot_index: number;
  metadata: Record<string, unknown>;
}

@Injectable()
export class InventoryService {
  constructor(private readonly db: DatabaseService) {}

  async listByCharacter(characterId: string): Promise<InventoryRow[]> {
    const result = await this.db.query<InventoryRow>(
      `SELECT id, character_id, item_id, quantity, slot_index, metadata
       FROM player_inventory
       WHERE character_id = $1
       ORDER BY slot_index ASC`,
      [characterId],
    );
    return result.rows;
  }

  /**
   * Atomically inserts or stacks an item into a slot inside a PostgreSQL transaction.
   * Rejects stacking mismatched item types in an occupied slot.
   */
  async addItem(
    characterId: string,
    itemId: string,
    quantity: number,
    slotIndex: number,
    metadata: Record<string, unknown> = {},
  ): Promise<InventoryRow> {
    return this.db.withTransaction(async (client) => {
      const existing = await client.query<InventoryRow>(
        `SELECT id, character_id, item_id, quantity, slot_index, metadata
         FROM player_inventory
         WHERE character_id = $1 AND slot_index = $2
         FOR UPDATE`,
        [characterId, slotIndex],
      );

      if (existing.rowCount && existing.rowCount > 0) {
        const row = existing.rows[0];
        if (row.item_id !== itemId) {
          throw new ConflictException(
            `Slot ${slotIndex} is already occupied by '${row.item_id}'.`,
          );
        }
        const updated = await client.query<InventoryRow>(
          `UPDATE player_inventory
           SET quantity = quantity + $1
           WHERE id = $2
           RETURNING id, character_id, item_id, quantity, slot_index, metadata`,
          [quantity, row.id],
        );
        return updated.rows[0];
      }

      const inserted = await client.query<InventoryRow>(
        `INSERT INTO player_inventory (id, character_id, item_id, quantity, slot_index, metadata)
         VALUES ($1, $2, $3, $4, $5, $6::jsonb)
         RETURNING id, character_id, item_id, quantity, slot_index, metadata`,
        [randomUUID(), characterId, itemId, quantity, slotIndex, JSON.stringify(metadata)],
      );
      return inserted.rows[0];
    });
  }
}
