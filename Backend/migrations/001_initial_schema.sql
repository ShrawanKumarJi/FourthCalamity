CREATE TABLE IF NOT EXISTS accounts (
    id UUID PRIMARY KEY,
    provider_id VARCHAR(255) UNIQUE NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS characters (
    id UUID PRIMARY KEY,
    account_id UUID NOT NULL REFERENCES accounts(id) ON DELETE CASCADE,
    character_name VARCHAR(40) NOT NULL,
    level INTEGER NOT NULL DEFAULT 1 CHECK (level >= 1),
    experience BIGINT NOT NULL DEFAULT 0 CHECK (experience >= 0),
    region_id VARCHAR(100) NOT NULL DEFAULT 'ashlands',
    position_x DOUBLE PRECISION NOT NULL DEFAULT 0,
    position_y DOUBLE PRECISION NOT NULL DEFAULT 0,
    position_z DOUBLE PRECISION NOT NULL DEFAULT 0,
    updated_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS player_inventory (
    id UUID PRIMARY KEY,
    character_id UUID NOT NULL REFERENCES characters(id) ON DELETE CASCADE,
    item_id VARCHAR(100) NOT NULL,
    quantity INTEGER NOT NULL CHECK (quantity > 0),
    slot_index INTEGER NOT NULL CHECK (slot_index >= 0),
    metadata JSONB NOT NULL DEFAULT '{}'::jsonb,
    UNIQUE(character_id, slot_index)
);

CREATE TABLE IF NOT EXISTS settlements (
    id UUID PRIMARY KEY,
    owner_character_id UUID NOT NULL REFERENCES characters(id) ON DELETE CASCADE,
    region_id VARCHAR(100) NOT NULL,
    settlement_name VARCHAR(100),
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS settlement_structures (
    id UUID PRIMARY KEY,
    settlement_id UUID NOT NULL REFERENCES settlements(id) ON DELETE CASCADE,
    structure_type VARCHAR(100) NOT NULL,
    transform JSONB NOT NULL,
    health REAL NOT NULL CHECK (health >= 0),
    structure_data JSONB NOT NULL DEFAULT '{}'::jsonb
);

CREATE TABLE IF NOT EXISTS factions (
    id UUID PRIMARY KEY,
    faction_name VARCHAR(100) UNIQUE NOT NULL,
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS faction_members (
    faction_id UUID NOT NULL REFERENCES factions(id) ON DELETE CASCADE,
    character_id UUID NOT NULL REFERENCES characters(id) ON DELETE CASCADE,
    role VARCHAR(50) NOT NULL,
    PRIMARY KEY(faction_id, character_id)
);

CREATE INDEX IF NOT EXISTS idx_characters_account ON characters(account_id);
CREATE INDEX IF NOT EXISTS idx_inventory_character ON player_inventory(character_id);
CREATE INDEX IF NOT EXISTS idx_structures_settlement ON settlement_structures(settlement_id);
