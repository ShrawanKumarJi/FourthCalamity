import { describe, it } from 'node:test';
import assert from 'node:assert/strict';

const runIntegration = process.env.RUN_INTEGRATION_TESTS === '1';
const baseUrl = process.env.API_BASE_URL ?? 'http://127.0.0.1:3000/api';

describe('Backend Live Integration (PostgreSQL + Redis)', { skip: !runIntegration }, () => {
  it('completes health, login, character, inventory stacking, settlement, and shard flow', async () => {
    const healthRes = await fetch(`${baseUrl}/health`);
    assert.equal(healthRes.status, 200);
    const health = (await healthRes.json()) as { status: string; dependencies: { postgres: string; redis: string } };
    assert.equal(health.status, 'ok');
    assert.equal(health.dependencies.postgres, 'up');
    assert.equal(health.dependencies.redis, 'up');

    const loginRes = await fetch(`${baseUrl}/auth/dev-login`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ providerId: `test-user-${Date.now()}` }),
    });
    assert.equal(loginRes.status, 201);
    const login = (await loginRes.json()) as { account: { id: string }; sessionToken: string };
    assert.ok(login.account.id);
    assert.ok(login.sessionToken);

    const sessRes = await fetch(`${baseUrl}/auth/session`, {
      headers: { authorization: `Bearer ${login.sessionToken}` },
    });
    assert.equal(sessRes.status, 200);
    const sess = (await sessRes.json()) as { accountId: string };
    assert.equal(sess.accountId, login.account.id);

    const logoutRes = await fetch(`${baseUrl}/auth/logout`, {
      method: 'POST',
      headers: { authorization: `Bearer ${login.sessionToken}` },
    });
    assert.equal(logoutRes.status, 201);
    const afterLogout = await fetch(`${baseUrl}/auth/session`, {
      headers: { authorization: `Bearer ${login.sessionToken}` },
    });
    assert.equal(afterLogout.status, 401);

    const charRes = await fetch(`${baseUrl}/characters`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ accountId: login.account.id, characterName: 'Nomad01', regionId: 'ashlands' }),
    });
    assert.equal(charRes.status, 201);
    const character = (await charRes.json()) as { id: string };

    const inv1 = await fetch(`${baseUrl}/characters/${character.id}/inventory/items`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ itemId: 'scrap_metal', quantity: 10, slotIndex: 0 }),
    });
    assert.equal(inv1.status, 201);

    const inv2 = await fetch(`${baseUrl}/characters/${character.id}/inventory/items`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ itemId: 'scrap_metal', quantity: 5, slotIndex: 0 }),
    });
    assert.equal(inv2.status, 201);
    const stacked = (await inv2.json()) as { quantity: number };
    assert.equal(stacked.quantity, 15);

    const conflict = await fetch(`${baseUrl}/characters/${character.id}/inventory/items`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ itemId: 'water_bottle', quantity: 1, slotIndex: 0 }),
    });
    assert.equal(conflict.status, 409);

    const setRes = await fetch(`${baseUrl}/settlements`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        ownerCharacterId: character.id,
        regionId: 'ashlands',
        settlementName: 'Outpost Zero',
      }),
    });
    assert.equal(setRes.status, 201);
    const settlement = (await setRes.json()) as { id: string };

    const structRes = await fetch(`${baseUrl}/settlements/${settlement.id}/structures`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        structureType: 'foundation_metal',
        transform: { x: 0, y: 0, z: 0, yaw: 0 },
        health: 500,
      }),
    });
    assert.equal(structRes.status, 201);

    const hbRes = await fetch(`${baseUrl}/shards/heartbeat`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        shardId: 'ashlands-it-1',
        regionId: 'ashlands',
        host: '127.0.0.1',
        port: 7777,
        playerCount: 1,
        maxPlayers: 32,
      }),
    });
    assert.equal(hbRes.status, 201);

    const shardsRes = await fetch(`${baseUrl}/shards?regionId=ashlands`);
    assert.equal(shardsRes.status, 200);
    const shards = (await shardsRes.json()) as Array<{ shardId: string }>;
    assert.ok(shards.some((s) => s.shardId === 'ashlands-it-1'));

    // Phase 2: Create second character for atomic trade + replay protection test
    const char2Res = await fetch(`${baseUrl}/characters`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ accountId: login.account.id, characterName: 'Settler02', regionId: 'ashlands' }),
    });
    assert.equal(char2Res.status, 201);
    const char2 = (await char2Res.json()) as { id: string };

    const txKey = `trade-${Date.now()}`;
    const tradeRes = await fetch(`${baseUrl}/trades/transfer`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        idempotencyKey: txKey,
        fromCharacterId: character.id,
        toCharacterId: char2.id,
        itemId: 'scrap_metal',
        quantity: 6,
        targetSlotIndex: 0,
      }),
    });
    assert.equal(tradeRes.status, 201);

    // Replay with same idempotency key must be rejected (409 Conflict)
    const replayRes = await fetch(`${baseUrl}/trades/transfer`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        idempotencyKey: txKey,
        fromCharacterId: character.id,
        toCharacterId: char2.id,
        itemId: 'scrap_metal',
        quantity: 6,
        targetSlotIndex: 0,
      }),
    });
    assert.equal(replayRes.status, 409);

    // Verify balances (15 - 6 = 9 on source, 6 on destination)
    const srcInv = (await (await fetch(`${baseUrl}/characters/${character.id}/inventory`)).json()) as Array<{ quantity: number }>;
    const dstInv = (await (await fetch(`${baseUrl}/characters/${char2.id}/inventory`)).json()) as Array<{ quantity: number }>;
    assert.equal(srcInv[0].quantity, 9);
    assert.equal(dstInv[0].quantity, 6);

    // Phase 2: Single-use cross-server transfer token (prepare -> claim OK -> replay 404)
    const prepRes = await fetch(`${baseUrl}/transfers/prepare`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        characterId: character.id,
        sourceShardId: 'ashlands-a',
        destinationRegionId: 'dead_cities',
        positionX: 120.5,
        positionY: -45.2,
        positionZ: 10.0,
      }),
    });
    assert.equal(prepRes.status, 201);
    const prep = (await prepRes.json()) as { transferToken: string };

    const claim1 = await fetch(`${baseUrl}/transfers/claim`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ transferToken: prep.transferToken }),
    });
    assert.equal(claim1.status, 201);
    const claimed = (await claim1.json()) as { destinationRegionId: string };
    assert.equal(claimed.destinationRegionId, 'dead_cities');

    const claim2 = await fetch(`${baseUrl}/transfers/claim`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ transferToken: prep.transferToken }),
    });
    assert.equal(claim2.status, 404);

    // Phase 2+: Factions, Settlement Permissions, and World Events
    const factionRes = await fetch(`${baseUrl}/factions`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ factionName: `Vanguard-${Date.now()}`, founderCharacterId: character.id }),
    });
    assert.equal(factionRes.status, 201);
    const faction = (await factionRes.json()) as { id: string };

    const addMemRes = await fetch(`${baseUrl}/factions/${faction.id}/members`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ characterId: char2.id, role: 'officer' }),
    });
    assert.equal(addMemRes.status, 201);

    const members = (await (await fetch(`${baseUrl}/factions/${faction.id}/members`)).json()) as Array<{ role: string }>;
    assert.equal(members.length, 2);

    const permRes = await fetch(`${baseUrl}/settlements/${settlement.id}/permissions`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ characterId: char2.id, role: 'builder' }),
    });
    assert.equal(permRes.status, 201);

    const perms = (await (await fetch(`${baseUrl}/settlements/${settlement.id}/permissions`)).json()) as Array<{ role: string }>;
    assert.equal(perms.length, 2);

    const evtRes = await fetch(`${baseUrl}/world-events`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        regionId: 'ashlands',
        eventType: 'radiation_storm',
        calamityPhase: 1,
        payload: { intensity: 'high' },
      }),
    });
    assert.equal(evtRes.status, 201);
    const createdEvent = (await evtRes.json()) as { id: string };

    const endEvtRes = await fetch(`${baseUrl}/world-events/${createdEvent.id}/end`, { method: 'POST' });
    assert.equal(endEvtRes.status, 201);
    const endedEvent = (await endEvtRes.json()) as { ended_at: string | null };
    assert.ok(endedEvent.ended_at);

    const events = (await (await fetch(`${baseUrl}/world-events?regionId=ashlands`)).json()) as Array<{ event_type: string }>;
    assert.ok(events.some((e) => e.event_type === 'radiation_storm'));

    // GET factions with member_count
    const factions = (await (await fetch(`${baseUrl}/factions`)).json()) as Array<{ id: string; member_count: number }>;
    const foundFaction = factions.find((f) => f.id === faction.id);
    assert.ok(foundFaction && foundFaction.member_count === 2);

    // GET settlement structures + builder permission check (member rejected 403, builder allowed 201)
    const structuresList = (await (await fetch(`${baseUrl}/settlements/${settlement.id}/structures`)).json()) as Array<{ structure_type: string }>;
    assert.equal(structuresList.length, 1);

    await fetch(`${baseUrl}/settlements/${settlement.id}/permissions`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ characterId: char2.id, role: 'member' }),
    });
    const deniedBuild = await fetch(`${baseUrl}/settlements/${settlement.id}/structures`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        structureType: 'wall_metal',
        transform: { x: 2, y: 0, z: 0, yaw: 0 },
        health: 300,
        actorCharacterId: char2.id,
      }),
    });
    assert.equal(deniedBuild.status, 403);

    await fetch(`${baseUrl}/settlements/${settlement.id}/permissions`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ characterId: char2.id, role: 'builder' }),
    });
    const allowedBuild = await fetch(`${baseUrl}/settlements/${settlement.id}/structures`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        structureType: 'wall_metal',
        transform: { x: 2, y: 0, z: 0, yaw: 0 },
        health: 300,
        actorCharacterId: char2.id,
      }),
    });
    assert.equal(allowedBuild.status, 201);

    // Phase 3: Character vitals snapshot persistence
    const patchRes = await fetch(`${baseUrl}/characters/${character.id}/state`, {
      method: 'PATCH',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        positionX: 12.5,
        positionY: -3.2,
        positionZ: 1.0,
        health: 82.5,
        hunger: 64,
        radiation: 22,
      }),
    });
    assert.equal(patchRes.status, 200);
    const patched = (await patchRes.json()) as { health: number; hunger: number; radiation: number };
    assert.equal(patched.health, 82.5);
    assert.equal(patched.hunger, 64);
    assert.equal(patched.radiation, 22);

    // Phase 3: Server-owned crafting recipes + atomic craft + idempotency replay check
    const recipesRes = await fetch(`${baseUrl}/crafting/recipes`);
    assert.equal(recipesRes.status, 200);
    const recipes = (await recipesRes.json()) as Array<{ recipe_id: string }>;
    assert.ok(recipes.length >= 5 && recipes.some((r) => r.recipe_id === 'wall'));

    const craftKey = `craft-${Date.now()}`;
    const craftRes = await fetch(`${baseUrl}/crafting/execute`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        idempotencyKey: craftKey,
        characterId: character.id,
        recipeId: 'wall',
        outputSlotIndex: 1,
      }),
    });
    assert.equal(craftRes.status, 201);
    const crafted = (await craftRes.json()) as { outputItemId: string; outputQuantity: number };
    assert.equal(crafted.outputItemId, 'wall_module');
    assert.equal(crafted.outputQuantity, 1);

    // Replay same craft idempotency key -> 409 Conflict
    const craftReplay = await fetch(`${baseUrl}/crafting/execute`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        idempotencyKey: craftKey,
        characterId: character.id,
        recipeId: 'wall',
        outputSlotIndex: 1,
      }),
    });
    assert.equal(craftReplay.status, 409);

    // Verify scrap deducted (9 - 2 = 7)
    const afterCraftInv = (await (await fetch(`${baseUrl}/characters/${character.id}/inventory`)).json()) as Array<{ item_id: string; quantity: number }>;
    assert.equal(afterCraftInv.find((s) => s.item_id === 'scrap_metal')?.quantity, 7);
    assert.equal(afterCraftInv.find((s) => s.item_id === 'wall_module')?.quantity, 1);

    // Phase 3: Admin telemetry overview
    const overviewRes = await fetch(`${baseUrl}/admin/overview`);
    assert.equal(overviewRes.status, 200);
    const overview = (await overviewRes.json()) as {
      counts: { accounts: number; characters: number; transactions: number };
      activeShards: Array<{ shardId: string }>;
    };
    assert.ok(overview.counts.accounts >= 1);
    assert.ok(overview.counts.characters >= 2);
    assert.ok(overview.counts.transactions >= 4);
    assert.ok(overview.activeShards.some((s) => s.shardId === 'ashlands-it-1'));

    // Phase 5: Research & Discovery (XP reward awarded once; duplicate rejected 409)
    const catalogRes = await fetch(`${baseUrl}/research/catalog?regionId=ashlands`);
    assert.equal(catalogRes.status, 200);
    const catalog = (await catalogRes.json()) as Array<{ discovery_id: string }>;
    assert.ok(catalog.some((d) => d.discovery_id === 'log_shelter_zero'));

    const disc1 = await fetch(`${baseUrl}/research/discover`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ characterId: character.id, discoveryId: 'log_shelter_zero' }),
    });
    assert.equal(disc1.status, 201);
    const discData = (await disc1.json()) as { xpAwarded: number; totalExperience: number };
    assert.equal(discData.xpAwarded, 50);
    assert.equal(discData.totalExperience, 50);

    const discDup = await fetch(`${baseUrl}/research/discover`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ characterId: character.id, discoveryId: 'log_shelter_zero' }),
    });
    assert.equal(discDup.status, 409);

    const charDiscs = (await (await fetch(`${baseUrl}/research/characters/${character.id}`)).json()) as Array<{ discovery_id: string }>;
    assert.equal(charDiscs.length, 1);

    // Phase 5: Territory claims (member rejected 403, leader allowed 201)
    await fetch(`${baseUrl}/factions/${faction.id}/members`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ characterId: char2.id, role: 'member' }),
    });
    const deniedClaim = await fetch(`${baseUrl}/territories/claim`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        zoneId: 'rust_district',
        regionId: 'ashlands',
        factionId: faction.id,
        actorCharacterId: char2.id,
      }),
    });
    assert.equal(deniedClaim.status, 403);

    const okClaim = await fetch(`${baseUrl}/territories/claim`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({
        zoneId: 'rust_district',
        regionId: 'ashlands',
        factionId: faction.id,
        actorCharacterId: character.id,
      }),
    });
    assert.equal(okClaim.status, 201);

    const territories = (await (await fetch(`${baseUrl}/territories?regionId=ashlands`)).json()) as Array<{ zone_id: string }>;
    assert.ok(territories.some((t) => t.zone_id === 'rust_district'));

    // Phase 10: Invalid X-Server-Key / Bearer token must always return 401
    const badServerKey = await fetch(`${baseUrl}/admin/overview`, {
      headers: { 'x-server-key': 'definitely-wrong-key' },
    });
    assert.equal(badServerKey.status, 401);

    const badBearer = await fetch(`${baseUrl}/characters/${character.id}/state`, {
      method: 'PATCH',
      headers: {
        'content-type': 'application/json',
        authorization: 'Bearer invalid-session-token',
      },
      body: JSON.stringify({ health: 50 }),
    });
    assert.equal(badBearer.status, 401);
  });
});

