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

@Public()
@Controller('auth')
export class AuthController {
  constructor(private readonly authService: AuthService) {}

  @Post('dev-login')
  devLogin(@Body() dto: DevLoginDto) {
    return this.authService.devLogin(dto.providerId);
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
