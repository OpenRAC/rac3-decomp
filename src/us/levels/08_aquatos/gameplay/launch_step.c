#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "structs/aquatos_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `launch_step` in src/levels/08_aquatos/gameplay/launch_start.c. Constants
 * changed from PAL to NTSC-U: 0.12 -> 0.1.
 */
#include "vu0.h"

/* localdecomp:start func_L08_00429728 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 hit;
    /* 0x40 */ vu0_v4 unk_40;
} CollResultAquatos;
extern CollResultAquatos D_L08_001E8A80_00429728;
extern u8 *D_L08_001ECB00_00429728[];
extern void moby_volume_flames_us(void *, void *, s32);
extern void moby_volume_spray_textured_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void moby_volume_spray_us(void *, void *, s32, s32, s32, s32);
extern void moby_burn_particles_tinted_us(void *, void *, s32);
extern f32 vec_length_xy_us(void *);
extern f32 vec_length_us(void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 collision_hit_material_us(void);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern f32 ground_height_under(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern void moby_yaw_turn_towards(void *, void *, f32, f32, f32, f32);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern s32 moby_is_class_500_to_540_us(void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);

/* Steps a launched moby by one frame: gravity, drag, water splash, animation timing, turning,
   damage to what it hits and bouncing off the world. Returns flags: 1 landed, 2 touched the
   world, 0x40 animation flag set, 0x100 out of bounds. */
s32 launch_step_us(struct Moby *self, struct LaunchStepRecord *st) {
    s32 flags = 0;
    vu0_v4 t10, v20, v30, v40, v50, v60;
    f32 d, d2, t74, t78;
    f32 f21;
    f32 r;
    f32 f20, fk;
    f32 bounce;
    f32 tmp;
    f32 sub;
    s32 n;
    vu0_v4 *src, *hit;

    st->drift.z -= st->max_step;
    if (st->unk_2E == 1 && st->mask != 0) moby_volume_flames_us(self, st, st->mask);
    if (st->unk_2E == 2 && st->mask != 0) moby_volume_spray_textured_us(self, st, st->mask, 0x4F804020, 10, 16, 94, 0, 0, 1.2f);
    if (st->unk_2E == 3 && st->mask != 0) moby_volume_spray_us(self, st, st->mask, 0x4F804020, 2, 3);
    if (st->unk_2E == 4 && st->mask != 0) moby_burn_particles_tinted_us(self, st, st->mask);
    d = vec_length_xy_us(st);
    {
        f32 ka = st->state == 2 ? 0.0f : st->unk_4C;
        f32 kb = st->unk_14;
        approach_float_us(&d, ka, kb);
    }
    set_vector_length_xy_us(st, st, d);
    if (st->drift_z < st->drift.z) st->drift.z = st->drift_z;
    v20 = self->position;
    v20.z += st->unk_28;
    f21 = raycast_down_height_us(&v20, 0, 0, 0.5f);
    if (collision_hit_material_us() == 0) {
        if (st->unk_5C == 0.0f && f21 <= v20.z && v20.z + st->drift.z < f21) {
            st->unk_5C = 1.0f;
            v20.z = f21;
            fx_ring_spawn_level(&v20, 3, 3.0f, 1.025f);
        }
        f21 = ground_height_under(&self->position);
    } else {
        if (!(st->unk_24 & 0x10) && st->state != 2) goto after;
        vec_add_ab(&v30, &self->position, st);
        r = ground_height_under(&v30);
        if (r < f21 - 0.25f) set_vector_length_xy_us(st, st, 0.0f);
    }
after:
    if (st->unk_5C != 0.0f) {
        if (st->unk_5C < 4.0f) vec_scale_us(st, st, 0.7f);
        if (st->unk_5C < 7.0f) {
            st->unk_5C += 1.0f;
            st->max_step *= 0.75f;
        }
    }
    if (self->position.x < 2.0f || 1021.0f < self->position.x || self->position.y < 2.0f ||
        1021.0f < self->position.y || self->position.z < 2.0f || 1021.0f < self->position.z) {
        flags = 0x100;
    }
    if (st->unk_54 != -1.0f && st->unk_50 != -1.0f) {
        switch (st->state) {
        case 0:
            f20 = fabs_asm(st->drift.z / st->max_step);
            if (2.0f < f20) {
                f32 q = (st->unk_50 - moby_anim_frame_number(self)) / f20;
                if (0.0f < q) approach_float_us(&self->anim_speed, q, 0.100000001f);
            }
            break;
        case 1:
            if (st->unk_54 <= moby_anim_frame_number(self)) {
                *(s32 *)&self->anim_speed = 0;
            } else {
                f32 a = st->max_step * -0.5f;
                f32 q;
                f20 = 60.0f;
                if (quadratic_solve(&t74, &t78, a, st->drift.z - a, self->position.z - f21) > 0) {
                    if (0.0f < t74 && t74 < f20) f20 = t74;
                }
                if (f20 < 0.0001f) f20 = 0.0001f;
                q = (st->unk_54 - moby_anim_frame_number(self)) / f20;
                if (q > 2.0f) q = 2.0f;
                else if (q < 0.0f) q = 0.0f;
                approach_float_us(&self->anim_speed, q, 0.100000001f);
            }
            break;
        case 2:
            self->anim_speed = 1.0f;
            break;
        }
    }
    if (self->anim_flags & 2) flags |= 0x40;
    if (!(st->unk_24 & 4)) {
        moby_yaw_turn_towards(self, st->rate, st->target, 0.02f, 0.3f, st->limit);
    }
    t10 = self->position;
    t10.z += st->unk_28;
    vec_add_ab(&self->position, &self->position, st);
    v30 = self->position;
    v30.z += st->unk_28;
    vec_add_ab(&v40, &v30, st);
    n = ball_damage_us(&v40, 0x10, self, 0, (f32)st->unk_20 * 0.0010742188f);
    if (n > 0) {
        u8 **pp = D_L08_001ECB00_00429728;
        s32 i = n;
        do {
            if (moby_is_class_500_to_540_us(*pp) != 0) damage_queue_add(*pp, self, 0x10000, &self->position, st, 1.0f);
            i--;
            pp++;
        } while (i != 0);
    }
    fk = 0.0009765625f;
    if (vec_length_us(st) > (f32)st->unk_20 * fk) {
        coll_line_us(&t10, &v30, 0x24, self, 0);
        src = &D_L08_001E8A80_00429728.unk_20;
        v30 = *src;
    }
    if (coll_sphere_push(&v30, 0x24, self, (f32)st->unk_20 * fk) != 0) {
        hit = &D_L08_001E8A80_00429728.hit;
        self->position = *hit;
        flags |= 2;
        sub = st->unk_28;
        tmp = self->position.z - sub;
        self->position.z = tmp;
        vec_set_length_us(&v50, hit + 1, 1.0f);
        if (0.707f <= v50.z) {
            bounce = vec3_dot_us(st, &v50);
            if (bounce < 0.0f) {
                if (D_L08_001E8A80_00429728.unk_18 == 0 || D_L08_001E8A80_00429728.unk_1C > 0) {
                    flags |= 1;
                    st->state = 2;
                }
                vec_set_length_us(&v60, &v50, bounce);
                vec_sub_ab(st, st, &v60);
                if (st->state == 2) {
                    d2 = vec_length_us(st);
                    approach_float_us(&d2, 0.0f, st->max_step);
                    vec_set_length_us(st, st, d2);
                }
            }
        } else {
            tmp = vec3_dot_us(st, &v50);
            if (tmp < 0.0f) {
                vec_set_length_us(&v60, &v50, tmp * -(st->unk_30 + 1.0f));
                vec_add_ab(st, st, &v60);
            }
        }
    }
    if (st->state == 0 && st->drift.z < 0.0f) st->state = 1;
    return flags;
}
/* localdecomp:end func_L08_00429728 */
