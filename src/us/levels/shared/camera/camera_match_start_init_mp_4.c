#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00572798 */
typedef struct { u8 pad[0x1C]; u8 *state; } Entry_572798;
extern Entry_572798 *level_cameras_mp_us;
extern s32 mp_last_local_player_index_us;
extern f32 screen_fade_mp_us;
extern s32 D_L39_002412A8;

/* Returns -1 when a counter at +0x94 is positive; otherwise fades a global value from the entry's
 * timer (/30, clamped 0..1), decrements that timer, and returns 1 or -1 depending on a global flag. */
s32 camera_match_start_check_mp_us(u8 *self) {
    u8 *p;
    f32 f;
    if (*(s32 *)(self + 0x94) > 0) return -1;
    p = level_cameras_mp_us[*(s16 *)(self + 0x84)].state;
    if (!mp_last_local_player_index_us && (*(s16 *)(p + 0x44)) > 0) {
            f = (*(s16 *)(p + 0x44)) / 30.0f;
            if (f > 1.0f) f = 1.0f;
            if (f < 0.0f) f = 0.0f;
            screen_fade_mp_us = f;
            (*(s16 *)(p + 0x44))--;
    }
    return D_L39_002412A8 ? 1 : -1;
}
/* localdecomp:end func_L39_00572798 */
