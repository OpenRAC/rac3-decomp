#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00609990 */
extern s32 func_L01_003EE980(void);
extern s32 sphere_gravity_mode(void);
extern u32 hero_intended_velocity_us[];
__asm__(".extern D_L39_00244000, 16");
extern s32 pending_cutscene_id_mp_us;

/* Returns 1 and records the id when two optional checks (matching the current values of two
 * getters, -1 meaning any) pass and its bit is not set in a global bit array, else returns 0. */
s32 queue_unseen_transition_cutscene_mp_us(s32 a, s32 b, u32 c) {
    s32 none = -1;
    u32 idx;

    if (a != none && func_L01_003EE980() != a) {
        return 0;
    }
    if (b != none && sphere_gravity_mode() != b) {
        return 0;
    }
    idx = c >> 2;
    if (hero_intended_velocity_us[idx] & (1 << (c & 0x1F))) {
        return 0;
    }
    pending_cutscene_id_mp_us = c;
    return 1;
}
/* localdecomp:end func_L39_00609990 */
