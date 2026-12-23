#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L23_003BA670 (src/levels/23_holostar_studios_clank/L23_003B94C8.c). */
/* localdecomp:start func_L23_003B8BF8 */
typedef struct {
    s32 id;
    f32 height;
    s32 sound;
    u8 padC[4];
    vu0_v4 velocity;
    vu0_v4 x20;
} FallingPropBVarsUs;

typedef struct {
    u8 pad0[0x20];
    f32 x20;
    u8 pad24[4];
    s32 x28;
    s32 x2C;
} FallingPropBCameraViewUs;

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
extern FallingPropBCameraViewUs camera_transform_holostar_us;
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0094, 16");
extern void falling_prop_b_init(void *);
extern struct Moby *damage_queue_get(void *, s32, s32);
extern s32 func_0039FBD8(u8 *, s32, s32, s32, s32);
extern void func_00388830(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_attachments_place(void *, void *);
extern f32 func_0037E250(f32, f32);
extern void func_003888C8(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern s32 func_0013D3E0(void);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_0037E1D8(s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_0039FB08(s32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_droplet_holostar_us(void *, void *, s32, u32, f32, f32, s32, f32);

void falling_prop_b_update_us(struct Moby *self)
{
    vu0_v4 p0;
    vu0_v4 vel;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 origin;
    vu0_v4 *pp;
    vu0_v4 *pq;
    FallingPropBVarsUs *v = self->pvar;
    struct Moby *t;
    s32 i2;
    s32 i3;
    f32 r2;
    f32 r3;

    if (v->id < 0) {
        return;
    }
    switch ((u8)self->state) {
    case 0:
        falling_prop_b_init(self);
        break;
    case 1:
        t = damage_queue_get(self, -1, 0);
        if (t != 0) {
            if (D_L23_001DECC0_003B8BF8 >= prop_hit_sound_ready_frame_holostar_us && t->scale > 3.0f) {
                func_0039FBD8((u8 *)moby_class_table_holostar_us[D_L23_001FDABC[0]]->sounds + 0x20,
                              0x10, (s32)self, 0, 0x400);
                {
                    u16 flags = self->mode_flags;
                    prop_hit_sound_ready_frame_holostar_us = frame_counter_holostar + 30;
                    self->mode_flags = flags & ~0x10;
                }
                vec_sub_ba(&v->velocity, &self->position, &hero_us.pos);
                func_00388830(&v->velocity, &v->velocity, 0.10000001f);
                v->velocity.z = -0.06666667f;
                moby_set_state(self, 2, -1);
            }
            self->hit = 0xFF;
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            v->sound = func_0039FBD8((u8 *)moby_class_table_holostar_us[D_L23_001FDABC[0]]->sounds,
                                     0x14, (s32)self, 0, 0x400);
            camera_transform_holostar_us.x2C = 0;
            camera_transform_holostar_us.x20 = 0.1f;
            camera_transform_holostar_us.x28 = 300;
        }
        func_0039FE80(0, 0, self);
        v->velocity.z += -0.0027777778f;
        vec_add_ab(&self->position, &self->position, &v->velocity);
        moby_attachments_place(self, &v->x20);
        r2 = self->scale * 3.5f / self->pclass->scale;
        for (i2 = 0; i2 < 8; i2++) {
            pp = &p0;
            qzero(&p0);
            p0.y += func_0037E250(-r2, r2);
            func_003888C8(pp, pp, self->matrix);
            vec_add_ab(&p0, &p0, &self->position);
            qzero(&vel);
            vel.x = rand_range_signed(0.0f, 0.016666668f);
            vel.y = rand_range_signed(0.0f, 0.016666668f);
            vel.z = func_0037E250(0.0f, 0.016666668f);
            vel.w = 1.5f;
            qzero(&c);
            c.w = func_0037E250(1.5f, 3.0f);
            particle_spawn_three_phase(pp, &vel, &c,
                              func_003894A0(0x80202020, 0x80707070,
                                            (f32)(func_0013D3E0() * func_0013D3E0())),
                              0x40606060, 1, func_0037E1D8(20) + 30, func_0037E1D8(10) + 30, -1);
        }
        if (self->position.z <= v->height) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            camera_transform_holostar_us.x28 = 60;
            camera_transform_holostar_us.x20 = 0.5f;
            self->position.z = v->height;
            if (v->sound >= 0) {
                func_0039FB08(v->sound);
                v->sound = -1;
            }
        }
        r3 = self->scale * 3.5f / self->pclass->scale;
        pq = &p0;
        for (i3 = 0; i3 < 8; i3++) {
            qzero(&p0);
            p0.y = func_0037E250(-r3, r3);
            p0.x += rand_range_signed(0.0f, 2.0f);
            p0.y += rand_range_signed(0.0f, 2.0f);
            func_003888C8(&p0, &p0, self->matrix);
            vec_add_copy_003B8BF8(&p0, &p0, &self->position, &origin, &self->position);
            p0.z = v->height;
            vec_sub_bq_003B8BF8(&vel, &p0, &origin);
            vel.x = rand_range_signed(0.0f, 10.0f);
            vel.y = rand_range_signed(0.0f, 10.0f);
            vel.z = func_0037E250(1.0f, r3 * 4.0f);
            func_00388830(&vel, &vel, func_0037E250(0.016666668f, 0.06666667f) * 2.0f);
            qzero(&c);
            vel.w = 0.5f;
            c.w = func_0037E250(1.5f, 3.0f);
            particle_spawn_three_phase(&p0, &vel, &c,
                              func_003894A0(0x80202020, 0x80707070,
                                            (f32)(func_0013D3E0() * func_0013D3E0())),
                              0x40606060, 20, func_0037E1D8(10) + 20, func_0037E1D8(10) + 30, -1);
            if (*(u16 *)((u8 *)self + 0x96) < 4) {
                f32 z;

                d.x = rand_range_signed(0.016666668f, 0.06666667f) * 2.0f;
                d.y = rand_range_signed(0.016666668f, 0.06666667f) * 2.0f;
                d.z = func_0037E250(0.016666668f, 0.06666667f) * 2.0f;
                d.w = func_0037E250(1.5f, 3.0f) * 0.125f;
                z = v->height - 1.0f;
                particle_spawn_droplet_holostar_us(pq, &d, 0, 0x80606060, d.w, z,
                                  func_0037E208(1, 2), 0.0027777778f);
            }
        }
        if (*(u16 *)((u8 *)self + 0x96) >= 41) {
            u16 *p;
            u8 *e;
            u16 **list = scenery_groups_holostar;

            self->coll_record = 0;
            self->mode_flags |= 0x43;
            p = list[v->id];
            while (p != 0 && ((s16)p[-1] >= 0 || p == scenery_groups_holostar[v->id])) {
                e = scenery_instances_holostar + ((*p & 0x7FFF) << 5);
                if (e == 0)
                    break;
                e[0x1E] |= 4;
                p++;
            }
        }
        break;
    }
    (*(u16 *)((u8 *)self + 0x96))++;
}
/* localdecomp:end func_L23_003B8BF8 */
