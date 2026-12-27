import {
  ServiceUnavailableException,
  UnauthorizedException,
} from '@nestjs/common';
import {
  createHmac,
  createPublicKey,
  createVerify,
  JsonWebKey,
  KeyObject,
  timingSafeEqual,
} from 'crypto';

export interface JwtHeader {
  alg?: string;
  typ?: string;
  kid?: string;
}

export interface JwtClaims {
  sub?: string;
  iss?: string;
  aud?: string | string[];
  exp?: number;
  nbf?: number;
  [key: string]: unknown;
}

export interface JwtVerifierConfig {
  jwksUrl?: string;
  publicKeyPem?: string;
  hs256Secret?: string;
  issuer?: string;
  audience?: string;
  providerPrefix?: string;
  jwksCacheTtlMs?: number;
  clockSkewSeconds?: number;
}

interface JwksResponse {
  keys?: Array<JsonWebKey & { kid?: string; kty?: string; use?: string; alg?: string }>;
}

function decodeBase64UrlJson<T>(segment: string): T {
  try {
    const raw = Buffer.from(segment, 'base64url').toString('utf8');
    return JSON.parse(raw) as T;
  } catch {
    throw new UnauthorizedException('Malformed JWT encoding.');
  }
}

export function loadJwtConfigFromEnv(env: NodeJS.ProcessEnv = process.env): JwtVerifierConfig {
  return {
    jwksUrl: env.AUTH_JWKS_URL?.trim() || undefined,
    publicKeyPem: env.AUTH_JWT_PUBLIC_KEY?.replace(/\\n/g, '\n').trim() || undefined,
    hs256Secret: env.AUTH_JWT_HS256_SECRET?.trim() || undefined,
    issuer: env.AUTH_JWT_ISSUER?.trim() || undefined,
    audience: env.AUTH_JWT_AUDIENCE?.trim() || undefined,
    providerPrefix: env.AUTH_PROVIDER_PREFIX?.trim() || 'eos',
    jwksCacheTtlMs: Number(env.AUTH_JWKS_CACHE_TTL_MS ?? 600_000),
    clockSkewSeconds: 30,
  };
}

export class JwtVerifier {
  private jwksCache: { fetchedAt: number; keys: Map<string, KeyObject> } | null = null;

  constructor(private readonly config: JwtVerifierConfig) {}

  get providerPrefix(): string {
    return this.config.providerPrefix || 'eos';
  }

  isConfigured(): boolean {
    return Boolean(this.config.jwksUrl || this.config.publicKeyPem || this.config.hs256Secret);
  }

  async verify(token: string, nowSeconds: number = Math.floor(Date.now() / 1000)): Promise<JwtClaims> {
    if (!this.isConfigured()) {
      throw new ServiceUnavailableException(
        'External JWT auth is not configured (set AUTH_JWKS_URL, AUTH_JWT_PUBLIC_KEY, or AUTH_JWT_HS256_SECRET).',
      );
    }

    const parts = token.split('.');
    if (parts.length !== 3 || !parts[0] || !parts[1] || !parts[2]) {
      throw new UnauthorizedException('Invalid JWT structure.');
    }

    const [headerB64, payloadB64, sigB64] = parts;
    const header = decodeBase64UrlJson<JwtHeader>(headerB64);
    const claims = decodeBase64UrlJson<JwtClaims>(payloadB64);
    const signingInput = `${headerB64}.${payloadB64}`;

    if (header.alg === 'HS256') {
      if (!this.config.hs256Secret) {
        throw new UnauthorizedException('HS256 tokens are not accepted.');
      }
      this.verifyHs256(signingInput, sigB64, this.config.hs256Secret);
    } else if (header.alg === 'RS256') {
      if (!this.config.publicKeyPem && !this.config.jwksUrl) {
        throw new UnauthorizedException('RS256 tokens are not accepted.');
      }
      const key = await this.resolveRsaPublicKey(header.kid);
      this.verifyRs256(signingInput, sigB64, key);
    } else {
      throw new UnauthorizedException(`Unsupported JWT algorithm '${header.alg ?? 'none'}'.`);
    }

    this.validateClaims(claims, nowSeconds);
    return claims;
  }

