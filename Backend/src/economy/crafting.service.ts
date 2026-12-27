import { ConflictException, Injectable, NotFoundException } from '@nestjs/common';
import { randomUUID } from 'crypto';
import { DatabaseService } from '../persistence/database.service';
import type { InventoryRow } from '../inventory/inventory.service';

export interface RecipeIngredient {
  itemId: string;
  quantity: number;
}

export interface CraftingRecipeRow {
  recipe_id: string;
  display_name: string;
  ingredients: RecipeIngredient[];
  output_item_id: string;
  output_quantity: number;
  craft_duration_seconds: number;
}

export interface ExecuteCraftInput {
  idempotencyKey: string;
  characterId: string;
  recipeId: string;
  outputSlotIndex: number;
}

@Injectable()
export class CraftingService {
  constructor(private readonly db: DatabaseService) {}

  async listRecipes(): Promise<CraftingRecipeRow[]> {
    const res = await this.db.query<CraftingRecipeRow>(
      `SELECT recipe_id, display_name, ingredients, output_item_id, output_quantity, craft_duration_seconds
       FROM crafting_recipes
       ORDER BY recipe_id ASC`,
    );
    return res.rows;
  }

  /**
   * Executes an atomic, server-owned crafting transaction using recipes from PostgreSQL.
   * Clients cannot override costs or outputs; duplicate idempotencyKeys are rejected with 409.
   */
  async executeCraft(input: ExecuteCraftInput) {
    return this.db.withTransaction(async (client) => {
      const dup = await client.query(`SELECT id FROM item_transactions WHERE idempotency_key = $1`, [
        input.idempotencyKey,
      ]);
      if (dup.rowCount && dup.rowCount > 0) {
        throw new ConflictException(`Duplicate idempotencyKey '${input.idempotencyKey}'.`);
      }

      const charLock = await client.query(`SELECT id FROM characters WHERE id = $1 FOR UPDATE`, [
        input.characterId,
      ]);
      if (charLock.rowCount === 0) {
        throw new NotFoundException(`Character '${input.characterId}' not found.`);
      }

      const recipeRes = await client.query<CraftingRecipeRow>(
        `SELECT recipe_id, display_name, ingredients, output_item_id, output_quantity, craft_duration_seconds
         FROM crafting_recipes
         WHERE recipe_id = $1`,
        [input.recipeId],
      );
      if (recipeRes.rowCount === 0) {
        throw new NotFoundException(`Crafting recipe '${input.recipeId}' not found.`);
      }
      const recipe = recipeRes.rows[0];

      // Verify destination slot before deducting ingredients.
      const destSlot = await client.query<InventoryRow>(
        `SELECT id, character_id, item_id, quantity, slot_index, metadata
         FROM player_inventory
         WHERE character_id = $1 AND slot_index = $2
         FOR UPDATE`,
        [input.characterId, input.outputSlotIndex],
      );
      if (
        destSlot.rowCount &&
        destSlot.rowCount > 0 &&
        destSlot.rows[0].item_id !== recipe.output_item_id
      ) {
        throw new ConflictException(
          `Output slot ${input.outputSlotIndex} is occupied by '${destSlot.rows[0].item_id}'.`,
        );
      }

      // Verify & deduct every required ingredient from server-owned recipe.
      for (const ing of recipe.ingredients) {
        const stacks = await client.query<InventoryRow>(
          `SELECT id, character_id, item_id, quantity, slot_index, metadata
           FROM player_inventory
           WHERE character_id = $1 AND item_id = $2
           ORDER BY slot_index ASC
           FOR UPDATE`,
          [input.characterId, ing.itemId],
        );
        const have = stacks.rows.reduce((sum, r) => sum + r.quantity, 0);
        if (have < ing.quantity) {
          throw new ConflictException(
            `Insufficient '${ing.itemId}' (have ${have}, need ${ing.quantity}).`,
          );
        }

        let remaining = ing.quantity;
        for (const s of stacks.rows) {
          if (remaining <= 0) break;
          const take = Math.min(remaining, s.quantity);
          if (take === s.quantity) {
            await client.query(`DELETE FROM player_inventory WHERE id = $1`, [s.id]);
          } else {
            await client.query(`UPDATE player_inventory SET quantity = quantity - $1 WHERE id = $2`, [
              take,
              s.id,
            ]);
          }
          remaining -= take;
        }

        await client.query(
          `INSERT INTO item_transactions
             (id, idempotency_key, tx_type, character_id, item_id, quantity_delta, metadata)
           VALUES ($1, $2, 'craft', $3, $4, $5, $6::jsonb)`,
          [
            randomUUID(),
            `${input.idempotencyKey}:in:${ing.itemId}`,
            input.characterId,
            ing.itemId,
            -ing.quantity,
            JSON.stringify({ recipeId: recipe.recipe_id }),
          ],
        );
      }

      // Grant crafted output.
      let outputRow: InventoryRow;
      if (destSlot.rowCount && destSlot.rowCount > 0) {
        const updated = await client.query<InventoryRow>(
          `UPDATE player_inventory
           SET quantity = quantity + $1
           WHERE id = $2
           RETURNING id, character_id, item_id, quantity, slot_index, metadata`,
          [recipe.output_quantity, destSlot.rows[0].id],
        );
        outputRow = updated.rows[0];
      } else {
        const inserted = await client.query<InventoryRow>(
          `INSERT INTO player_inventory (id, character_id, item_id, quantity, slot_index, metadata)
           VALUES ($1, $2, $3, $4, $5, '{}'::jsonb)
           RETURNING id, character_id, item_id, quantity, slot_index, metadata`,
          [
            randomUUID(),
            input.characterId,
            recipe.output_item_id,
            recipe.output_quantity,
            input.outputSlotIndex,
          ],
        );
        outputRow = inserted.rows[0];
      }

      await client.query(
        `INSERT INTO item_transactions
           (id, idempotency_key, tx_type, character_id, item_id, quantity_delta, metadata)
         VALUES ($1, $2, 'craft', $3, $4, $5, $6::jsonb)`,
        [
          randomUUID(),
          input.idempotencyKey,
          input.characterId,
          recipe.output_item_id,
          recipe.output_quantity,
          JSON.stringify({ recipeId: recipe.recipe_id, outputSlotIndex: input.outputSlotIndex }),
        ],
      );

      return {
        recipeId: recipe.recipe_id,
        outputItemId: recipe.output_item_id,
        outputQuantity: recipe.output_quantity,
        slot: outputRow,
      };
    });
  }
}
