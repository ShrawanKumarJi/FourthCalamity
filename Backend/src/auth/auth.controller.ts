import { Body, Controller, Get, Headers, Post } from '@nestjs/common';
import { IsString, Length } from 'class-validator';
import { AuthService } from './auth.service';

class DevLoginDto {
  @IsString()
  @Length(3, 128)
  providerId: string;
}

function extractBearer(authHeader?: string): string | undefined {
  if (!authHeader) return undefined;
  const [scheme, token] = authHeader.split(' ');
  return scheme?.toLowerCase() === 'bearer' && token ? token.trim() : undefined;
}

@Controller('auth')
export class AuthController {
  constructor(private readonly authService: AuthService) {}

  @Post('dev-login')
  devLogin(@Body() dto: DevLoginDto) {
    return this.authService.devLogin(dto.providerId);
  }

  @Get('session')
  verifySession(@Headers('authorization') authHeader?: string) {
    return this.authService.verifySession(extractBearer(authHeader));
  }

  @Post('logout')
  logout(@Headers('authorization') authHeader?: string) {
    return this.authService.logout(extractBearer(authHeader));
  }
}
