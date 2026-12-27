#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/shared_hero_records.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `nanotech_pickup_update`: the four timers are used as they are and the frame
 * counts are 60 Hz ones (600, 0x28 and 5, 360, 0x14); PAL scales the timers with (n * 5 + 2) / 6
 * and has 500, 0x21 and 4, 300, 0x11. The strand's two points are copied through three-float
 * pointers and the timer range is passed straight to the call.
 */
/* localdecomp:start func_L01_0039CC78 */
extern f32 D_L01_001DE168_0039CC78;
extern f32 D_L01_001DE1B0_0039CC78;
extern f32 D_L01_001DE164_0039CC78;
extern f32 nanotech_pickup_bob_speed_us;
extern f32 D_L01_001DE1A8_0039CC78;
extern f32 D_L01_001DE1A4_0039CC78;
extern f32 nanotech_pickup_glow_size_us;
extern f32 nanotech_pickup_orb_size_us;
extern s32 D_L01_001DE1AC_0039CC78;
extern s32 nanotech_pickup_collect_frames_us;
extern s32 nanotech_pickup_hold_frames_us;
extern s32 nanotech_pickup_flight_frames_min_us;
extern s32 D_L01_001DE19C_0039CC78;
extern s32 D_L01_001DE154_0039CC78;
extern s32 D_L01_001DE150_0039CC78;
extern u8 nanotech_pickup_orb_spin_us;
extern f32 D_L01_001DE1B8_0039CC78[2];
extern f32 nanotech_pickup_health_total_us;
extern struct Moby *nanotech_pickup_leader_us;
extern s32 D_L01_001DB02C_0039CC78;
extern s32 D_L01_001DFBC0_0039CC78;
__asm__(".extern D_L01_001DE168_0039CC78, 4");
__asm__(".extern D_L01_001DE1B0_0039CC78, 4");
__asm__(".extern D_L01_001DE164_0039CC78, 4");
__asm__(".extern D_L01_001DE160, 4");
__asm__(".extern D_L01_001DE1A8_0039CC78, 4");
__asm__(".extern D_L01_001DE1A4_0039CC78, 4");
__asm__(".extern D_L01_001DE148, 4");
__asm__(".extern D_L01_001DE14C, 4");
__asm__(".extern D_L01_001DE1AC_0039CC78, 4");
__asm__(".extern D_L01_001DE190, 4");
__asm__(".extern D_L01_001DE194, 4");
__asm__(".extern D_L01_001DE198, 4");
__asm__(".extern D_L01_001DE19C_0039CC78, 4");
__asm__(".extern D_L01_001DE154_0039CC78, 4");
__asm__(".extern D_L01_001DE150_0039CC78, 4");
__asm__(".extern D_L01_001DE144, 1");
__asm__(".extern D_L01_001DE1B8_0039CC78, 8");
__asm__(".extern D_L01_001E2160, 16");
__asm__(".extern D_L01_001DB02C_0039CC78, 16");
__asm__(".extern D_L01_001DFBC0_0039CC78, 16");
__asm__(".extern D_001D5469, 16");


extern struct Hero hero_us;
extern u8 hero_gravity_down_us[];
extern u8 mirror_mode_enabled_us[8];
extern u8 player_bolts_us[];
extern u8 D_L01_001E2AC0_0039CC78[];
/* the strand basis, declared as small data like `glow_update`'s D_L40_00249650 (address rebuilt per copy) */
extern vu0_v4 D_L01_001E2100_0039CC78[6] __attribute__((section(".sdata")));

/* Update of a nanotech health pickup, probably the orbs from a health crate: animates its
   particle strands, and once the source moby is gone and the hero can use them, flies them to the
   hero and adds health as each arrives. The strand count is in the pvars, and one pickup at a
   time (`nanotech_pickup_leader`) tracks how many are in flight. */
