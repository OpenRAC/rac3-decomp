#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"

/* localdecomp:start func_L11_0034E148 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad24[4];
    /* 0x28 */ s32 timer;
    /* 0x2C */ s32 unk_2C;
} BlastCameraShakeView;
extern vu0_v4 D_L11_001E1700_0034E148;
extern BlastCameraShakeView D_L11_001E1780_0034E148;
extern struct Moby *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void gravity_direction_us(void *, void *, s32);
extern void vec3_cross_us(void *, void *, void *);
extern s32 sphere_frustum_classify_us(void *, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_asin_us(f32);
extern void blast_effect_burst_us(struct Moby *, void *);

/* Spawns a blast effect moby (class 0x11E5) at pos, oriented towards the camera, and emits its
   first burst of particles. The counts set how many of each particle kind are spawned and size
   scales them. Returns the moby, or 0 if none could be spawned. */
struct Moby *blast_effect_spawn_us(vu0_v4 *pos, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 size, s32 a8, s32 a9, s32 a10)
{
    vu0_v4 d;
    vu0_v4 m[1];
    vu0_v4 p;
    vu0_v4 e;
    struct Moby *mb;
    f32 zf;
    struct BlastEffectVars *v;
    BlastCameraShakeView *pl;

    mb = moby_spawn_us(0x11E5, 0x80);
    if (mb != 0) {
        mb->update_dist = 0xFF;
        mb->draw_dist = 0xFF;
        mb->state = 0;
        pl = &D_L11_001E1780_0034E148;
        mb->position = *pos;
        v = mb->pvar;
        mb->position.w = 1.0f;
        vec_sub_ba(&d, pl, &mb->position);
        vec_set_length_us(&d, &d, 1.0f);
        gravity_direction_us(&mb->position, m, 1);
        mb->matrix[0] = d;
        vec3_cross_us(&mb->matrix[1], mb->matrix, m);
        vec_set_length_us(&mb->matrix[1], &mb->matrix[1], 1.0f);
        vec3_cross_us(&mb->matrix[2], &mb->matrix[1], mb->matrix);
        zf = 0.0f;
        mb->matrix[2].w = zf;
        mb->matrix[1].w = zf;
        mb->matrix[0].w = zf;
        v->sprite_pair_count = a2;
        v->fast_sprite_count = a3;
        v->slow_sprite_count = a4;
        v->smoke_count = a5;
        v->glare_count = a6;
        v->draw_dome = a8;
        v->unk_00 = 0x3C;
        v->unk_02 = 0x3C;
        v->unk_08 = size + size;
        v->unk_0C = size * 4.0f;
        v->unk_1C = a9;
        v->unk_18 = a7;
        v->color = a10;
        v->size = size;
        p = mb->position;
        p.w = size * 3.0f;
        if (sphere_frustum_classify_us(&p, 128.0f) == 1) {
            v->unk_04 = 10;
            v->unk_10 = 0.1f;
            if (a1 != 0 && vec_distance_us(pos, &D_L11_001E1700_0034E148) < 48.0f) {
                pl->timer = 0x28;
                pl->unk_20 = 0.075f;
                pl->unk_2C = 0;
            }
            if (v->unk_18 != 0) {
                vec_sub_ab(&e, &mb->position, &D_L11_001E1700_0034E148);
                vec_set_length_us(&e, &e, 1.0f);
                if (1.5707964f - fast_asin_us(vec3_dot_us(&e, (u8 *)&D_L11_001E1700_0034E148 + 0x20)) < DEG_TO_RAD(26.0f)) {
                    v->unk_18 = 1;
                } else {
                    v->unk_18 = 0;
                }
            }
        } else {
            v->unk_04 = 0;
            v->unk_18 = 0;
        }
        blast_effect_burst_us(mb, m);
    }
    return mb;
}
/* localdecomp:end func_L11_0034E148 */
