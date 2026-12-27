export interface RateLimitResult {
  allowed: boolean;
  limit: number;
  remaining: number;
  retryAfterSeconds: number;
}

interface Bucket {
  count: number;
  resetAt: number;
}

export class FixedWindowRateLimiter {
  private readonly buckets = new Map<string, Bucket>();
  private lastPrune = 0;

  constructor(
    private readonly windowMs: number,
    private readonly maxRequests: number,
  ) {}

  check(key: string, now: number = Date.now()): RateLimitResult {
    if (now - this.lastPrune > this.windowMs) {
      this.prune(now);
      this.lastPrune = now;
    }

    let bucket = this.buckets.get(key);
    if (!bucket || now >= bucket.resetAt) {
      bucket = { count: 0, resetAt: now + this.windowMs };
      this.buckets.set(key, bucket);
    }

    bucket.count += 1;
    const allowed = bucket.count <= this.maxRequests;
    const remaining = Math.max(0, this.maxRequests - bucket.count);
    const retryAfterSeconds = Math.max(1, Math.ceil((bucket.resetAt - now) / 1000));

    return {
      allowed,
      limit: this.maxRequests,
      remaining,
      retryAfterSeconds,
    };
  }

  private prune(now: number): void {
    for (const [k, b] of this.buckets.entries()) {
      if (now >= b.resetAt) {
        this.buckets.delete(k);
      }
    }
  }
}

export function createRateLimiterMiddleware(env: NodeJS.ProcessEnv = process.env) {
  const windowMs = Math.max(1000, Number(env.RATE_LIMIT_WINDOW_MS ?? 60_000));
  const maxRequests = Math.max(1, Number(env.RATE_LIMIT_MAX_REQUESTS ?? 120));
  const limiter = new FixedWindowRateLimiter(windowMs, maxRequests);

  return (
    req: { originalUrl?: string; url?: string; ip?: string; headers: Record<string, string | string[] | undefined> },
    res: {
      status: (code: number) => { json: (body: unknown) => void };
      setHeader: (name: string, value: string | number) => void;
    },
    next: () => void,
  ): void => {
    const path = (req.originalUrl ?? req.url ?? '/').split('?')[0];
    if (path === '/api/health') {
      next();
      return;
    }

    const fwd = req.headers['x-forwarded-for'];
    const rawKey = (Array.isArray(fwd) ? fwd[0] : fwd)?.split(',')[0]?.trim() || req.ip || 'unknown';
    const result = limiter.check(rawKey);

    res.setHeader('X-RateLimit-Limit', result.limit);
    res.setHeader('X-RateLimit-Remaining', result.remaining);

    if (!result.allowed) {
      res.setHeader('Retry-After', result.retryAfterSeconds);
      res.status(429).json({
        statusCode: 429,
        message: 'Too many requests. Please slow down and retry.',
        retryAfterSeconds: result.retryAfterSeconds,
      });
      return;
    }

    next();
  };
}
