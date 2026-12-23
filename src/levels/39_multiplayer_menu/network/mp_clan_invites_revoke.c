#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_006C99F0.c, which this file was cut from */
s32 level_sound_play_now(s32, s32, s32);
extern s32 *mp_lobby_context;
extern u8 *mp_menu_manager;

/* localdecomp:start func_L39_006CA268 */
/* pattern from L39_0068DDC8.c: scalar pointer with .extern size hint */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern s32 mp_clan_revoke_invite(void *);

/* mp_clan_invites_revoke: (screen) Request cancellation and flag the outgoing list for refresh.
 * Return 1. The caller also passes the selected id. */
s32 mp_clan_invites_revoke(u8 *screen)
{
    mp_clan_revoke_invite((void *)mp_lobby_context[0x38 / 4]);
    screen[0x2A8] = 1;
    return 1;
}
/* localdecomp:end func_L39_006CA268 */

LINKER_REMNANT("asm/levels", func_L39_006CA2A8);
