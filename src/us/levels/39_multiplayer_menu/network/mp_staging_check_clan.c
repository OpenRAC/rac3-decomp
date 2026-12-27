#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006C1590 */
__asm__(".extern D_L39_0024D860, 16");
extern struct MpLobbyContext *mp_lobby_context_us;
extern s32 timer_tick_us(void *);
extern void mp_clan_refresh_us(void *, s32);
extern s32 mp_clan_get_opponent(void *, void *, void *);
extern void mp_staging_leave(void *, s32, s32, s32);

/*
 * Ticks a countdown; when it expires calls `mp_clan_refresh_us` and, in mode 2, polls
 * `mp_clan_get_opponent` and calls `mp_staging_leave` and returns 1 if it fails, otherwise
 * restarts the timer (900 or 36000).
 */
s32 mp_staging_check_clan_us(struct MpStagingCheckClanScreen *obj) {
    s32 buf[2];
    void *h = mp_lobby_context_us->clan;
    timer_tick_us(&obj->delay);
    if (obj->delay <= 0) {
        s32 r;
        mp_clan_refresh_us(h, 0);
        if (obj->unk_2CC == 2) {
            if (mp_clan_get_opponent(h, &buf[0], &buf[1]) == 0) {
                mp_staging_leave(obj, 1, 0, -1);
                return 1;
            }
            r = 900;
        } else {
            r = 36000;
        }
        obj->delay = r;
    }
    return 0;
}
/* localdecomp:end func_L39_006C1590 */
