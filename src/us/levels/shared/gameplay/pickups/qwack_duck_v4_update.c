#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_0039DB60 */
extern s32 D_L01_001DB02C_0039DB60;
extern struct Hero hero_us;
extern u8 D_L01_001EAA80_0039DB60[];
extern s32 D_L01_001D673C_0039DB60_b;
extern s32 D_L01_001D6740_0039DB60_b;
extern s32 D_L01_001D673C_0039DB60;
extern s32 D_L01_001D6740_0039DB60;
__asm__(".extern D_L01_001D673C_0039DB60, 4");
__asm__(".extern D_L01_001DB02C_0039DB60, 16");
__asm__(".extern D_L01_001D673C_0039DB60_b, 16");
__asm__(".extern D_L01_001D6740_0039DB60_b, 16");
__asm__(".extern D_L01_001D6740_0039DB60, 4");

extern void mat4_from_mat3_us(void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern void moby_carry_pose(struct Moby *, s32, void *, void *, void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern struct MobyHit *damage_queue_get(struct Moby *, s32, s32);
extern s32 timer_tick_us(void *);
extern void qwack_duck_v4_explode_us(struct Moby *);
extern void blob_shadow_add(struct Moby *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void moby_yaw_turn_towards(struct Moby *, f32, f32, void *, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_play_sound_us(s32, s32, struct Moby *);
extern void qwack_duck_v4_egg_lay_us(struct Moby *);
extern s32 coll_sphere_sweep(struct Moby *, void *, void *, f32, f32, f32, f32, s32);
extern u8 *target_search_level(void *, s32, f32, f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void raycast_to_gravity_center_us(void *, void *, f32, s32, s32);
extern s32 collision_hit_material_us(void);
extern void qwack_duck_end_us(struct Moby *);
extern void moby_gravity_up(struct Moby *, void *, s32);
extern s32 coll_line_us(void *, void *, s32, struct Moby *, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);

/* Per-frame update of a Qwack-O-Ray V4 duck: it idles with random calls and animations, wanders,
   searches for an enemy and runs at it laying eggs, and explodes when it is hit or its path is
   blocked. */
void qwack_duck_v4_update_us(struct Moby *self) {
    struct { vu0_v4 a, b, c, d, e, g; } L;
    struct Hero *h;
    struct Moby *t;
    f32 d;
    struct QwackDuckV4Vars *rec = self->pvar;
    f32 ang;
    f32 f;
    s32 r;
    struct MobyHit *p;

    if (self->state != 0 && D_L01_001DB02C_0039DB60 != 0) {
        mat4_from_mat3_us(&L.c, self->matrix);
        matrix_to_angles_us(&L.c, &L.a);
        moby_carry_pose(self, D_L01_001DB02C_0039DB60, &self->position, &L.a, &self->position, &L.b);
        mat3_from_euler_vu0_us(self->matrix, &L.b);
        self->rotation = L.b;
    }
    p = damage_queue_get(self, 0x8010000, 0);
    if ((timer_tick_us(&rec->timer_A8) && D_L01_001D673C_0039DB60) || p != 0) {
        qwack_duck_v4_explode_us(self);
    }
    blob_shadow_add(self, 0.400000006f);
    h = &hero_us;
    rec->counter += 1;
    ang = fast_atan2_us(self->position.x - h->pos.x,
                        self->position.y - h->pos.y);
    switch (self->state) {
    case 1:
        if (self->anim_flags & 2) {
            ang = rand_range_us(0.0f, 100.0f);
            if (0.0f <= ang && ang < 10.0f) moby_anim_blend_us(self, 0, 0, 10);
            if (10.0f <= ang && ang < 20.0f) moby_anim_blend_us(self, 1, 0, 10);
            if (20.0f <= ang && ang < 40.0f) moby_anim_blend_us(self, 2, 0, 10);
            if (40.0f <= ang && ang < 100.0f && D_L01_001D6740_0039DB60 == 0 && D_L01_001D673C_0039DB60_b == 0) {
                L.c = self->position;
                t = target_search_level(&L.c, 0, DEG_TO_RAD(90.0f), 999.0f, -1.0f, -1.0f);
                rec->target = t;
                if (t != 0) {
                    moby_set_state(self, 8, -1);
                    moby_anim_blend_us(self, 4, 0, 1);
                    self->anim_speed = 1.0f;
                }
            }
        }
        if (vec_distance_xy_us(&self->position, &hero_us.pos) < 2.0f && D_L01_001D6740_0039DB60 == 0 && D_L01_001D673C_0039DB60 == 0) {
            moby_set_state(self, 2, -1);
            moby_anim_blend_us(self, 4, 0, 1);
            self->anim_speed = 1.0f;
        }
        if (timer_tick_us(&rec->timer_90)) {
            if (D_L01_001D6740_0039DB60 != 0) return;
            if (D_L01_001D673C_0039DB60_b == 0) {
                if (rand_below_us(2)) {
                    moby_set_state(self, 5, -1);
                    rec->timer_90 = rand_int_us(400, 600);
                    moby_anim_blend_us(self, 3, 0, 10);
                } else {
                    moby_set_state(self, 6, -1);
                    rec->timer_90 = rand_int_us(180, 360);
                    moby_anim_blend_us(self, 4, 0, 10);
                }
            }
        }
        break;
    case 8:
        t = rec->target;
        d = fast_atan2_us(t->position.x - self->position.x, t->position.y - self->position.y);
        moby_yaw_turn_towards(self, d, DEG_TO_RAD(0.75f) * NTSC_FRAME_TIME, rec->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME);
        vec_set_length_us(&L.b, self->matrix, 0.041666668f);
        vec_add_ba(&L.a, &self->position, &L.b);
        if (timer_tick_us(&rec->timer_A0)) {
            moby_play_sound_us(0, 0, self);
            qwack_duck_v4_egg_lay_us(self);
        }
        if (!coll_sphere_sweep(self, &self->position, &L.a, 0.5f, 0.6f, 0.25f, DEG_TO_RAD(30.0f), 0))
            qwack_duck_v4_explode_us(self);
        break;
    case 6:
        if (self->anim_flags & 2) moby_anim_blend_us(self, 4, 0, 10);
        if (timer_tick_us(&rec->timer_90)) {
            moby_set_state(self, 1, -1);
            rec->timer_90 = rand_int_us(120, 600);
            moby_anim_blend_us(self, rand_below_us(2), 0, 10);
        }
        break;
    case 5:
        if (self->anim_flags & 2) moby_anim_blend_us(self, 3, 0, 2);
        if (vec_distance_xy_us(&self->position, &hero_us.pos) < 2.0f) {
            moby_set_state(self, 2, -1);
            moby_anim_blend_us(self, 4, 0, 1);
        }
        if (timer_tick_us(&rec->timer_90)) {
            moby_set_state(self, 1, -1);
            rec->timer_90 = rand_int_us(400, 600);
        }
        f = rand_range_us(-30.0f, 30.0f);
        moby_yaw_turn_towards(self, angle_add_us(self->rotation.z, f * DEG_TO_RAD(1.0f)), DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME, rec->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
        vec_set_length_us(&L.b, self->matrix, 0.004166667f);
        vec_add_ba(&L.a, &self->position, &L.b);
        if (!coll_sphere_sweep(self, &self->position, &L.a, 0.1f, 0.5f, 0.25f, DEG_TO_RAD(30.0f), 0)) {
            f = rand_range_us(20.0f, 135.0f);
            moby_yaw_turn_towards(self, angle_add_us(self->rotation.z, f * DEG_TO_RAD(1.0f)), (DEG_TO_RAD(10.0f) * NTSC_FRAME_TIME_SQUARED), rec->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
        }
        break;
    case 2:
        L.c = self->position;
        t = target_search_level(&L.c, 0, DEG_TO_RAD(90.0f), 999.0f, -1.0f, -1.0f);
        rec->target = t;
        if (t != 0) {
            d = fast_atan2_us(t->position.x - self->position.x, t->position.y - self->position.y);
            moby_yaw_turn_towards(self, d, DEG_TO_RAD(0.75f) * NTSC_FRAME_TIME, rec->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME);
            vec_set_length_us(&L.b, self->matrix, 0.041666668f);
            vec_add_ba(&L.a, &self->position, &L.b);
        }
        if (!coll_sphere_sweep(self, &self->position, &L.a, 0.5f, 0.6f, 0.25f, DEG_TO_RAD(30.0f), 0)) {
            qwack_duck_v4_explode_us(self);
        } else if (angle_between_us(ang, self->rotation.z) > DEG_TO_RAD(30.0f)) {
            moby_yaw_turn_towards(self, ang, (DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME_SQUARED), rec->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
        }
        break;
    case 10:
        raycast_to_gravity_center_us(&self->position, &self->position, 0.5f, 0, 0);
        r = collision_hit_material_us();
        if (r > 0 && r != 10 && r != 7 && D_L01_001D6740_0039DB60 == 0) {
            qwack_duck_end_us(self);
            return;
        }
    case 0:
        moby_set_state(self, 1, -1);
        break;
    case 4:
        moby_gravity_up(self, &L.c, 0);
        vec_set_length_us(&L.c, &L.c, 4.0f);
        vec_add_ba(&L.d, &self->position, &L.c);
        vec_set_length_us(&L.c, &L.c, -1.0f);
        vec_add_ba(&L.e, &self->position, &L.c);
        if (coll_line_us(&L.e, &L.d, 0, self, 0)) {
            struct Hero *h2 = &hero_us;
            struct QwackDuckV4Record *q = D_L01_001EAA80_0039DB60;
            if (q->unk_18 != (s32)h2->body_moby) {
                self->position = q->position;
            }
        }
        r = collision_hit_material_us();
        if (r > 0 && r != 10 && r != 7 && D_L01_001D6740_0039DB60 == 0) {
            qwack_duck_v4_explode_us(self);
            return;
        }
        moby_set_state(self, 1, -1);
        break;
    }
    if (D_L01_001D6740_0039DB60_b == 0 && D_L01_001D673C_0039DB60_b == 0) {
        L.c = self->position;
        (&L.c)->z += 0.5f;
        self->position.z = raycast_down_height_us(&L.c, 0, 0, 0.5f);
        r = collision_hit_material_us();
        if (r > 0 && r != 10 && r != 7 && D_L01_001D6740_0039DB60 == 0) qwack_duck_v4_explode_us(self);
    }
}
/* localdecomp:end func_L01_0039DB60 */
