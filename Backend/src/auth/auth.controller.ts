import { Body, Controller, Get, Headers, Post } from '@nestjs/common';
import { IsString, Length } from 'class-validator';
import { AuthService } from './auth.service';
import { Public } from './public.decorator';
import { extractBearerToken } from './security-config';

class DevLoginDto {
  @IsString()
  @Length(3, 128)
  providerId: string;
}

class ExchangeTokenDto {
  @IsString()
  @Length(16, 8192)
  idToken: string;
}

@Public()
@Controller('auth')
export class AuthController {
  constructor(private readonly authService: AuthService) {}

  @Post('dev-login')
  devLogin(@Body() dto: DevLoginDto) {
    return this.authService.devLogin(dto.providerId);
  }

  @Post('exchange')
  exchange(@Body() dto: ExchangeTokenDto) {
    return this.authService.exchangeIdToken(dto.idToken);
  }

  @Get('session')
  verifySession(@Headers('authorization') authHeader?: string) {
    return this.authService.verifySession(extractBearerToken(authHeader));
  }

  @Post('logout')
  logout(@Headers('authorization') authHeader?: string) {
    return this.authService.logout(extractBearerToken(authHeader));
  }
}