const testStrictAuth = process.env.TEST_STRICT_AUTH === '1';
const strictServerKey = process.env.BACKEND_SERVER_KEY ?? '';

describe('Backend Strict Auth Mode (AUTH_ENFORCEMENT=strict)', { skip: !testStrictAuth }, () => {
  it('enforces @Public, Bearer session, and X-Server-Key rules end-to-end', async () => {
    // Public health stays 200
    assert.equal((await fetch(`${baseUrl}/health`)).status, 200);

    // Protected route without creds -> 401
    const noAuthChar = await fetch(`${baseUrl}/characters`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ accountId: '00000000-0000-0000-0000-000000000000', characterName: 'Blocked', regionId: 'ashlands' }),
    });
    assert.equal(noAuthChar.status, 401);

    // Server-key route without key -> 401
    assert.equal((await fetch(`${baseUrl}/admin/overview`)).status, 401);

    // Login yields valid Bearer token
    const loginRes = await fetch(`${baseUrl}/auth/dev-login`, {
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify({ providerId: `strict-user-${Date.now()}` }),
    });
    assert.equal(loginRes.status, 201);
    const login = (await loginRes.json()) as { account: { id: string }; sessionToken: string };

    // Player Bearer token works on /characters
    const okChar = await fetch(`${baseUrl}/characters`, {
      method: 'POST',
      headers: {
        'content-type': 'application/json',
        authorization: `Bearer ${login.sessionToken}`,
      },
      body: JSON.stringify({ accountId: login.account.id, characterName: 'StrictNomad', regionId: 'ashlands' }),
    });
    assert.equal(okChar.status, 201);

    // Player Bearer token is forbidden (403) on server-only /admin/overview
    const forbiddenAdmin = await fetch(`${baseUrl}/admin/overview`, {
      headers: { authorization: `Bearer ${login.sessionToken}` },
    });
    assert.equal(forbiddenAdmin.status, 403);

    // Dedicated X-Server-Key passes on /admin/overview
    assert.ok(strictServerKey.length >= 8, 'BACKEND_SERVER_KEY must be set for TEST_STRICT_AUTH=1');
    const okAdmin = await fetch(`${baseUrl}/admin/overview`, {
      headers: { 'x-server-key': strictServerKey },
    });
    assert.equal(okAdmin.status, 200);

    // Phase 12: Production JWT exchange works when AUTH_JWT_HS256_SECRET is configured
    const jwtSecret = process.env.AUTH_JWT_HS256_SECRET;
    if (jwtSecret) {
      const { createHmac } = await import('crypto');
      const hdr = Buffer.from(JSON.stringify({ alg: 'HS256', typ: 'JWT' })).toString('base64url');
      const pld = Buffer.from(
        JSON.stringify({ sub: `jwt-it-${Date.now()}`, exp: Math.floor(Date.now() / 1000) + 300 }),
      ).toString('base64url');
      const sig = createHmac('sha256', jwtSecret).update(`${hdr}.${pld}`).digest('base64url');
      const exRes = await fetch(`${baseUrl}/auth/exchange`, {
        method: 'POST',
        headers: { 'content-type': 'application/json' },
        body: JSON.stringify({ idToken: `${hdr}.${pld}.${sig}` }),
      });
      assert.equal(exRes.status, 201);
      const ex = (await exRes.json()) as { account: { provider_id: string }; sessionToken: string };
      assert.ok(ex.account.provider_id.startsWith('eos:jwt-it-'));
      assert.equal(
        (await fetch(`${baseUrl}/auth/session`, { headers: { authorization: `Bearer ${ex.sessionToken}` } })).status,
        200,
      );
    }
  });
});
