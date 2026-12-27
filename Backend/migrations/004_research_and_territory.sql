-- Phase 5: Discovery & Research catalog + Faction Territory Control.

CREATE TABLE IF NOT EXISTS discovery_definitions (
    discovery_id VARCHAR(100) PRIMARY KEY,
    region_id VARCHAR(100) NOT NULL,
    discovery_type VARCHAR(32) NOT NULL CHECK (discovery_type IN ('research_log', 'anomaly', 'blueprint', 'bio_sample')),
    title VARCHAR(140) NOT NULL,
    xp_reward INTEGER NOT NULL DEFAULT 50 CHECK (xp_reward >= 0)
);

CREATE TABLE IF NOT EXISTS character_discoveries (
    character_id UUID NOT NULL REFERENCES characters(id) ON DELETE CASCADE,
    discovery_id VARCHAR(100) NOT NULL REFERENCES discovery_definitions(discovery_id) ON DELETE CASCADE,
    discovered_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
    PRIMARY KEY (character_id, discovery_id)
);

CREATE TABLE IF NOT EXISTS territory_claims (
    zone_id VARCHAR(100) PRIMARY KEY,
    region_id VARCHAR(100) NOT NULL,
    faction_id UUID NOT NULL REFERENCES factions(id) ON DELETE CASCADE,
    claimed_by_character_id UUID REFERENCES characters(id) ON DELETE SET NULL,
    claimed_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

INSERT INTO discovery_definitions (discovery_id, region_id, discovery_type, title, xp_reward)
VALUES
    ('log_shelter_zero',      'ashlands', 'research_log', 'Shelter Zero Evacuation Log #01', 50),
    ('signal_broken_metro',   'ashlands', 'anomaly',      'Subterranean Pulse — Broken Metro', 120),
    ('sample_crimson_basin',  'ashlands', 'bio_sample',   'Mutated Spore Sample — Crimson Basin', 150),
    ('bp_calamity_shield',    'ashlands', 'blueprint',    'MK-I Calamity Shield Schematic', 200)
ON CONFLICT (discovery_id) DO NOTHING;

CREATE INDEX IF NOT EXISTS idx_territory_region ON territory_claims(region_id);
