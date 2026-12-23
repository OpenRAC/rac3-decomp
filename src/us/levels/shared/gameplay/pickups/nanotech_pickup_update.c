#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_0039E1B0 (src/levels/shared/L01_0039E1B0.c): the four timers are used as
 * they are and the frame counts are 60 Hz ones (600, 0x28 and 5, 360, 0x14); PAL scales the timers with
 * (n * 5 + 2) / 6 and has 500, 0x21 and 4, 300, 0x11. The strand's two points are copied through
 * three-float pointers and the timer range is passed straight to the call */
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
extern u8 *nanotech_pickup_leader_us;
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

typedef struct {
    u8 *w4;
    f32 x4, y8, zC;
    f32 x10, y14, z18;
    s16 h1C;
    s16 h1E;
} NanotechPickupFlight;

typedef struct {
    u8 p0[4];
    s32 w4;
    u8 b8;
    u8 p9[3];
    f32 fC;
    f32 x10, y14, z18;
    u8 p1C[4];
    NanotechPickupFlight s;
} NanotechPickupParticle;

typedef struct {
    f32 f0;
    f32 f4;
    s16 h8;
    u8 b0A;
    u8 b0B;
    s32 wC;
    vu0_v4 v10;
    f32 v20[3];
    f32 f2C;
    NanotechPickupParticle *ptr[3];
    f32 f3C;
    s32 w40;
    s16 h44;
    u8 b46;
    u8 b47;
    u16 h48[4];
    f32 f50[4];
    u8 p60[0x10];
    s32 w70;
} NanotechPickupVars;

extern u8 hero_us[];
extern u8 hero_gravity_down_us[];
extern u8 mirror_mode_enabled_us[8];
extern u8 player_bolts_us[];
extern u8 D_L01_001E2AC0_0039CC78[];
/* the strand basis, declared as small data like func_L40_003DA9A0's D_L40_00249650 (address rebuilt per copy) */
extern vu0_v4 D_L01_001E2100_0039CC78[6] __attribute__((section(".sdata")));

