import { randomUUID } from 'crypto';

const SAFE_REQUEST_ID = /^[a-zA-Z0-9._-]{1,64}$/;

export interface HttpLikeReq {
  method?: string;
  originalUrl?: string;
  url?: string;
  ip?: string;
  headers: Record<string, string | string[] | undefined>;
}

export interface HttpLikeRes {
  statusCode: number;
  setHeader: (name: string, value: string | number) => void;
  on: (event: 'finish', cb: () => void) => void;
}

export function resolveRequestId(rawHeader?: string | string[]): string {
  const candidate = Array.isArray(rawHeader) ? rawHeader[0] : rawHeader;
  const trimmed = candidate?.trim();
  if (trimmed && SAFE_REQUEST_ID.test(trimmed)) {
    return trimmed;
  }
  return randomUUID();
}

export function createRequestLoggerMiddleware() {
  return (req: HttpLikeReq, res: HttpLikeRes, next: () => void): void => {
    const start = Date.now();
    const requestId = resolveRequestId(req.headers['x-request-id']);
    res.setHeader('X-Request-Id', requestId);

    res.on('finish', () => {
      const path = (req.originalUrl ?? req.url ?? '/').split('?')[0];
      if (path === '/api/health' && res.statusCode < 400) {
        return;
      }
      const entry = {
        level: res.statusCode >= 500 ? 'error' : res.statusCode >= 400 ? 'warn' : 'info',
        requestId,
        method: req.method ?? 'GET',
        path,
        status: res.statusCode,
        durationMs: Date.now() - start,
        ip: req.ip ?? 'unknown',
        timestamp: new Date().toISOString(),
      };
      console.log(JSON.stringify(entry));
    });

    next();
  };
}