  private verifyHs256(signingInput: string, sigB64: string, secret: string): void {
    const expected = createHmac('sha256', secret).update(signingInput).digest();
    const provided = Buffer.from(sigB64, 'base64url');
    if (provided.length !== expected.length || !timingSafeEqual(provided, expected)) {
      throw new UnauthorizedException('Invalid JWT signature.');
    }
  }

  private verifyRs256(signingInput: string, sigB64: string, key: KeyObject): void {
    const verifier = createVerify('RSA-SHA256');
    verifier.update(signingInput);
    verifier.end();
    const sig = Buffer.from(sigB64, 'base64url');
    if (!verifier.verify(key, sig)) {
      throw new UnauthorizedException('Invalid JWT signature.');
    }
  }

  private async resolveRsaPublicKey(kid?: string): Promise<KeyObject> {
    if (this.config.publicKeyPem) {
      return createPublicKey(this.config.publicKeyPem);
    }
    if (!this.config.jwksUrl) {
      throw new UnauthorizedException('No RSA public key source configured.');
    }

    const ttlMs = this.config.jwksCacheTtlMs ?? 600_000;
    const now = Date.now();
    if (!this.jwksCache || now - this.jwksCache.fetchedAt > ttlMs) {
      await this.refreshJwks();
    }

    const keys = this.jwksCache?.keys;
    if (!keys || keys.size === 0) {
      throw new UnauthorizedException('JWKS keyset is empty.');
    }
    if (kid && keys.has(kid)) {
      return keys.get(kid)!;
    }
    // Retry once in case the identity provider rotated keys.
    if (kid) {
      await this.refreshJwks();
      if (this.jwksCache?.keys.has(kid)) {
        return this.jwksCache.keys.get(kid)!;
      }
      throw new UnauthorizedException(`Unknown JWT key id '${kid}'.`);
    }
    return keys.values().next().value!;
  }

  private async refreshJwks(): Promise<void> {
    if (!this.config.jwksUrl) return;
    let data: JwksResponse;
    try {
      const res = await fetch(this.config.jwksUrl);
      if (!res.ok) {
        throw new Error(`HTTP ${res.status}`);
      }
      data = (await res.json()) as JwksResponse;
    } catch {
      throw new ServiceUnavailableException('Failed to fetch JWKS keys from identity provider.');
    }

    const map = new Map<string, KeyObject>();
    for (const jwk of data.keys ?? []) {
      if (jwk.kty !== 'RSA') continue;
      if (jwk.use && jwk.use !== 'sig') continue;
      try {
        const keyObj = createPublicKey({ key: jwk, format: 'jwk' });
        const id = jwk.kid ?? `key-${map.size}`;
        map.set(id, keyObj);
      } catch {
        // Skip malformed individual keys; keep valid ones.
      }
    }
    this.jwksCache = { fetchedAt: Date.now(), keys: map };
  }

  private validateClaims(claims: JwtClaims, nowSeconds: number): void {
    const skew = this.config.clockSkewSeconds ?? 30;
    if (typeof claims.sub !== 'string' || claims.sub.trim().length === 0) {
      throw new UnauthorizedException('JWT missing required sub claim.');
    }
    if (typeof claims.exp !== 'number' || !Number.isFinite(claims.exp)) {
      throw new UnauthorizedException('JWT missing required exp claim.');
    }
    if (claims.exp + skew <= nowSeconds) {
      throw new UnauthorizedException('JWT has expired.');
    }
    if (typeof claims.nbf === 'number' && claims.nbf - skew > nowSeconds) {
      throw new UnauthorizedException('JWT is not yet valid.');
    }
    if (this.config.issuer && claims.iss !== this.config.issuer) {
      throw new UnauthorizedException('JWT issuer mismatch.');
    }
    if (this.config.audience) {
      const aud = claims.aud;
      const matches = Array.isArray(aud)
        ? aud.includes(this.config.audience)
        : aud === this.config.audience;
      if (!matches) {
        throw new UnauthorizedException('JWT audience mismatch.');
      }
    }
  }
}
