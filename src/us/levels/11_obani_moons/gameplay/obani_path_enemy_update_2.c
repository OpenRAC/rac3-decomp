#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/obani_moons_records.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(struct ObaniPathEnemyRecord2 *, s32, s32, s32);
extern s32 obani_path_enemy_init_us(struct ObaniPathEnemyRecord2 *);

/* localdecomp:start func_L11_003A7E98 */
extern void walker_set_params(void *, f32, f32, f32, f32);

/* Sets up the path enemy's pvars (walker limits, 100 health) and starts it in state 1. Always
   returns 0. */
s32 obani_path_enemy_init_us(struct ObaniPathEnemyRecord2 *a0)
{
    struct ObaniPathEnemyRecord *v = a0->unk_68;

    a0->unk_7C = 0xFF;
    v->unk_190 = 0.5f;
    v->unk_194 = 0.5f;
    v->unk_1D7 = 1;
    v->unk_1D8 = 0;
    v->unk_1D9 = 0;
    v->unk_1DA = 0;
    v->unk_170 = 6;
    v->unk_1A8 = 3;
    v->unk_19C = 0.150000006f;
    v->unk_1DB = 0xFF;
    v->unk_70 = 0.699999988f;
    v->unk_74 = 0.5f;
    v->unk_78 = 0.5f;
    v->unk_7C = 1.0f;
    v->unk_80 = 0.785398185f;
    v->unk_A0 = 0.34906584f;
    v->unk_9C = 0.0027222223579883575f;
    walker_set_params(a0, 0.013888888992369175f, 0.3333333432674408f, 0.0069813174195587635f, 0.20943953096866608f);
    v->unk_58 = 0x14;
    v->unk_5A = 0xE;
    if (v->unk_34 == 0) {
        v->unk_34 = 100;
        v->unk_30 = 100.0f;
    }
    v->unk_39 = 1;
    v->unk_3E = 1;
    v->unk_40 = 2.0f;
    moby_set_state(a0, 1, 0);
    if (a0->unk_43 != 2) {
        moby_anim_blend_us(a0, 2, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L11_003A7E98 */
