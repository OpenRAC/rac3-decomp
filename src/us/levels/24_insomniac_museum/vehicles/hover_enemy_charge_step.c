#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L24_00359490 */
#include "vu0.h"


extern void hover_enemy_shift_height(void *, f32);
extern s32 mover_step(void *, void *, void *, f32);
extern void mover_stop_and_fall(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 ball_damage_pushed(void *, void *, s32, s32, f32, f32, f32, s32, s32);
extern s32 moby_damageable(void *);
extern f32 D_L24_001DD600_00359490, D_L24_001DD604_00359490, hover_enemy_charge_hit_height_us, hover_enemy_charge_hit_radius_us, D_L24_001DD610_00359490;
__asm__(".extern D_L24_001DD600_00359490, 4");
__asm__(".extern D_L24_001DD604_00359490, 4");
__asm__(".extern D_L24_001DD608, 4");
__asm__(".extern D_L24_001DD60C, 4");
__asm__(".extern D_L24_001DD610_00359490, 4");
extern s32 hover_enemy_charge_time_us;
__asm__(".extern D_L24_001DD68C, 4");
extern u8 *D_L24_0021F034_00359490[];
extern void *D_L24_001ECFC0_00359490[];

/* Moves the hovering enemy for one frame of its charge: turns its orientation, flies it forward,
   leaves exhaust flames and damages what it touches. Returns 0 when it has run into something and
   the charge should end. */
s32 hover_enemy_charge_step_us(struct Moby *self) {
    HoverEnemyChargePvars *s;
    vu0_v4 q;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    s32 ret;
    f32 ang;
    f32 f;
    s32 cnt;
    s32 i;
    struct Particle *rr;

    s = *(HoverEnemyChargePvars **)&self->pvar;
    ret = 1;
    hover_enemy_shift_height(self, -s->unk_170.z);
    vec_sub_ab(&self->position, &self->position, &s->unk_170);
    if ((u32)(self->state - 9) < 2) {
        q = self->position;
        if (mover_step(s->mover, self, &s->target, -1e13f) & 0xA) {
            ret = 0;
        }
        ang = vec_distance_xy_us(&q, &self->position) * D_L24_001DD610_00359490;
        if (s->unk_196 >= 11) {
            v = self->position;
            vec_jitter_us(&v, 0.2f);
            *(vu0_q *)&t = 0;
            t.z = rand_range_us(0.25f, 1.0f) * 0.0166666675f;
            w = t;
            f = rand_range_us(0.3f, 1.0f) * 210000.0f;
            rr = particle_spawn_flame(&v, &w, rand_int_us(0x23, 0x3C), 0x128090A0, rand_below_us(2) == 0 ? -1 : 1, 8, 0, f, f, 0, 0.0f);
            if (rr != 0) {
                rr->texture = D_L24_0021F034_00359490[0][0];
                rr->blend = 0x44;
            }
        }
    } else {
        mover_stop_and_fall(s->mover, self);
        ang = s->turn_angle;
    }
    self->mode_flags |= 0x100;
    quaternion_from_axis_angle_us(&q, &self->matrix[1], ang);
    quat_rotate_vec_us(&self->matrix[0], &self->matrix[0], &q);
    quat_rotate_vec_us(&self->matrix[2], &self->matrix[2], &q);
    *(vu0_q *)&w = 0;
    w.x = D_L24_001DD600_00359490;
    w.z = D_L24_001DD604_00359490;
    w.w = 1.0f;
    v = w;
    vec_rotate_by_matrix_us(&s->unk_170, &v, &self->matrix[0]);
    s->unk_170.z += hover_enemy_charge_hit_height_us;
    hover_enemy_shift_height(self, s->unk_170.z);
    w = self->position;
    vec_add_ab(&self->position, &self->position, &s->unk_170);
    if (self->state != 9) {
        return ret;
    }
    w.z += hover_enemy_charge_hit_height_us;
    cnt = ball_damage_pushed(self, &w, 0x8010001, 0, hover_enemy_charge_hit_radius_us, (f32)s->push_strength, 1.0f, 1, 0);
    if (s->unk_196 < hover_enemy_charge_time_us - (hover_enemy_charge_time_us >> 2)) {
        for (i = 0; i < cnt; i++) {
            if (moby_damageable(D_L24_001ECFC0_00359490[i]) == 0) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
/* localdecomp:end func_L24_00359490 */
