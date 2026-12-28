#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L20_003EC788 */
/* from rac2-decomp's func_0032C700 */
#include "vu0.h"
extern s32 current_view_index_us;
extern struct CameraTransform D_L20_001E2E80_003EC788[];
extern u8 *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void gravity_direction_us(void *, void *, s32);
extern void vec3_cross_us(void *, void *, void *);
extern void moby_carry_delta(u8 *, s32, u8 *, void *);
extern s32 sphere_in_view(void *, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_asin_us(f32);
extern void boss_explosion_burst_us(u8 *, void *, void *, f32);

/* Spawns the boss explosion (class 0x1D46) at `pos` with its particle counts, size, damage and
   colors, shakes the camera if asked and near, and sets off the first burst. Returns the moby, or
   0 if none was free. */
void *boss_explosion_spawn_us(vu0_q *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36)
{
    vu0_v4 delta;
    vu0_v4 axis;
    vu0_v4 zero;
    vu0_v4 sphere;
    vu0_v4 diff;
    struct Moby *self = (struct Moby *)moby_spawn_us(0x1D46, 0x80);
    ExplosionPvars *v;
    f32 a;

    if (self != 0) {
        self->update_dist = 0xFF;
        self->state = 0;
        self->draw_dist = 0xFF;
        v = self->pvar;
        *(vu0_q *)&self->position = *pos;
        self->position.w = 1.0f;
        vec_sub_ba(&delta, &*(vu0_v4 *)&D_L20_001E2E80_003EC788[current_view_index_us].pos, &self->position);
        vec_set_length_us(&delta, &delta, 1.0f);
        gravity_direction_us(&self->position, &axis, 1);
        self->matrix[0] = delta;
        vec3_cross_us(&self->matrix[1], &self->matrix[0], &axis);
        vec_set_length_us(&self->matrix[1], &self->matrix[1], 1.0f);
        vec3_cross_us(&self->matrix[2], &self->matrix[1], &self->matrix[0]);
        self->matrix[0].w = self->matrix[1].w = self->matrix[2].w = 0.0f;
        v->unk_20 = w20;
        v->unk_24 = w24;
        v->unk_28 = w28;
        v->smoke_count = w2C;
        v->glare_count = h32;
        v->dome = h1C;
        v->scale = scale;
        v->debris_count = h30;
        v->unk_12 = v->unk_10 = 60;
        v->unk_00 = scale * 2.0f;
        v->unk_04 = scale * 4.0f;
        v->unk_38 = owner;
        v->flame_color = 0xDF;
        v->flame_color2 = 0;
        v->unk_4C = 0;
        v->unk_50 = 0xDF;
        v->unk_1A = h1A;
        v->unk_1E = h1E;
        v->unk_18 = h18;
        v->ground_burst = h16;
        v->spark_ring = h3C;
        v->unk_54 = 0xDF;
        v->unk_48 = 0xFF;
        v->unk_3E = 8;
        v->smoke_color = w58;
        v->dome_color = w5C;
        v->burst_color = w60;
        v->damage = f6C;
        v->damage_radius = f68;
        v->damage_flags = w64;
        v->burst_variant = h36;
        qzero(&zero);
        if (owner != 0) {
            moby_carry_delta((u8 *)self, owner, (u8 *)&self->position, &zero);
        }
        sphere = self->position;
        sphere.w = scale * 3.0f;
        if (sphere_in_view(&sphere, 0, 128.0f) == 1) {
            v->unk_14 = 10;
            v->unk_08 = 0.1f;
            if (notify != 0 && vec_distance_squared(pos, &D_L20_001E2E80_003EC788[current_view_index_us]) < 2304.0f) {
                D_L20_001E2E80_003EC788[0].timer = 0x28;
                D_L20_001E2E80_003EC788[0].shake = 0.075f;
                D_L20_001E2E80_003EC788[0].timer_2C = 0;
            }
            if (v->unk_18 != 0) {
                vec_sub_ab(&diff, &self->position, &*(vu0_v4 *)&D_L20_001E2E80_003EC788[current_view_index_us].pos);
                vec_set_length_us(&diff, &diff, 1.0f);
                a = 1.5707964f - fast_asin_us(vec3_dot_us(&diff, &*(vu0_v4 *)&D_L20_001E2E80_003EC788[current_view_index_us].vector));
                v->unk_18 = 0;
                if (a < DEG_TO_RAD(26.0f)) {
                    v->unk_18 = 1;
                }
            }
        } else {
            v->unk_14 = 0;
            v->unk_18 = 0;
        }
        boss_explosion_burst_us((u8 *)self, &axis, &zero, last);
    }
    return self;
}
/* localdecomp:end func_L20_003EC788 */
