import { timingSafeEqual } from 'crypto';

export type AuthEnforcementMode = 'strict' | 'optional';

export function resolveAuthEnforcement(env: NodeJS.ProcessEnv = process.env): AuthEnforcementMode {
  if (env.NODE_ENV === 'production') {
    return 'strict';
  }
  const raw = (env.AUTH_ENFORCEMENT ?? 'optional').trim().toLowerCase();
  return raw === 'strict' ? 'strict' : 'optional';
}

export function timingSafeKeyEquals(provided?: string, expected?: string): boolean {
  if (!provided || !expected) {
    return false;
  }
  const a = Buffer.from(provided, 'utf8');
  const b = Buffer.from(expected, 'utf8');
  if (a.length !== b.length) {
    return false;
  }
  return timingSafeEqual(a, b);
}

export function parseCorsOriginOption(
  env: NodeJS.ProcessEnv = process.env,
): boolean | string[] | ((origin: string | undefined, cb: (err: Error | null, allow?: boolean) => void) => void) {
  const raw = env.CORS_ALLOWED_ORIGINS?.trim();
  if (raw) {
    const allowlist = raw
      .split(',')
      .map((s) => s.trim())
      .filter(Boolean);
    return allowlist;
  }

  if (env.NODE_ENV === 'production') {
    return false;
  }

  // Local development default: allow localhost / 127.0.0.1 and file:// ("null") origins only.
  return (origin, callback) => {
    if (!origin || origin === 'null') {
      callback(null, true);
      return;
    }
    try {
      const parsed = new URL(origin);
      const isLocal = parsed.hostname === 'localhost' || parsed.hostname === '127.0.0.1' || parsed.hostname === '[::1]';
      callback(null, isLocal);
    } catch {
      callback(null, false);
    }
  };
}

export function extractBearerToken(authHeader?: string): string | undefined {
  if (!authHeader) return undefined;
  const [scheme, token] = authHeader.split(' ');
  return scheme?.toLowerCase() === 'bearer' && token ? token.trim() : undefined;
}