void nanotech_pickup_update_us(struct Moby *self) {
    extern void vec_set_length_us(void *, void *, f32);
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern f32 rand_range_us(f32, f32);
    extern s32 fe_func_00382468(s32);
    extern s32 fe_func_00382498(s32, s32);
    extern f32 rand_range_signed_us(f32, f32);
    extern void fe_func_00382760(void *, f32, f32, f32);
    extern void offset_down_gravity_us(void *, void *, void *, f32);
    extern s32 crate_is_deactivated(void *);
    extern void nanotech_orbs_fall_us(struct Moby *);
    extern f32 fast_sin_us(f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 vec_distance_us(void *, void *);
    extern f32 vec_distance_xy_us(void *, void *);
    extern s32 nanotech_orbs_hero_in_sight(struct Moby *);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern void fe_func_0038CE90(void *, void *, void *);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern s32 sphere_frustum_classify_us(void *, f32);
    extern void nanotech_orbit_spin(struct Moby *);
    extern void nanotech_l01_orb_position(struct Moby *, f32 *, s32);
    extern u8 *particle_spawn_follow_sparkle(void *, s32, s32, s32);
    extern void moby_carry_delta(struct Moby *, u8 *, u8 *, void *);
    extern s32 timer_tick_short_us(void *);
    extern s32 fe_func_0038CAD0(void *);
    extern void fe_func_003CD250(void *);
    extern s32 nanotech_heal_glow_draw_us(struct Moby *);
    extern void nanotech_orbs_sparkle_us(struct Moby *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void hud_health_show_us(s32);
    extern void moby_remove_us(struct Moby *);
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_set_state(struct Moby *, s32, s32);
    extern f32 scalar_cubic(f32, f32, f32, f32, f32);
    NanotechPickupVars *rec;
    struct { vu0_v4 a, b, c, d, e, f, g; } L;
    struct HeroShadowHERO0063F0C8 *w;
    struct LaserRecord *o0;
    NanotechPickupFlight *sq;
    NanotechOrbParticle *p;
    u8 *q;
    s32 i0, i2b, i3, i4, i5, i6, i7, i8, i9;
    struct LaserRecord *o1;
    struct Hero *hero2;
    struct Hero *hero3b;
    struct Hero *hero4;
    struct PlayerBolt *tbl2;
    struct PlayerBolt *tbl3;
    struct PlayerBolt *tbl4;
    s32 lim2, lim3, lim4;
    s32 v2, v3, v4;
    s32 kind;
    f32 *sp;
    f32 a;
    f32 b;
    f32 f;

    rec = self->pvar;
    switch (self->state) {
    case 0:
        self->mode_flags |= 0x41;
        self->state = 1;
        self->collision = 0;
        self->class_byte = 0;
        o0 = (struct LaserRecord *)self->parent;
        self->position = o0->position;
        self->rotation = o0->rotation;
        vec_set_length_us(&rec->point, &self->matrix[2], 0.5f);
        vec_add_ab(&rec->point, &rec->point, &self->position);
        rec->unk_00 = 0.0f;
        rec->unk_08 = 0;
        rec->angle = rand_range_us(rec->unk_00, 3.14159274f);
        rec->unk_46 = 0;
        rec->platform = 0;
        for (i0 = 0; i0 < 4; i0++) {
            rec->unk_50[i0] = fe_func_00382468(255);
        }
        for (i0 = 0; i0 < 4; i0++) {
            rec->unk_48[i0] = D_L01_001DE1AC_0039CC78;
        }
        for (i0 = 0; i0 < rec->unk_0A; i0++) {
            rec->ptr[i0] = 0;
        }
        if (nanotech_pickup_leader_us == 0) {
            void *right = self->matrix;
            mat3_from_euler_vu0_us(right, &self->rotation);
            nanotech_pickup_leader_us = self;
            self->update_dist = 0xFF;
            rec->unk_0B = 0;
            vec_set_length_us(&D_L01_001E2100_0039CC78[0], right, D_L01_001DE168_0039CC78);
            D_L01_001E2100_0039CC78[3] = self->matrix[2];
            vec_set_length_us(&D_L01_001E2100_0039CC78[1], &self->matrix[1], D_L01_001DE168_0039CC78);
            D_L01_001E2100_0039CC78[4] = *(vu0_v4 *)right;
            vec_set_length_us(&D_L01_001E2100_0039CC78[2], &self->matrix[2], D_L01_001DE168_0039CC78);
            D_L01_001E2100_0039CC78[5] = self->matrix[1];
        }
        a = rand_range_us(0.0f, 6.28318548f);
        b = rand_range_us(-1.57079637f, 1.57079637f);
        fe_func_00382760(rec->unk_20, 1.0f, a, b);
        rec->unk_2C = rand_range_signed_us(0.785398006f, 1.57079637f);
        /* fall through */
    case 1:
        o1 = (struct LaserRecord *)self->parent;
        self->position = o1->position;
        rec->point = o1->position;
        offset_down_gravity_us(&self->position, &rec->point, &rec->point, -0.5f);
        w = (struct HeroShadowHERO0063F0C8 *)self->parent;
        if ((s8)(w)->unk_20 < 0 || crate_is_deactivated(w) != 0 || w == self) {
            self->state = 2;
            rec->unk_40 = 0;
        }
        /* fall through */
    case 2:
        if (self->state == 2) {
            rec->point = self->position;
            offset_down_gravity_us(&self->position, &rec->point, &rec->point, -0.5f);
            nanotech_orbs_fall_us(self);
            for (i3 = 0; i3 < rec->unk_0A; i3++) {
                sq = (NanotechPickupFlight *)rec->ptr[i3];
                if (sq != 0) {
                    sq = (NanotechPickupFlight *)((u8 *)sq + 0x20);
                    f = fast_sin_us(sq->angle);
                    sq->y8 = D_L01_001DE1B0_0039CC78 * f + D_L01_001DE168_0039CC78;
                    sq->angle = angle_add_us(sq->angle, D_L01_001DE1B8_0039CC78[i3]);
                }
            }
        }
        tbl2 = player_bolts_us;
        hero2 = &hero_us;
        lim2 = tbl2->unk_08;
        if (hero2->body_kind == 1) lim2 = 4;
        if (self->state != 1 && nanotech_pickup_leader_us != 0 && nanotech_pickup_leader_us->pvar != 0 &&
            hero2->health != 0 &&
            (hero2->health + (*(u8 **)&nanotech_pickup_leader_us->pvar)[0xB] < lim2 ||
             (mirror_mode_enabled_us[1] != 0 && hero2->invulnerable_frames == 0)) &&
            (rec->ptr[0] != 0 || rec->ptr[1] != 0 || rec->ptr[2] != 0) &&
            vec_distance_us(&self->position, &hero_us.pos) < 10.0f && nanotech_orbs_hero_in_sight(self) != 0) {
            self->state = 3;
            (*(u8 **)&nanotech_pickup_leader_us->pvar)[0xB] += 1;
            w = (struct HeroShadowHERO0063F0C8 *)&hero_us.pos;
            if (mirror_mode_enabled_us[1] != 0) w->unk_15C = 600;
            rec->boost_ticks = nanotech_pickup_collect_frames_us;
            w = (struct HeroShadowHERO0063F0C8 *)((u8 *)w + 0x260);
            fe_func_0038CE20(&L.d, w, -D_L01_001DE1A8_0039CC78);
            vec_add_ba(&L.d, &hero_us.pos, &L.d);
            fe_func_0038CE20(&L.a, w, -D_L01_001DE1A4_0039CC78);
            vec_sub_ab(&L.c, &L.d, &self->position);
            offset_down_gravity_us(&self->position, &L.c, &L.c, 0.5f);
            fe_func_0038CE90(&L.e, &L.c, &L.a);
            fe_func_0038CE90(&L.a, &L.e, &L.c);
            vec_rotate_axis_us(&L.a, &L.a, &L.c, -1.57079637f);
            vec_set_length_us(&L.a, &L.a, D_L01_001DE1A4_0039CC78);
            fe_func_0038CE20(&L.f, &L.c, 0.5f);
            for (i4 = 0; i4 < rec->unk_0A; i4++) {
                p = rec->ptr[i4];
                if (p != 0) {
                    typedef struct { f32 x, y, z; } Xyz_39E1B0;
                    Xyz_39E1B0 *d3, *d4, *s3;
                    sq = &p->s;
                    vec_rotate_axis_us(&L.b, &L.a, &L.c, (f32)i4 * 0.448549628f);
                    vec_add_ab(&L.g, &L.f, &L.b);
                    d3 = (Xyz_39E1B0 *)&sq->unk_04;
                    d4 = (Xyz_39E1B0 *)&sq->unk_10;
                    d3->x = L.g.x;
                    d3->y = L.g.y;
                    d3->z = L.g.z;
                    s3 = (Xyz_39E1B0 *)&rec->ptr[i4]->unk_10;
                    d4->x = s3->x;
                    d4->y = s3->y;
                    d4->z = s3->z;
                    v2 = fe_func_00382498(nanotech_pickup_flight_frames_min_us, D_L01_001DE19C_0039CC78);
                    sq->flight_ticks = v2;
                    sq->flight_ticks2 = v2;
                }
            }
        }
        rec->unk_00 = D_L01_001DE164_0039CC78 * fast_sin_us(rec->angle);
        rec->angle = angle_add_us(rec->angle, nanotech_pickup_bob_speed_us);
        if ((u8 *)nanotech_pickup_leader_us == self) nanotech_orbit_spin(self);
        L.a = self->position;
        offset_down_gravity_us(&self->position, &L.a, &L.a, -0.5f);
        L.a.w = 1.0f;
        if (sphere_frustum_classify_us(&L.a, 64.0f) >= 0) {
            kind = 0x28;
            if (10.0f < vec_distance_xy_us(&self->position, D_L01_001E2AC0_0039CC78)) kind = 5;
            for (i5 = 0; i5 < rec->unk_0A; i5++) {
                nanotech_l01_orb_position(self, (f32 *)&L.b, i5);
                q = particle_spawn_follow_sparkle(&L.b, kind, 2, 0);
                if (q != 0) {
                    NanotechOrbParticle *pt = (NanotechOrbParticle *)q;
                    NanotechPickupFlight *pq = &pt->s;
                    L.c = self->position;
                    qzero(&L.d);
                    if (self->state == 1) {
                        moby_carry_delta(self, (u8 *)self->parent, &self->position, &L.d);
                    } else if (rec->platform != 0) {
                        moby_carry_delta(self, (u8 *)rec->platform, &self->position, &L.d);
                        vec_sub_ab(&L.c, &L.c, &L.d);
                    }
                    vec_add_ab(&L.b, &L.b, &L.d);
                    pq->unk_10 = pt->unk_10 - L.c.x;
                    pq->y14 = pt->y14 - L.c.y;
                    pq->unk_18 = pt->unk_18 - L.c.z;
                    if (self->state == 2) {
                        *(u8 **)&pq->unk_04 = self;
                    } else {
                        *(u8 **)&pq->unk_04 = (u8 *)self->parent;
                    }
                    if (rec->unk_47) {
                        pt->unk_04 = D_L01_001DE154_0039CC78;
                    } else {
                        pt->unk_04 = D_L01_001DE150_0039CC78;
                    }
                    pt->unk_0C = nanotech_pickup_glow_size_us;
                }
                if (rec->ptr[i5] == 0) {
                    rec->ptr[i5] = (NanotechOrbParticle *)particle_spawn_follow_sparkle(&L.b, 0, 1, 0);
                    if (rec->ptr[i5] != 0) {
                        NanotechPickupFlight *sqn = &rec->ptr[i5]->s;
                        sqn->angle = 0.0f;
                        sqn->y8 = D_L01_001DE168_0039CC78;
                        rec->ptr[i5]->unk_0C = nanotech_pickup_orb_size_us;
                        if (rec->unk_47) {
                            rec->ptr[i5]->unk_04 = D_L01_001DE154_0039CC78;
                        } else {
                            rec->ptr[i5]->unk_04 = D_L01_001DE150_0039CC78;
                        }
                    }
                } else {
                    *(vu0_q *)&rec->ptr[i5]->unk_10 = *(vu0_q *)&L.b;
                    rec->ptr[i5]->unk_08 += nanotech_pickup_orb_spin_us;
                }
            }
        } else if (D_L01_001DB02C_0039CC78 != 0 || rec->platform != 0) {
            for (i6 = 0; i6 < rec->unk_0A; i6++) {
                if (rec->ptr[i6] != 0) *(vu0_q *)&rec->ptr[i6]->unk_10 = *(vu0_q *)&self->position;
            }
        }
        if (fe_func_0038CAD0(&rec->unk_70) != 0) {
            for (i2b = 0; i2b < rec->unk_0A; i2b++) {
                if (rec->ptr[i2b] != 0) {
                    fe_func_003CD250(rec->ptr[i2b]);
                    rec->ptr[i2b] = 0;
                }
            }
            if ((u8 *)nanotech_pickup_leader_us == self) {
                self->state = 4;
            } else {
                moby_remove_us(self);
            }
        }
        break;
    case 3:
        if ((u8 *)nanotech_pickup_leader_us == self) nanotech_orbit_spin(self);
        if (rec->unk_46 != 0) {
            u8 *w3a = hero_gravity_down_us;
            fe_func_0038CE20(&self->position, w3a, -D_L01_001DE1A8_0039CC78);
            vec_add_ab(&self->position, w3a - 0x260, &self->position);
            self->rotation.w = 0.52359879f;
            if (nanotech_heal_glow_draw_us(self) != 0) {
                if (fe_func_00382468(5) == 0) nanotech_orbs_sparkle_us(self);
            }
        }
        hero3b = &hero_us;
        tbl3 = player_bolts_us;
        lim3 = tbl3->unk_08;
        if (hero3b->body_kind == 1) lim3 = 4;
        if (hero3b->health == lim3 && hero3b->invulnerable_frames != 0 && mirror_mode_enabled_us[1] != 0) {
            v3 = nanotech_pickup_hold_frames_us;
            if (rec->boost_ticks < v3) {
                rec->boost_ticks = v3;
                for (i7 = 0; i7 < 4; i7++) rec->unk_48[i7]++;
            }
        }
        if (timer_tick_short_us(&rec->boost_ticks) != 0) {
            for (i8 = 0; i8 < rec->unk_0A; i8++) {
                if (rec->ptr[i8] != 0) {
                    fe_func_003CD250(rec->ptr[i8]);
                    rec->ptr[i8] = 0;
                }
            }
            if ((u8 *)nanotech_pickup_leader_us == self) {
                self->state = 4;
            } else {
                moby_remove_us(self);
            }
        } else {
            u8 *w3b = hero_gravity_down_us;
            fe_func_0038CE20(&L.c, w3b, -D_L01_001DE1A8_0039CC78);
            vec_add_ab(&L.c, w3b - 0x260, &L.c);
            for (i9 = 0; i9 < rec->unk_0A; i9++) {
                p = rec->ptr[i9];
                if (p != 0) {
                    sq = &p->s;
                    if (timer_tick_short_us(&sq->flight_ticks2) != 0) {
                        if (rec->unk_46 == 0) {
                            s32 n;
                            hero4 = &hero_us;
                            tbl4 = player_bolts_us;
                            lim4 = tbl4->unk_08;
                            if (hero4->body_kind == 1) lim4 = 4;
                            v4 = hero4->health;
                            if (v4 != 0) {
                                n = v4 + (s32)rec->unk_3C;
                                if (lim4 < n) n = lim4;
                                hero4->health = n;
                                nanotech_pickup_health_total_us += rec->unk_3C;
                                if (v4 != n) hud_health_show_us(360);
                            }
                            {
                                struct VarsRecord *ir = nanotech_pickup_leader_us->pvar;
                                s32 d5 = ir->in_flight - 1;
                                ir->in_flight = d5;
                                if ((s32)(d5 << 24) < 0) ir->in_flight = 0;
                            }
                            if (rec->unk_47) {
                                class_sound_play(1, 0x20, self, 0x200);
                            } else {
                                class_sound_play(1, 0x20, self, 0x1F5);
                            }
                            rec->unk_46 = 1;
                        }
                        fe_func_003CD250(p);
                        rec->ptr[i9] = 0;
                    } else {
                        NanotechOrbParticle *n2;
                        *(vu0_q *)&L.e = *(vu0_q *)&p->unk_10;
                        f = 1.0f - (f32)sq->flight_ticks2 / (f32)sq->flight_ticks;
                        sp = &p->s.orb_position_x;
                        L.b.x = sp[0];
                        L.b.y = sp[1];
                        L.b.z = sp[2];
                        L.b.w = 0.0f;
                        L.a.x = L.b.x - sq->unk_04;
                        L.a.y = L.b.y - sq->y8;
                        L.a.z = L.b.z - sq->angle;
                        L.d.x = L.c.x - sq->unk_04;
                        L.d.y = L.c.y - sq->y8;
                        L.d.z = L.c.z - sq->angle;
                        p->unk_10 = scalar_cubic(L.a.x, L.b.x, L.c.x, L.d.x, f);
                        p->y14 = scalar_cubic(L.a.y, L.b.y, L.c.y, L.d.y, f);
                        p->unk_18 = scalar_cubic(L.a.z, L.b.z, L.c.z, L.d.z, f);
                        L.f.x = rand_range_signed_us(0.0f, 0.00999999978f) + p->unk_10;
                        L.f.y = rand_range_signed_us(0.0f, 0.00999999978f) + p->y14;
                        L.f.z = rand_range_signed_us(0.0f, 0.00999999978f) + p->unk_18;
                        n2 = (NanotechOrbParticle *)particle_spawn_follow_sparkle(&L.f, 0x14, 0, 0);
                        if (n2 != 0) {
                            if (rec->unk_47) n2->unk_04 = D_L01_001DE154_0039CC78;
                            else n2->unk_04 = D_L01_001DE150_0039CC78;
                            n2->unk_0C = nanotech_pickup_glow_size_us;
                        }
                        vec_add_ba(&L.e, &p->unk_10, &L.e);
                        fe_func_0038CE20(&L.e, &L.e, 0.5f);
                        L.f.x = rand_range_signed_us(0.0f, 0.00999999978f) + L.e.x;
                        L.f.y = rand_range_signed_us(0.0f, 0.00999999978f) + L.e.y;
                        L.f.z = rand_range_signed_us(0.0f, 0.00999999978f) + L.e.z;
                        n2 = (NanotechOrbParticle *)particle_spawn_follow_sparkle(&L.f, 0x14, 0, 0);
                        if (n2 != 0) {
                            if (rec->unk_47) n2->unk_04 = D_L01_001DE154_0039CC78;
                            else n2->unk_04 = D_L01_001DE150_0039CC78;
                            n2->unk_0C = nanotech_pickup_glow_size_us;
                        }
                    }
                }
            }
        }
        break;
    case 4:
        if ((u8 *)nanotech_pickup_leader_us == self) nanotech_orbit_spin(self);
        break;
    case 5:
        if ((D_L01_001DFBC0_0039CC78 & 1) != 0 && level_chunk_is_current_at(&self->position) != 0) moby_set_state(self, 2, -1);
        break;
    }
}
/* localdecomp:end func_L01_0039CC78 */
