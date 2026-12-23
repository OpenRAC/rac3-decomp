#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006C40A8 */
__asm__(".extern D_L39_0024D760, 16");
extern u8 *mp_lobby_context;
extern s32 timer_tick(void *);
extern void mp_clan_refresh(void *, s32);
extern s32 mp_clan_get_opponent(void *, void *, void *);
extern void mp_staging_leave(void *, s32, s32, s32);

/* mp_staging_check_clan: (screen) Periodically refresh clan status. Return 1 after leaving an
 * invalid challenge, otherwise 0. */
s32 mp_staging_check_clan(u8 *screen) {
    s32 challenge[2];
    void *clan = *(void **)(mp_lobby_context + 0x38);
    timer_tick(screen + 0x2C4);
    if (*(s32 *)(screen + 0x2C4) <= 0) {
        s32 delay;
        mp_clan_refresh(clan, 0);
        if (*(s32 *)(screen + 0x2CC) == 2) {
            if (mp_clan_get_opponent(clan, &challenge[0], &challenge[1]) == 0) {
                mp_staging_leave(screen, 1, 0, -1);
                return 1;
            }
            delay = 0x2EE;
        } else {
            delay = 0x7530;
        }
        *(s32 *)(screen + 0x2C4) = delay;
    }
    return 0;
}
/* localdecomp:end func_L39_006C40A8 */
