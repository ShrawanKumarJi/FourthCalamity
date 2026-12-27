-- Phase 3: Persistent character survival vitals and server-owned crafting recipes.

ALTER TABLE characters
    ADD COLUMN IF NOT EXISTS health REAL NOT NULL DEFAULT 100 CHECK (health >= 0 AND health <= 100),
    ADD COLUMN IF NOT EXISTS stamina REAL NOT NULL DEFAULT 100 CHECK (stamina >= 0 AND stamina <= 100),
    ADD COLUMN IF NOT EXISTS hunger REAL NOT NULL DEFAULT 100 CHECK (hunger >= 0 AND hunger <= 100),
    ADD COLUMN IF NOT EXISTS hydration REAL NOT NULL DEFAULT 100 CHECK (hydration >= 0 AND hydration <= 100),
    ADD COLUMN IF NOT EXISTS radiation REAL NOT NULL DEFAULT 0 CHECK (radiation >= 0 AND radiation <= 100);

CREATE TABLE IF NOT EXISTS crafting_recipes (
    recipe_id VARCHAR(100) PRIMARY KEY,
    display_name VARCHAR(120) NOT NULL,
    ingredients JSONB NOT NULL,
    output_item_id VARCHAR(100) NOT NULL,
    output_quantity INTEGER NOT NULL CHECK (output_quantity > 0),
    craft_duration_seconds REAL NOT NULL DEFAULT 0 CHECK (craft_duration_seconds >= 0)
);

-- Seed starter Phase 1 recipes (server is the single source of truth for costs/outputs).
INSERT INTO crafting_recipes (recipe_id, display_name, ingredients, output_item_id, output_quantity, craft_duration_seconds)
VALUES
    ('floor',   'Floor Module',     '[{"itemId":"scrap_metal","quantity":1}]'::jsonb, 'floor_module',    1, 0),
    ('wall',    'Wall Module',      '[{"itemId":"scrap_metal","quantity":2}]'::jsonb, 'wall_module',     1, 0),
    ('shield',  'Calamity Shield',  '[{"itemId":"scrap_metal","quantity":4}]'::jsonb, 'calamity_shield', 1, 1.5),
    ('water',   'Purified Water',   '[{"itemId":"scrap_metal","quantity":2}]'::jsonb, 'purified_water',  1, 0),
    ('antirad', 'Anti-Rad Dose',    '[{"itemId":"scrap_metal","quantity":3}]'::jsonb, 'anti_rad',        1, 0)
ON CONFLICT (recipe_id) DO NOTHING;
