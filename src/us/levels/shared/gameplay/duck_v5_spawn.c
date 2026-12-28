#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
extern struct DuckV5Slots duck_v5_slots_us[];
extern struct DuckV5Slots duck_v5_slots_us[64];

/* localdecomp:start func_L01_003D9AB0 */
void duck_v5_spawn_us(void) {
    extern f32 rand_range_us(f32, f32);
    struct DuckV5Slots *p = duck_v5_slots_us;
    struct DuckV5Slots *end = (struct DuckV5Slots *)((u8 *)p + 0xC00);
    do {
        if (!p->active) {
            p->active = 1;
            p->unk_10 = rand_range_us(-0.65f, 0.65f);
            p->unk_14 = rand_range_us(-0.65f, 0.65f);
            p->unk_18 = rand_range_us(0.3f, 1.0f);
            p->unk_1C = 1.0f;
            p->angle = rand_range_us(DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(550.0f) * NTSC_FRAME_TIME);
            break;
        }
        p++;
    } while ((s32)p < (s32)end);
}
/* localdecomp:end func_L01_003D9AB0 */
