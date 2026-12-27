#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern f32 rand_angle_us(void);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 florana_flyer_init_us(void *);
extern s32 level_current_us;

/* localdecomp:start func_L02_003A2DA8 */
extern s32 D_L02_001D67B0_003A2DA8;
__asm__(".extern D_L02_001D67B0_003A2DA8, 4");
extern s32 D_001D545C_003A2DA8;
__asm__(".extern D_001D545C_003A2DA8, 16");
extern f32 raycast_down_height_us(void *, s32, f32, void *);
extern f32 rand_range_signed_us(f32, f32);

/* Sets up the flying enemy's pvars on its first frame: home position, hover height, walker
   speeds, size (four times the class scale) and first state. Returns 1 when the enemy should be
   removed instead (level 2, with +0x2C4 below 1). */
s32 florana_flyer_init_us(void *arg) {
    struct Moby *obj = arg;
    FlyingEnemyInitVars *v = obj->pvar;
    vu0_v4 *pos = &obj->position;

    v->home = obj->position;
    D_L02_001D67B0_003A2DA8 = 0;
    v->angle = rand_angle_us();
    obj->position.z = raycast_down_height_us(pos, 0, 0.5f, 0) + 0.5f;
    if (obj->position.z < 2.0f) {
        obj->position.z = v->home.z;
    }
    if (v->unk_2C4 < 1.0f && level_current_us == 2) {
        return 1;
    }
    v->unk_310 = rand_range_signed_us(15.0f, 35.0f) * 0.017453292f;
    v->unk_170 = 6;
    v->unk_176 = 0;
    v->unk_1D6 = 1;
    v->unk_184 = 0.0069444445f;
    v->unk_190 = 0.5f;
    v->unk_1A8 = 3;
    v->unk_1D3 = 15;
    v->unk_1D2 = 6;
    v->unk_17C = 0.25f;
    v->unk_180 = 0.016666668f;
    v->unk_188 = 0.0069444445f;
    v->unk_18C = 0.00027777778f;
    v->unk_194 = 0.5f;
    v->unk_19C = 0.15f;
    v->unk_1D7 = 1;
    v->unk_1DB = 255;
    v->unk_1D8 = 0;
    v->unk_1D9 = 0;
    v->unk_1DA = 0;
    if (v->home.z > 310.0f) {
        if (D_001D545C_003A2DA8 == 2) {
            v->unk_1A0 = 310.0f;
        }
    } else {
        if (D_001D545C_003A2DA8 == 2) {
            v->unk_1A0 = 25.0f;
        }
    }
    if (D_001D545C_003A2DA8 == 5) {
        v->unk_1A0 = obj->position.z - 25.0f;
    }
    obj->scale = ((FlyingEnemyScaleClass *)obj->pclass)->scale * 4.0f;
    v->unk_7C = 1.0f;
    v->unk_A8 |= 4;
    v->unk_70 = 0.45f;
    v->unk_74 = 0.05f;
    v->unk_78 = 0.5f;
    v->unk_80 = 0.7853982f;
    v->unk_A0 = 0.34906584f;
    v->unk_9C = 0.0027222224f;
    walker_set_params(obj, 0.0044444446f, 0.10000001f, 0.0069813174f, 0.20943953f);
    v->unk_58 = 20;
    v->unk_5A = 14;
    if (v->unk_34 == 0) {
        v->unk_30 = 1.0f;
        v->unk_34 = 1;
    }
    v->unk_39 = 1;
    v->unk_3E = 1;
    v->unk_40 = 0.3f;
    moby_set_state(obj, 1, 0);
    if (obj->cur_seq != 1) {
        moby_anim_blend_us(obj, 1, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L02_003A2DA8 */
