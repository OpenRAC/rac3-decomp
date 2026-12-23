#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/blade_bot_try_dodge.h"

typedef struct {
    f32 f0;
    s32 f4;
} BladeBotAttackRange;

/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, s32);
extern s32 rand_int(s32, s32);

/* localdecomp:start func_L07_003CDB30 */
extern s32 rand_int(s32, s32);
extern s32 debris_mode4_step(void *, s32, s32, f32);
extern void blade_bot_set_state(void *, s32);

/* Tries the three leaping moves in random order and starts the first one that `debris_mode4_step`
   accepts. Returns 1 if one was started. */
s32 blade_bot_try_dodge(void *moby) {
    u8 tried = 0;
    s32 count;
    s32 move;
    s32 i;
    s32 kind;
    s32 direction;
    f32 distance_scale;

    for (count = 3; count > 0; count--) {
        move = rand_int(0, count - 1);
        for (i = 0; i < 3; i++) {
            if (move < i) continue;
            move += (tried >> i) & 1;
        }
        if (move == 2) {
            distance_scale = 1.5f;
            kind = 0;
            direction = -1;
        } else {
            direction = move == 1 ? -1 : 1;
            distance_scale = 1.8f;
            kind = 1;
        }
        if (debris_mode4_step(moby, kind, direction, distance_scale) != 0) {
            blade_bot_set_state(moby, move + 0x12);
            return 1;
        }
        tried = (tried | (1 << move)) & 0xFF;
    }
    return 0;
}
/* localdecomp:end func_L07_003CDB30 */
