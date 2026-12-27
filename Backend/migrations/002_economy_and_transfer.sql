-- Phase 2: Immutable transaction ledger (anti-duplication / idempotency),
-- shared settlement permissions, and regional calamity world events.

CREATE TABLE IF NOT EXISTS item_transactions (
    id UUID PRIMARY KEY,
    idempotency_key VARCHAR(128) UNIQUE NOT NULL,
    tx_type VARCHAR(40) NOT NULL CHECK (tx_type IN ('harvest', 'craft', 'trade', 'build', 'admin')),
    character_id UUID NOT NULL REFERENCES characters(id) ON DELETE CASCADE,
    counterparty_character_id UUID REFERENCES characters(id) ON DELETE SET NULL,
    item_id VARCHAR(100) NOT NULL,
    quantity_delta INTEGER NOT NULL,
    metadata JSONB NOT NULL DEFAULT '{}'::jsonb,
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS settlement_permissions (
    settlement_id UUID NOT NULL REFERENCES settlements(id) ON DELETE CASCADE,
    character_id UUID NOT NULL REFERENCES characters(id) ON DELETE CASCADE,
    role VARCHAR(32) NOT NULL CHECK (role IN ('owner', 'builder', 'member')),
    granted_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    PRIMARY KEY (settlement_id, character_id)
);

CREATE TABLE IF NOT EXISTS world_events (
    id UUID PRIMARY KEY,
    region_id VARCHAR(100) NOT NULL,
    event_type VARCHAR(64) NOT NULL,
    calamity_phase SMALLINT NOT NULL CHECK (calamity_phase >= 0),
    payload JSONB NOT NULL DEFAULT '{}'::jsonb,
    started_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    ended_at TIMESTAMPTZ
);

CREATE INDEX IF NOT EXISTS idx_item_tx_character ON item_transactions(character_id, created_at DESC);
CREATE INDEX IF NOT EXISTS idx_world_events_region ON world_events(region_id, started_at DESC);
