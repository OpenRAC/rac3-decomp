#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L23_003B8BF8 */


/* Translate the point and save a copy of the origin for the subtraction. */
static __inline__ void vec_add_copy_003B8BF8(void *d, void *a, void *b, void *cd, void *cs) {
    vu0_q x, y;
    __asm__("lqc2 %1, %2\n\tlqc2 %0, %3\n\tvadd.xyz %1, %1, %0"
            : "=j"(x), "=j"(y) : "m"(*(vu0_v4 *)a), "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %2, %0\n\tsqc2 %3, %1"
            : "=m"(*(vu0_v4 *)cd), "=m"(*(vu0_v4 *)d) : "j"(x), "j"(y));
}

static __inline__ void vec_sub_bq_003B8BF8(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_q *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}

extern struct Hero hero_us;
extern s32 D_L23_001DECC0_003B8BF8;
__asm__(".extern D_L23_001DECC0_003B8BF8, 4");
extern s32 frame_counter_holostar;
extern s32 prop_hit_sound_ready_frame_holostar_us;
__asm__(".extern D_L23_001DE174, 16");
extern u8 D_L23_001FDABC[];
__asm__(".extern D_L23_001FDABC, 16");
extern struct MobyClass *moby_class_table_holostar_us[];
extern struct CameraTransform camera_transform_holostar_us;
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0094, 16");
extern void falling_prop_b_init(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 sound_start_us(u8 *, s32, s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_attachments_place(void *, void *);
extern f32 rand_range_us(f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 rand_range_signed_us(f32, f32);
extern s32 random_next_us(void);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 rand_below_us(s32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void sound_stop_us(s32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_droplet_holostar_us(void *, void *, s32, u32, f32, f32, s32, f32);

/* Variant of the falling prop update for the class 0x1CCF group: it breaks loose when hit, falls
   with smoke, splashes at the surface height and then hides itself and flags its group members.
   Its particles spread along one axis only. */
void falling_prop_b_update_us(struct Moby *self)
{
    vu0_v4 p0;
    vu0_v4 vel;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 origin;
    vu0_v4 *pp;
    vu0_v4 *pq;
    struct FallingPropBVars *v = self->pvar;
    struct MobyHit *t;
    s32 i2;
    s32 i3;
    f32 r2;
    f32 r3;

    if (v->tie_group < 0) {
        return;
    }
    switch (self->state) {
    case 0:
        falling_prop_b_init(self);
        break;
    case 1:
        t = damage_queue_get(self, -1, 0);
        if (t != 0) {
            if (D_L23_001DECC0_003B8BF8 >= prop_hit_sound_ready_frame_holostar_us && t->damage > 3.0f) {
                sound_start_us((u8 *)moby_class_table_holostar_us[D_L23_001FDABC[0]]->sounds + 0x20,
                              0x10, (s32)self, 0, 0x400);
                {
                    u16 flags = self->mode_flags;
                    prop_hit_sound_ready_frame_holostar_us = frame_counter_holostar + 30;
                    self->mode_flags = flags & ~0x10;
                }
                vec_sub_ba(&v->unk_10, &self->position, &hero_us.pos);
                vec_set_length_us(&v->unk_10, &v->unk_10, 0.10000001f);
                v->unk_10.z = -0.06666667f;
                moby_set_state(self, 2, -1);
            }
            self->hit = 0xFF;
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            v->sound = sound_start_us((u8 *)moby_class_table_holostar_us[D_L23_001FDABC[0]]->sounds,
                                     0x14, (s32)self, 0, 0x400);
            camera_transform_holostar_us.timer_2C = 0;
            camera_transform_holostar_us.shake = 0.1f;
            camera_transform_holostar_us.timer = 300;
        }
        moby_play_sound_us(0, 0, self);
        v->unk_10.z += -0.0027777778f;
        vec_add_ab(&self->position, &self->position, &v->unk_10);
        moby_attachments_place(self, v->links);
        r2 = self->scale * 3.5f / self->pclass->scale;
        for (i2 = 0; i2 < 8; i2++) {
            pp = &p0;
            qzero(&p0);
            p0.y += rand_range_us(-r2, r2);
            vec_rotate_by_matrix_us(pp, pp, self->matrix);
            vec_add_ab(&p0, &p0, &self->position);
            qzero(&vel);
            vel.x = rand_range_signed_us(0.0f, 0.016666668f);
            vel.y = rand_range_signed_us(0.0f, 0.016666668f);
            vel.z = rand_range_us(0.0f, 0.016666668f);
            vel.w = 1.5f;
            qzero(&c);
            c.w = rand_range_us(1.5f, 3.0f);
            particle_spawn_three_phase_us(pp, &vel, &c,
                              colour_lerp_us(0x80202020, 0x80707070,
                                            (f32)(random_next_us() * random_next_us())),
                              0x40606060, 1, rand_below_us(20) + 30, rand_below_us(10) + 30, -1);
        }
        if (self->position.z <= v->height) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            camera_transform_holostar_us.timer = 60;
            camera_transform_holostar_us.shake = 0.5f;
            self->position.z = v->height;
            if (v->sound >= 0) {
                sound_stop_us(v->sound);
                v->sound = -1;
            }
        }
        r3 = self->scale * 3.5f / self->pclass->scale;
        pq = &p0;
        for (i3 = 0; i3 < 8; i3++) {
            qzero(&p0);
            p0.y = rand_range_us(-r3, r3);
            p0.x += rand_range_signed_us(0.0f, 2.0f);
            p0.y += rand_range_signed_us(0.0f, 2.0f);
            vec_rotate_by_matrix_us(&p0, &p0, self->matrix);
            vec_add_copy_003B8BF8(&p0, &p0, &self->position, &origin, &self->position);
            p0.z = v->height;
            vec_sub_bq_003B8BF8(&vel, &p0, &origin);
            vel.x = rand_range_signed_us(0.0f, 10.0f);
            vel.y = rand_range_signed_us(0.0f, 10.0f);
            vel.z = rand_range_us(1.0f, r3 * 4.0f);
            vec_set_length_us(&vel, &vel, rand_range_us(0.016666668f, 0.06666667f) * 2.0f);
            qzero(&c);
            vel.w = 0.5f;
            c.w = rand_range_us(1.5f, 3.0f);
            particle_spawn_three_phase_us(&p0, &vel, &c,
                              colour_lerp_us(0x80202020, 0x80707070,
                                            (f32)(random_next_us() * random_next_us())),
                              0x40606060, 20, rand_below_us(10) + 20, rand_below_us(10) + 30, -1);
            if (self->state_time < 4) {
                f32 z;

                d.x = rand_range_signed_us(0.016666668f, 0.06666667f) * 2.0f;
                d.y = rand_range_signed_us(0.016666668f, 0.06666667f) * 2.0f;
                d.z = rand_range_us(0.016666668f, 0.06666667f) * 2.0f;
                d.w = rand_range_us(1.5f, 3.0f) * 0.125f;
                z = v->height - 1.0f;
                particle_spawn_droplet_holostar_us(pq, &d, 0, 0x80606060, d.w, z,
                                  rand_int_us(1, 2), 0.0027777778f);
            }
        }
        if (self->state_time >= 41) {
            u16 *p;
            u8 *e;
            u16 **list = scenery_groups_holostar;

            self->collision = 0;
            self->mode_flags |= 0x43;
            p = list[v->tie_group];
            while (p != 0 && ((s16)p[-1] >= 0 || p == scenery_groups_holostar[v->tie_group])) {
                e = scenery_instances_holostar + ((*p & 0x7FFF) << 5);
                if (e == 0)
                    break;
                e[0x1E] |= 4;
                p++;
            }
        }
        break;
    }
    (self->state_time)++;
}
/* localdecomp:end func_L23_003B8BF8 */
