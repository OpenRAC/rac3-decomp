#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "vu0.h"
extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);

/* localdecomp:start func_L16_003E1040 */
extern u8 D_L16_002206D8_003E1040[];
extern s32 D_001DF400_sda_003E1040;
__asm__(".extern D_001DF400_sda_003E1040, 4");
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} KerwanBreakableSparksDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} KerwanBreakableSparksData;

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} DataView2View2View;


/* Spawns one large spinning sprite and twenty small ones with random upward velocities at the
   point, 1.179 above the object's height. */
void kerwan_breakable_sparks_us(KerwanBreakableSparksData *a0, vu0_q *a1) {
    f32 v[4];
    vu0_v4 pos;
    struct Particle *r;
    s32 i;

    *(vu0_q *)&pos = *a1;
    pos.z = a0->unk_18 + 1.179f;
    vec_random_direction_length(v, 0.02500000223517418f, 0.0416666679084301f);
    v[2] = fabs_asm(v[2]) + rand_range_us(0.7f, 1.5f) * 0.01666666753590107f;
    r = particle_spawn_spinning_sprite(&pos, v, rand_int_us(0x5A, 0x96), -1, D_001DF400_sda_003E1040,
                          D_001DF400_sda_003E1040 & 0xFFFFFF, 16800.0f, 16800.0f, 5.6f, 0);
    if (r != 0) {
        r->texture = (((DataView2View2View *)D_L16_002206D8_003E1040)->unk_184)[rand_below_us(3) + 0xA];
        r->blend = 0x44;
    }
    for (i = 0; i < 20; i++) {
        struct Particle *e;

        vec_random_direction_length(v, 0.0033333336468786f, 0.005833333358168602f);
        v[2] = fabs_asm(v[2]) + rand_range_us(0.3f, 1.1f) * 0.01666666753590107f;
        e = particle_spawn_spinning_sprite(&pos, v, 0x3C, -1, D_001DF400_sda_003E1040, D_001DF400_sda_003E1040 & 0xFFFFFF, 25200.0f, 48300.0f,
                              0.0f, 0);
        if (e != 0) {
            KerwanBreakableSparksDataView *g = D_L16_002206D8_003E1040;

            e->texture = *g->unk_10;
            e->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L16_003E1040 */
