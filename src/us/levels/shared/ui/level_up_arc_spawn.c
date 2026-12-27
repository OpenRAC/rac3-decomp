#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_signed_us(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void level_up_arc_spawn_us(void *, void *, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L01_00318E00 */
#include "vu0.h"
extern LevelUpArcSpawnView D_L01_00273C00[];
extern vu0_q hero_pickup_point_us;
extern f32 rand_range_us(f32 a, f32 b);
extern f32 rand_range_signed_us(f32 a, f32 b);
/* Takes a free slot of the burst's six arcs for `owner`, running from the hero's center to the
   point bb, lasting c frames, with random wobble angles, rates and sizes. */
void level_up_arc_spawn_us(void *a, void *bb, s32 c) {
    s32 i;
    LevelUpArcSpawnView *tbl = D_L01_00273C00;
    vu0_q *src = &hero_pickup_point_us;
    vu0_q *b = bb;
    for (i = 0; i < 6; i++) {
        LevelUpArcSpawnView *p = &tbl[i];
        if (p->owner == 0) {
            p->owner = (s32)a;
            p->unk_20 = *src;
            p->unk_40 = *b;
            p->unk_50 = rand_range_us(-3.14159274101f, 3.14159274101f);
            p->unk_54 = rand_range_us(-3.14159274101f, 3.14159274101f);
            p->unk_58 = rand_range_us(-3.14159274101f, 3.14159274101f);
            p->unk_74 = rand_range_us(-3.14159274101f, 3.14159274101f);
            p->unk_78 = rand_range_us(-3.14159274101f, 3.14159274101f);
            p->unk_7C = rand_range_us(-3.14159274101f, 3.14159274101f);
            p->unk_5C = rand_range_signed_us(0.001f, 0.005f);
            p->unk_60 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_64 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_80 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_84 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_88 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_68 = rand_range_us(3.25f, 4.75f);
            p->unk_6C = rand_range_us(3.25f, 4.75f);
            p->unk_70 = rand_range_us(3.25f, 4.75f);
            p->unk_8C = rand_range_us(3.25f, 4.75f);
            p->unk_90 = rand_range_us(3.25f, 4.75f);
            p->unk_94 = rand_range_us(3.25f, 4.75f);
            p->duration = c;
            p->unk_98 = 20;
            qzero(&p->unk_00);
            p->duration2 = c;
            qzero(&p->unk_10);
            p->unk_A8 = 0;
            break;
        }
    }
}
/* localdecomp:end func_L01_00318E00 */
