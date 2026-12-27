import { SetMetadata } from '@nestjs/common';

export const IS_PUBLIC_KEY = 'fc_is_public';
export const REQUIRE_SERVER_KEY = 'fc_require_server_key';

/** Marks an endpoint as accessible without a session token or server key. */
export const Public = () => SetMetadata(IS_PUBLIC_KEY, true);

/** Marks an endpoint as restricted to dedicated game servers / World Ops via X-Server-Key. */
export const RequireServerKey = () => SetMetadata(REQUIRE_SERVER_KEY, true);