void nanotech_pickup_update(u8 *self) {
    extern void fe_func_0038CF68(void *, void *, f32);
    extern void fe_func_0038D308(void *, void *);
    extern f32 fe_func_003824E0(f32, f32);
    extern s32 fe_func_00382468(s32);
    extern s32 fe_func_00382498(s32, s32);
    extern f32 rand_range_signed(f32, f32);
    extern void fe_func_00382760(void *, f32, f32, f32);
    extern void fe_func_003C5278(void *, void *, void *, f32);
    extern s32 crate_is_deactivated(void *);
    extern void nanotech_orbs_fall(u8 *);
    extern f32 fe_func_0038D0B0(f32);
    extern f32 fe_func_0038DAB8(f32, f32);
    extern f32 fe_func_0038CF00(void *, void *);
    extern f32 fe_func_0038CF38(void *, void *);
    extern s32 nanotech_orbs_hero_in_sight(u8 *);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern void fe_func_0038CE90(void *, void *, void *);
    extern void fe_func_0038D890(void *, void *, void *, f32);
    extern s32 fe_func_0038DC20(void *, f32);
    extern void nanotech_orbit_spin(u8 *);
    extern void nanotech_l01_orb_position(u8 *, f32 *, s32);
    extern u8 *particle_spawn_follow_sparkle(void *, s32, s32, s32);
    extern void moby_carry_delta(u8 *, u8 *, u8 *, void *);
    extern s32 fe_func_0038CB00(void *);
    extern s32 fe_func_0038CAD0(void *);
    extern void fe_func_003CD250(void *);
    extern s32 nanotech_heal_glow_draw(u8 *);
    extern void nanotech_orbs_sparkle(u8 *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void fe_func_003E4D10(s32);
    extern void fe_func_003C2880(u8 *);
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_set_state(u8 *, s32, s32);
    extern f32 scalar_cubic(f32, f32, f32, f32, f32);
    NanotechPickupVars *rec;
    struct { vu0_v4 a, b, c, d, e, f, g; } L;
    u8 *w;
    u8 *o0;
    NanotechPickupFlight *sq;
    NanotechPickupParticle *p;
    u8 *q;
    s32 i0, i2b, i3, i4, i5, i6, i7, i8, i9;
    u8 *o1;
    u8 *hero2, *hero3b, *hero4;
    u8 *tbl2, *tbl3, *tbl4;
    s32 lim2, lim3, lim4;
    s32 v2, v3, v4;
    s32 kind;
    f32 *sp;
    f32 a;
    f32 b;
    f32 f;

    rec = *(NanotechPickupVars **)(self + 0x68);
    switch (self[0x20]) {
    case 0:
        *(u16 *)(self + 0x34) |= 0x41;
        self[0x20] = 1;
        *(s32 *)(self + 0x98) = 0;
        self[0xBC] = 0;
        o0 = *(u8 **)(self + 0xB8);
        *(vu0_q *)(self + 0x10) = *(vu0_q *)(o0 + 0x10);
        *(vu0_q *)(self + 0xF0) = *(vu0_q *)(o0 + 0xF0);
        fe_func_0038CF68(&rec->v10, self + 0xE0, 0.5f);
        vec_add_ab(&rec->v10, &rec->v10, self + 0x10);
        rec->f0 = 0.0f;
        rec->h8 = 0;
        rec->f4 = fe_func_003824E0(rec->f0, 3.14159274f);
        rec->b46 = 0;
        rec->wC = 0;
        for (i0 = 0; i0 < 4; i0++) {
            rec->f50[i0] = fe_func_00382468(255);
        }
        for (i0 = 0; i0 < 4; i0++) {
            rec->h48[i0] = D_L01_001DE1AC_0039CC78;
        }
        for (i0 = 0; i0 < rec->b0A; i0++) {
            rec->ptr[i0] = 0;
        }
        if (nanotech_pickup_leader_us == 0) {
            void *right = self + 0xC0;
            fe_func_0038D308(right, self + 0xF0);
            nanotech_pickup_leader_us = self;
            self[0x30] = 0xFF;
            rec->b0B = 0;
            fe_func_0038CF68(&D_L01_001E2100_0039CC78[0], right, D_L01_001DE168_0039CC78);
            D_L01_001E2100_0039CC78[3] = *(vu0_v4 *)(self + 0xE0);
            fe_func_0038CF68(&D_L01_001E2100_0039CC78[1], self + 0xD0, D_L01_001DE168_0039CC78);
            D_L01_001E2100_0039CC78[4] = *(vu0_v4 *)right;
            fe_func_0038CF68(&D_L01_001E2100_0039CC78[2], self + 0xE0, D_L01_001DE168_0039CC78);
            D_L01_001E2100_0039CC78[5] = *(vu0_v4 *)(self + 0xD0);
        }
        a = fe_func_003824E0(0.0f, 6.28318548f);
        b = fe_func_003824E0(-1.57079637f, 1.57079637f);
        fe_func_00382760(rec->v20, 1.0f, a, b);
        rec->f2C = rand_range_signed(0.785398006f, 1.57079637f);
        /* fall through */
    case 1:
        o1 = *(u8 **)(self + 0xB8);
        *(vu0_q *)(self + 0x10) = *(vu0_q *)(o1 + 0x10);
        *(vu0_q *)&rec->v10 = *(vu0_q *)(o1 + 0x10);
        fe_func_003C5278(self + 0x10, &rec->v10, &rec->v10, -0.5f);
        w = *(u8 **)(self + 0xB8);
        if ((s8)w[0x20] < 0 || crate_is_deactivated(w) != 0 || w == self) {
            self[0x20] = 2;
            rec->w40 = 0;
        }
        /* fall through */
    case 2:
        if (self[0x20] == 2) {
            *(vu0_q *)&rec->v10 = *(vu0_q *)(self + 0x10);
            fe_func_003C5278(self + 0x10, &rec->v10, &rec->v10, -0.5f);
            nanotech_orbs_fall(self);
            for (i3 = 0; i3 < rec->b0A; i3++) {
                sq = (NanotechPickupFlight *)rec->ptr[i3];
                if (sq != 0) {
                    sq = (NanotechPickupFlight *)((u8 *)sq + 0x20);
                    f = fe_func_0038D0B0(sq->zC);
                    sq->y8 = D_L01_001DE1B0_0039CC78 * f + D_L01_001DE168_0039CC78;
                    sq->zC = fe_func_0038DAB8(sq->zC, D_L01_001DE1B8_0039CC78[i3]);
                }
            }
        }
        tbl2 = player_bolts_us;
        hero2 = hero_us;
        lim2 = *(s32 *)(tbl2 + 8);
        if (hero2[0x25E4] == 1) lim2 = 4;
        if (self[0x20] != 1 && nanotech_pickup_leader_us != 0 && *(u8 **)(nanotech_pickup_leader_us + 0x68) != 0 &&
            *(s32 *)(hero2 + 0x2850) != 0 &&
            (*(s32 *)(hero2 + 0x2850) + (*(u8 **)(nanotech_pickup_leader_us + 0x68))[0xB] < lim2 ||
             (mirror_mode_enabled_us[1] != 0 && *(s16 *)(hero2 + 0x1DC) == 0)) &&
            (rec->ptr[0] != 0 || rec->ptr[1] != 0 || rec->ptr[2] != 0) &&
            fe_func_0038CF00(self + 0x10, hero_us + 0x80) < 10.0f && nanotech_orbs_hero_in_sight(self) != 0) {
            self[0x20] = 3;
            (*(u8 **)(nanotech_pickup_leader_us + 0x68))[0xB] += 1;
            w = hero_us + 0x80;
            if (mirror_mode_enabled_us[1] != 0) *(s16 *)(w + 0x15C) = 600;
            rec->h44 = nanotech_pickup_collect_frames_us;
            w += 0x260;
            fe_func_0038CE20(&L.d, w, -D_L01_001DE1A8_0039CC78);
            vec_add_ba(&L.d, hero_us + 0x80, &L.d);
            fe_func_0038CE20(&L.a, w, -D_L01_001DE1A4_0039CC78);
            vec_sub_ab(&L.c, &L.d, self + 0x10);
            fe_func_003C5278(self + 0x10, &L.c, &L.c, 0.5f);
            fe_func_0038CE90(&L.e, &L.c, &L.a);
            fe_func_0038CE90(&L.a, &L.e, &L.c);
            fe_func_0038D890(&L.a, &L.a, &L.c, -1.57079637f);
            fe_func_0038CF68(&L.a, &L.a, D_L01_001DE1A4_0039CC78);
            fe_func_0038CE20(&L.f, &L.c, 0.5f);
            for (i4 = 0; i4 < rec->b0A; i4++) {
                p = rec->ptr[i4];
                if (p != 0) {
                    typedef struct { f32 x, y, z; } Xyz_39E1B0;
                    Xyz_39E1B0 *d3, *d4, *s3;
                    sq = &p->s;
                    fe_func_0038D890(&L.b, &L.a, &L.c, (f32)i4 * 0.448549628f);
                    vec_add_ab(&L.g, &L.f, &L.b);
                    d3 = (Xyz_39E1B0 *)&sq->x4;
                    d4 = (Xyz_39E1B0 *)&sq->x10;
                    d3->x = L.g.x;
                    d3->y = L.g.y;
                    d3->z = L.g.z;
                    s3 = (Xyz_39E1B0 *)&rec->ptr[i4]->x10;
                    d4->x = s3->x;
                    d4->y = s3->y;
                    d4->z = s3->z;
                    v2 = fe_func_00382498(nanotech_pickup_flight_frames_min_us, D_L01_001DE19C_0039CC78);
                    sq->h1C = v2;
                    sq->h1E = v2;
                }
            }
        }
        rec->f0 = D_L01_001DE164_0039CC78 * fe_func_0038D0B0(rec->f4);
        rec->f4 = fe_func_0038DAB8(rec->f4, nanotech_pickup_bob_speed_us);
        if (nanotech_pickup_leader_us == self) nanotech_orbit_spin(self);
        *(vu0_q *)&L.a = *(vu0_q *)(self + 0x10);
        fe_func_003C5278(self + 0x10, &L.a, &L.a, -0.5f);
        L.a.w = 1.0f;
        if (fe_func_0038DC20(&L.a, 64.0f) >= 0) {
            kind = 0x28;
            if (10.0f < fe_func_0038CF38(self + 0x10, D_L01_001E2AC0_0039CC78)) kind = 5;
            for (i5 = 0; i5 < rec->b0A; i5++) {
                nanotech_l01_orb_position(self, (f32 *)&L.b, i5);
                q = particle_spawn_follow_sparkle(&L.b, kind, 2, 0);
                if (q != 0) {
                    NanotechPickupParticle *pt = (NanotechPickupParticle *)q;
                    NanotechPickupFlight *pq = &pt->s;
                    *(vu0_q *)&L.c = *(vu0_q *)(self + 0x10);
                    qzero(&L.d);
                    if (self[0x20] == 1) {
                        moby_carry_delta(self, *(u8 **)(self + 0xB8), self + 0x10, &L.d);
                    } else if (rec->wC != 0) {
                        moby_carry_delta(self, (u8 *)rec->wC, self + 0x10, &L.d);
                        vec_sub_ab(&L.c, &L.c, &L.d);
                    }
                    vec_add_ab(&L.b, &L.b, &L.d);
                    pq->x10 = pt->x10 - L.c.x;
                    pq->y14 = pt->y14 - L.c.y;
                    pq->z18 = pt->z18 - L.c.z;
                    if (self[0x20] == 2) {
                        *(u8 **)&pq->x4 = self;
                    } else {
                        *(u8 **)&pq->x4 = *(u8 **)(self + 0xB8);
                    }
                    if (rec->b47) {
                        pt->w4 = D_L01_001DE154_0039CC78;
                    } else {
                        pt->w4 = D_L01_001DE150_0039CC78;
                    }
                    pt->fC = nanotech_pickup_glow_size_us;
                }
                if (rec->ptr[i5] == 0) {
                    rec->ptr[i5] = (NanotechPickupParticle *)particle_spawn_follow_sparkle(&L.b, 0, 1, 0);
                    if (rec->ptr[i5] != 0) {
                        NanotechPickupFlight *sqn = &rec->ptr[i5]->s;
                        sqn->zC = 0.0f;
                        sqn->y8 = D_L01_001DE168_0039CC78;
                        rec->ptr[i5]->fC = nanotech_pickup_orb_size_us;
                        if (rec->b47) {
                            rec->ptr[i5]->w4 = D_L01_001DE154_0039CC78;
                        } else {
                            rec->ptr[i5]->w4 = D_L01_001DE150_0039CC78;
                        }
                    }
                } else {
                    *(vu0_q *)&rec->ptr[i5]->x10 = *(vu0_q *)&L.b;
                    rec->ptr[i5]->b8 += nanotech_pickup_orb_spin_us;
                }
            }
        } else if (D_L01_001DB02C_0039CC78 != 0 || rec->wC != 0) {
            for (i6 = 0; i6 < rec->b0A; i6++) {
                if (rec->ptr[i6] != 0) *(vu0_q *)&rec->ptr[i6]->x10 = *(vu0_q *)(self + 0x10);
            }
        }
        if (fe_func_0038CAD0(&rec->w70) != 0) {
            for (i2b = 0; i2b < rec->b0A; i2b++) {
                if (rec->ptr[i2b] != 0) {
                    fe_func_003CD250(rec->ptr[i2b]);
                    rec->ptr[i2b] = 0;
                }
            }
            if (nanotech_pickup_leader_us == self) {
                self[0x20] = 4;
            } else {
                fe_func_003C2880(self);
            }
        }
        break;
    case 3:
        if (nanotech_pickup_leader_us == self) nanotech_orbit_spin(self);
        if (rec->b46 != 0) {
            u8 *w3a = hero_gravity_down_us;
            fe_func_0038CE20(self + 0x10, w3a, -D_L01_001DE1A8_0039CC78);
            vec_add_ab(self + 0x10, w3a - 0x260, self + 0x10);
            *(f32 *)(self + 0xFC) = 0.52359879f;
            if (nanotech_heal_glow_draw(self) != 0) {
                if (fe_func_00382468(5) == 0) nanotech_orbs_sparkle(self);
            }
        }
        hero3b = hero_us;
        tbl3 = player_bolts_us;
        lim3 = *(s32 *)(tbl3 + 8);
        if (hero3b[0x25E4] == 1) lim3 = 4;
        if (*(s32 *)(hero3b + 0x2850) == lim3 && *(s16 *)(hero3b + 0x1DC) != 0 && mirror_mode_enabled_us[1] != 0) {
            v3 = nanotech_pickup_hold_frames_us;
            if (rec->h44 < v3) {
                rec->h44 = v3;
                for (i7 = 0; i7 < 4; i7++) rec->h48[i7]++;
            }
        }
        if (fe_func_0038CB00(&rec->h44) != 0) {
            for (i8 = 0; i8 < rec->b0A; i8++) {
                if (rec->ptr[i8] != 0) {
                    fe_func_003CD250(rec->ptr[i8]);
                    rec->ptr[i8] = 0;
                }
            }
            if (nanotech_pickup_leader_us == self) {
                self[0x20] = 4;
            } else {
                fe_func_003C2880(self);
            }
        } else {
            u8 *w3b = hero_gravity_down_us;
            fe_func_0038CE20(&L.c, w3b, -D_L01_001DE1A8_0039CC78);
            vec_add_ab(&L.c, w3b - 0x260, &L.c);
            for (i9 = 0; i9 < rec->b0A; i9++) {
                p = rec->ptr[i9];
                if (p != 0) {
                    sq = &p->s;
                    if (fe_func_0038CB00(&sq->h1E) != 0) {
                        if (rec->b46 == 0) {
                            s32 n;
                            hero4 = hero_us;
                            tbl4 = player_bolts_us;
                            lim4 = *(s32 *)(tbl4 + 8);
                            if (hero4[0x25E4] == 1) lim4 = 4;
                            v4 = *(s32 *)(hero4 + 0x2850);
                            if (v4 != 0) {
                                n = v4 + (s32)rec->f3C;
                                if (lim4 < n) n = lim4;
                                *(s32 *)(hero4 + 0x2850) = n;
                                nanotech_pickup_health_total_us += rec->f3C;
                                if (v4 != n) fe_func_003E4D10(360);
                            }
                            {
                                u8 *ir = *(u8 **)(nanotech_pickup_leader_us + 0x68);
                                s32 d5 = ir[0xB] - 1;
                                ir[0xB] = d5;
                                if ((s32)(d5 << 24) < 0) ir[0xB] = 0;
                            }
                            if (rec->b47) {
                                class_sound_play(1, 0x20, self, 0x200);
                            } else {
                                class_sound_play(1, 0x20, self, 0x1F5);
                            }
                            rec->b46 = 1;
                        }
                        fe_func_003CD250(p);
                        rec->ptr[i9] = 0;
                    } else {
                        NanotechPickupParticle *n2;
                        *(vu0_q *)&L.e = *(vu0_q *)&p->x10;
                        f = 1.0f - (f32)sq->h1E / (f32)sq->h1C;
                        sp = &p->s.x10;
                        L.b.x = sp[0];
                        L.b.y = sp[1];
                        L.b.z = sp[2];
                        L.b.w = 0.0f;
                        L.a.x = L.b.x - sq->x4;
                        L.a.y = L.b.y - sq->y8;
                        L.a.z = L.b.z - sq->zC;
                        L.d.x = L.c.x - sq->x4;
                        L.d.y = L.c.y - sq->y8;
                        L.d.z = L.c.z - sq->zC;
                        p->x10 = scalar_cubic(L.a.x, L.b.x, L.c.x, L.d.x, f);
                        p->y14 = scalar_cubic(L.a.y, L.b.y, L.c.y, L.d.y, f);
                        p->z18 = scalar_cubic(L.a.z, L.b.z, L.c.z, L.d.z, f);
                        L.f.x = rand_range_signed(0.0f, 0.00999999978f) + p->x10;
                        L.f.y = rand_range_signed(0.0f, 0.00999999978f) + p->y14;
                        L.f.z = rand_range_signed(0.0f, 0.00999999978f) + p->z18;
                        n2 = (NanotechPickupParticle *)particle_spawn_follow_sparkle(&L.f, 0x14, 0, 0);
                        if (n2 != 0) {
                            if (rec->b47) n2->w4 = D_L01_001DE154_0039CC78;
                            else n2->w4 = D_L01_001DE150_0039CC78;
                            n2->fC = nanotech_pickup_glow_size_us;
                        }
                        vec_add_ba(&L.e, &p->x10, &L.e);
                        fe_func_0038CE20(&L.e, &L.e, 0.5f);
                        L.f.x = rand_range_signed(0.0f, 0.00999999978f) + L.e.x;
                        L.f.y = rand_range_signed(0.0f, 0.00999999978f) + L.e.y;
                        L.f.z = rand_range_signed(0.0f, 0.00999999978f) + L.e.z;
                        n2 = (NanotechPickupParticle *)particle_spawn_follow_sparkle(&L.f, 0x14, 0, 0);
                        if (n2 != 0) {
                            if (rec->b47) n2->w4 = D_L01_001DE154_0039CC78;
                            else n2->w4 = D_L01_001DE150_0039CC78;
                            n2->fC = nanotech_pickup_glow_size_us;
                        }
                    }
                }
            }
        }
        break;
    case 4:
        if (nanotech_pickup_leader_us == self) nanotech_orbit_spin(self);
        break;
    case 5:
        if ((D_L01_001DFBC0_0039CC78 & 1) != 0 && level_chunk_is_current_at(self + 0x10) != 0) moby_set_state(self, 2, -1);
        break;
    }
}
/* localdecomp:end func_L01_0039CC78 */
