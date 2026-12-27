import {
  CanActivate,
  ExecutionContext,
  ForbiddenException,
  Injectable,
  UnauthorizedException,
} from '@nestjs/common';
import { Reflector } from '@nestjs/core';
import { AuthService, SessionPayload } from './auth.service';
import { IS_PUBLIC_KEY, REQUIRE_SERVER_KEY } from './public.decorator';
import {
  extractBearerToken,
  resolveAuthEnforcement,
  timingSafeKeyEquals,
} from './security-config';

export interface AuthenticatedRequest {
  headers: Record<string, string | string[] | undefined>;
  fcSession?: SessionPayload;
  fcAuthType?: 'session' | 'server_key';
}

function getHeader(req: AuthenticatedRequest, name: string): string | undefined {
  const value = req.headers[name.toLowerCase()];
  return Array.isArray(value) ? value[0] : value;
}

@Injectable()
export class SessionGuard implements CanActivate {
  constructor(
    private readonly reflector: Reflector,
    private readonly authService: AuthService,
  ) {}

  async canActivate(context: ExecutionContext): Promise<boolean> {
    const isPublic = this.reflector.getAllAndOverride<boolean>(IS_PUBLIC_KEY, [
      context.getHandler(),
      context.getClass(),
    ]);
    if (isPublic) {
      return true;
    }

    const requireServerKey = this.reflector.getAllAndOverride<boolean>(REQUIRE_SERVER_KEY, [
      context.getHandler(),
      context.getClass(),
    ]);

    const req = context.switchToHttp().getRequest<AuthenticatedRequest>();
    const serverKeyHeader = getHeader(req, 'x-server-key');
    const bearerToken = extractBearerToken(getHeader(req, 'authorization'));
    const expectedServerKey = process.env.BACKEND_SERVER_KEY?.trim();

    if (serverKeyHeader !== undefined) {
      if (!expectedServerKey || !timingSafeKeyEquals(serverKeyHeader, expectedServerKey)) {
        throw new UnauthorizedException('Invalid X-Server-Key credential.');
      }
      req.fcAuthType = 'server_key';
      return true;
    }

    if (bearerToken) {
      const session = await this.authService.verifySession(bearerToken);
      if (requireServerKey) {
        throw new ForbiddenException('This endpoint requires a dedicated server X-Server-Key.');
      }
      req.fcSession = session;
      req.fcAuthType = 'session';
      return true;
    }

    const mode = resolveAuthEnforcement();
    if (mode === 'strict') {
      if (requireServerKey) {
        throw new UnauthorizedException('Missing X-Server-Key header.');
      }
      throw new UnauthorizedException('Missing Authorization Bearer token or X-Server-Key header.');
    }

    return true;
  }
}
