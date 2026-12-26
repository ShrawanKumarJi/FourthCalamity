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
  });
});
