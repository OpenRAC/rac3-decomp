#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006C40A8 (src/levels/39_multiplayer_menu/L39_006C40A8.c) */
/* localdecomp:start func_L39_006C1590 */
__asm__(".extern D_L39_0024D860, 16");
extern u8 *mp_lobby_context_us;
extern s32 func_00388398(void *);
extern void mp_clan_refresh_us(void *, s32);
extern s32 mp_clan_get_opponent(void *, void *, void *);
extern void mp_staging_leave(void *, s32, s32, s32);

/* Ticks a countdown at +0x2C4; when it expires calls `mp_clan_refresh_us` and, in mode 2, polls
 * `mp_clan_get_opponent` and calls `mp_staging_leave` and returns 1 if it fails, otherwise restarts the
 * timer (900 or 36000). */
s32 mp_staging_check_clan_us(u8 *obj) {
    s32 buf[2];
    void *h = *(void **)(mp_lobby_context_us + 0x38);
    func_00388398(obj + 0x2C4);
    if (*(s32 *)(obj + 0x2C4) <= 0) {
        s32 r;
        mp_clan_refresh_us(h, 0);
        if (*(s32 *)(obj + 0x2CC) == 2) {
            if (mp_clan_get_opponent(h, &buf[0], &buf[1]) == 0) {
                mp_staging_leave(obj, 1, 0, -1);
                return 1;
            }
            r = 900;
        } else {
            r = 36000;
        }
        *(s32 *)(obj + 0x2C4) = r;
    }
    return 0;
}
/* localdecomp:end func_L39_006C1590 */
