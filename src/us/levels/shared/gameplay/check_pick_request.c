#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_00434048 (src/levels/shared/L40_00434048.c) */
/* localdecomp:start func_L40_004334E0 */
extern s32 consistency_check_config_us[];
extern s32 rand_below_mp_us(s32);
extern s32 func_0019D650(void);
extern s32 ring_entry_add(s32);
extern s32 ring_entry_pick_random(void);
extern s32 check_value_register(s32 a0);

/* Picks a random id by weighted odds from global option bits, retrying up to 20 times through
 * `ring_entry_add` or `check_value_register`, writes the id and a kind flag through its two pointers,
 * and returns the last result. */
s32 check_pick_request(s32 *a0, u8 *a1) {
    s32 a;
    s32 b;
    s32 c;
    s32 r;
    s32 i;
    s32 res;

    *a0 = -1;
    *a1 = 0;
    a = 0;
    b = 75;
    c = 25;
    if (consistency_check_config_us[0] & 2) a = b;
    if (!(consistency_check_config_us[0] & 1)) b = 0;
    if (consistency_check_config_us[1] == 0) c = 0;
    r = rand_below_mp_us(b + a + c);
    if (r <= b) {
        *a0 = func_0019D650() & ~1;
        res = ring_entry_add(*a0);
        for (i = 0; res == 0; i++) {
            *a0 = func_0019D650() & ~1;
            res = ring_entry_add(*a0);
            if (i == 20) break;
        }
    } else if (r - b <= c) {
        *a0 = func_0019D650() & ~1;
        res = check_value_register(*a0);
        *a1 = 1;
        for (i = 0; res == 0; i++) {
            *a0 = func_0019D650() & ~1;
            res = check_value_register(*a0);
            if (i == 20) break;
        }
    } else {
        *a0 = ring_entry_pick_random();
        res = check_value_register(*a0);
        *a1 = 1;
        for (i = 0; res == 0; i++) {
            *a0 = ring_entry_pick_random();
            res = ring_entry_add(*a0);
            if (i == 20) break;
        }
    }
    return res;
}
/* localdecomp:end func_L40_004334E0 */
