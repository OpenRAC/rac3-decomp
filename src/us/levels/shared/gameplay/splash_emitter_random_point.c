#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"

/*
 * NTSC-U version of `splash_emitter_init`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
extern void splash_emitter_init_us(struct Moby *, SplashEmitterVars *);

/* localdecomp:start func_L02_00351CE0 */
#include "vu0.h"
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 vec_length_us(void *);
extern void moby_set_state(void *, s32, s32);
extern u8 *cuboids_florana_us;
extern f32 D_L02_001DCFC0_00351CE0;
__asm__(".extern D_L02_001DCFC0_00351CE0, 4");

/* Initializes the effect emitter: orients it, caps the splash pool at 32 and empties it,
   optionally snaps it to the ground, takes its position from a cuboid if one is set, sets its
   draw distance and converts the drift speeds to per frame. */
void splash_emitter_init_us(struct Moby *a, SplashEmitterVars *b) {
    struct SplashEmitterRecord2 *o = (struct SplashEmitterRecord2 *)a;
    struct SplashEmitterRecord *s = (struct SplashEmitterRecord *)b;
    vu0_v4 vec;
    f32 x;
    s32 i;
    Cuboid *p;

    mat3_from_euler_vu0_us(&o->unk_C0, &o->unk_F0);
    if (b->cnt20 > 32) {
        b->cnt20 = 32;
    }
    b->unk_2C = 0;
    b->unk_4C = 0;
    b->unk_58 = 0;
    if (s->unk_09) {
        o->ground_z = raycast_down_height_us(&o->pos_x, 0, 0, 0.5f);
    }
    if (s->cuboid_index != -1) {
        p = cuboids_florana_us + (s->cuboid_index << 7);
        o->pos_x = p->position.x;
        o->position_y = p->position.y;
        vec_add_ab(&vec, p, &p->axes[1]);
        x = vec_length_us(&vec) + s->unk_04 + D_L02_001DCFC0_00351CE0;
    } else {
        x = s->unk_04 + s->unk_14 + D_L02_001DCFC0_00351CE0;
    }
    o->draw_dist_32 = (s32)x;
    if (x > 255.0f) {
        x = 255.0f;
    }
    o->draw_dist_30 = (s32)x;
    for (i = 0; i < b->cnt20; i++) {
        *(s32 *)((u8 *)s + 0x74 + i * 0x20) = -1;
    }
    s->unk_30 *= 0.0166666675f;
    s->unk_34 *= 0.0166666675f;
    moby_set_state(a, 1, -1);
}
/* localdecomp:end func_L02_00351CE0 */
