import { BadRequestException, ConflictException, Injectable } from '@nestjs/common';
import { randomUUID } from 'crypto';
import { DatabaseService } from '../persistence/database.service';
import type { InventoryRow } from '../inventory/inventory.service';

export interface TradeTransferRequest {
  idempotencyKey: string;
  fromCharacterId: string;
  toCharacterId: string;
  itemId: string;
  quantity: number;
  targetSlotIndex: number;
}

@Injectable()
export class TradesService {
  constructor(private readonly db: DatabaseService) {}

  /**
   * Executes an atomic, idempotent player-to-player item transfer inside a single PostgreSQL transaction.
   * Uses deterministic row locking and an immutable item_transactions ledger row to prevent duplication/replays.
   */
  async transferItem(req: TradeTransferRequest) {
    if (req.fromCharacterId === req.toCharacterId) {
      throw new BadRequestException('Cannot transfer an item to the same character.');
    }

    return this.db.withTransaction(async (client) => {
      const existingTx = await client.query<{ id: string }>(
        `SELECT id FROM item_transactions WHERE idempotency_key = $1`,
        [req.idempotencyKey],
      );
      if (existingTx.rowCount && existingTx.rowCount > 0) {
        throw new ConflictException(`Duplicate idempotencyKey '${req.idempotencyKey}'.`);
      }

      // Lock both character records in deterministic UUID order to prevent deadlocks.
      const [firstId, secondId] = [req.fromCharacterId, req.toCharacterId].sort();
      const lockedChars = await client.query(
        `SELECT id FROM characters WHERE id = ANY($1::uuid[]) ORDER BY id FOR UPDATE`,
        [[firstId, secondId]],
      );
      if (lockedChars.rowCount !== 2) {
        throw new BadRequestException('Source or destination character not found.');
      }

      const sourceSlots = await client.query<InventoryRow>(
        `SELECT id, character_id, item_id, quantity, slot_index, metadata
         FROM player_inventory
         WHERE character_id = $1 AND item_id = $2
         ORDER BY slot_index ASC
         FOR UPDATE`,
        [req.fromCharacterId, req.itemId],
      );

      const totalAvailable = sourceSlots.rows.reduce((sum, r) => sum + r.quantity, 0);
      if (totalAvailable < req.quantity) {
        throw new ConflictException(
          `Insufficient '${req.itemId}' (have ${totalAvailable}, need ${req.quantity}).`,
        );
      }

      // Check destination slot before mutating source.
      const destExisting = await client.query<InventoryRow>(
        `SELECT id, character_id, item_id, quantity, slot_index, metadata
         FROM player_inventory
         WHERE character_id = $1 AND slot_index = $2
         FOR UPDATE`,
        [req.toCharacterId, req.targetSlotIndex],
      );
      if (destExisting.rowCount && destExisting.rowCount > 0 && destExisting.rows[0].item_id !== req.itemId) {
        throw new ConflictException(
          `Destination slot ${req.targetSlotIndex} holds '${destExisting.rows[0].item_id}'.`,
        );
      }

      // Deduct from source stacks.
      let remaining = req.quantity;
      for (const slot of sourceSlots.rows) {
        if (remaining <= 0) break;
        const take = Math.min(remaining, slot.quantity);
        if (take === slot.quantity) {
          await client.query(`DELETE FROM player_inventory WHERE id = $1`, [slot.id]);
        } else {
          await client.query(`UPDATE player_inventory SET quantity = quantity - $1 WHERE id = $2`, [take, slot.id]);
        }
        remaining -= take;
      }

      // Credit destination slot.
      if (destExisting.rowCount && destExisting.rowCount > 0) {
        await client.query(
          `UPDATE player_inventory SET quantity = quantity + $1 WHERE id = $2`,
          [req.quantity, destExisting.rows[0].id],
        );
      } else {
        await client.query(
          `INSERT INTO player_inventory (id, character_id, item_id, quantity, slot_index, metadata)
           VALUES ($1, $2, $3, $4, $5, '{}'::jsonb)`,
          [randomUUID(), req.toCharacterId, req.itemId, req.quantity, req.targetSlotIndex],
        );
      }

      // Record immutable double-entry ledger entries.
      const outTxId = randomUUID();
      await client.query(
        `INSERT INTO item_transactions
           (id, idempotency_key, tx_type, character_id, counterparty_character_id, item_id, quantity_delta, metadata)
         VALUES ($1, $2, 'trade', $3, $4, $5, $6, $7::jsonb)`,
        [
          outTxId,
          req.idempotencyKey,
          req.fromCharacterId,
          req.toCharacterId,
          req.itemId,
          -req.quantity,
          JSON.stringify({ targetSlotIndex: req.targetSlotIndex }),
        ],
      );

      await client.query(
        `INSERT INTO item_transactions
           (id, idempotency_key, tx_type, character_id, counterparty_character_id, item_id, quantity_delta, metadata)
         VALUES ($1, $2, 'trade', $3, $4, $5, $6, $7::jsonb)`,
        [
          randomUUID(),
          `${req.idempotencyKey}:credit`,
          req.toCharacterId,
          req.fromCharacterId,
          req.itemId,
          req.quantity,
          JSON.stringify({ targetSlotIndex: req.targetSlotIndex }),
        ],
      );

      return {
        transactionId: outTxId,
        idempotencyKey: req.idempotencyKey,
        itemId: req.itemId,
        quantity: req.quantity,
        fromCharacterId: req.fromCharacterId,
        toCharacterId: req.toCharacterId,
      };
    });
  }
}
