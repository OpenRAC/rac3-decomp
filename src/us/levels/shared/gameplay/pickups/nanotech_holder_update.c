#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00302118 (src/levels/shared/L01_00302118.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00301F58 */

extern f32 nanotech_orbit_radius_us;
extern f32 nanotech_radius_pulse_us;
extern f32 nanotech_bob_height_us;
extern f32 nanotech_bob_speed_us;
extern f32 nanotech_target_height_us;
extern f32 nanotech_arc_size_us;
extern f32 nanotech_glow_size_us[1];
extern f32 nanotech_orb_size_us;
extern s32 nanotech_glow_frames_us;
extern s32 nanotech_collect_frames_us;
extern s32 nanotech_hold_frames_us;
extern s32 nanotech_flight_frames_min_us;
extern s32 nanotech_flight_frames_max_us;
extern s32 nanotech_alt_color_us;
extern s32 nanotech_color_us;
extern u8 nanotech_orb_spin_us;
extern f32 nanotech_pulse_speeds_us[2];
extern u8 *nanotech_holder_leader_us;
extern s32 carry_platform_us;
extern s32 D_L01_001DFBC0_00301F58;
extern s32 level_current_us;
__asm__(".extern D_L01_001DC4C8, 4");
__asm__(".extern D_L01_001DC510, 4");
__asm__(".extern D_L01_001DC4C4, 4");
__asm__(".extern D_L01_001DC4C0, 4");
__asm__(".extern D_L01_001DC508, 4");
__asm__(".extern D_L01_001DC504, 4");
__asm__(".extern D_L01_001DC4A8, 4");
__asm__(".extern D_L01_001DC4AC, 4");
__asm__(".extern D_L01_001DC50C, 4");
__asm__(".extern D_L01_001DC4F0, 4");
__asm__(".extern D_L01_001DC4F4, 4");
__asm__(".extern D_L01_001DC4F8, 4");
__asm__(".extern D_L01_001DC4FC, 4");
__asm__(".extern D_L01_001DC4B4, 4");
__asm__(".extern D_L01_001DC4B0, 4");
__asm__(".extern D_L01_001DC4A4, 1");
__asm__(".extern D_L01_001DC518, 8");
__asm__(".extern D_L01_001DFCB4, 16");
__asm__(".extern D_L01_001DB02C, 16");
__asm__(".extern D_L01_001DFBC0_00301F58, 16");
__asm__(".extern D_001D545C, 4");
__asm__(".extern D_001D5469, 16");

typedef struct {
    f32 x, y, z;
} V3_302118;

typedef struct {
    u8 *w4;
    f32 x4, y8, zC;
    f32 x10, y14, z18;
    s16 h1C;
    s16 h1E;
} NanotechOrbFlight;

typedef struct {
    u8 p0[4];
    s32 w4;
    u8 b8;
    u8 p9[3];
    f32 fC;
    f32 x10, y14, z18;
    u8 p1C[4];
    NanotechOrbFlight s;
} NanotechOrbParticle;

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
    NanotechOrbParticle *ptr[8];
    s32 w50;
    s16 h54;
    u8 b56;
    u8 b57;
    u16 h58[4];
    f32 f60[4];
    u8 p70[0x10];
    s32 w80;
    s32 w84;
    s32 w88;
    s32 w8C;
} NanotechHolderVars;

extern u8 hero_us[];
extern u8 hero_gravity_down_us[];
extern u8 mirror_mode_enabled_us[8];
extern f32 nanotech_level_health_scales_us[];
extern s32 nanotech_amount_pick(s32);
extern void draw_callback2_add(void *, void *);
extern void func_L01_00477C20(s32);
extern void nanotech_holder_draw(u8 *);
extern u8 player_bolts_us[];
extern u8 hero_has_nanopak_us[];
extern u8 story_flags_us[];
extern u8 camera_transform_us[];
extern vu0_v4 D_L01_0026ED10_00301F58[];
extern vu0_v4 D_L01_0026ED90_00301F58[];

extern void func_00388830(void *, void *, f32);
extern void func_00388BD0(void *, void *);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern void func_003BFD10(void *, void *, void *, f32);
extern s32 crate_is_deactivated(void *);
extern void nanotech_holder_fall(u8 *);
extern f32 func_00388978(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003887C8(void *, void *);
extern f32 func_00388800(void *, void *);
extern s32 nanotech_hero_line_clear(u8 *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern s32 func_003894E8(void *, f32);
extern void func_L01_00301E88(void);
extern void nanotech_orb_position(u8 *, void *, s32);
extern u8 *particle_spawn_follow_sparkle(void *, s32, s32, s32);
extern void moby_carry_delta(u8 *, u8 *, u8 *, void *);
extern s32 func_003883C8(void *);
extern void func_003C7CE0(void *);
extern s32 nanotech_collect_glows(u8 *);
extern void nanotech_sparkle_spawn(u8 *);
extern void class_sound_play(s32, s32, void *, s32);
extern void func_003DF7C0(s32);
extern void func_003BD360(u8 *);
extern s32 level_chunk_is_current_at(void *);
extern void moby_set_state(u8 *, s32, s32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);

void func_L01_00301F58(u8 *self) {
    NanotechHolderVars *rec;
    struct { vu0_v4 a, b, c, d, e, f, g;  } L;
    u8 *w;
    u8 *w3a;
    u8 *hero5;
    u8 *o0;
    NanotechOrbFlight *sq;
    NanotechOrbFlight *sqn;
    NanotechOrbParticle **ppe;
    NanotechOrbParticle **ppc;
    NanotechOrbParticle **ppm;
    u8 *q;
    NanotechOrbParticle *p;
    s32 i0;
    s32 i3;
    s32 i4;
    s32 i5;
    s32 i6;
    s32 i7;
    s32 i8;
    s32 i9;
    s32 kind;
    f32 *sp;
    s32 ca;
    s32 cb;
    u8 *hero3b;
    s16 *hp;
    s32 lim2;
    s32 lim3;
    s32 lim4;
    u8 * tbl2;
    u8 * tbl3;
    u8 * tbl4;
    u8 * tbl6;
    u8 * hero2;
    u8 * hero4;
    s32 v2;
    s32 v3;
    s32 v4;
    f32 a;
    f32 b;
    f32 f;

    rec = *(NanotechHolderVars **)(self + 0x68);
    switch (self[0x20]) {
    case 0:
        *(u16 *)(self + 0x34) |= 0x41;
        self[0x20] = 1;
        *(s32 *)(self + 0x98) = 0;
        self[0xBC] = 0;
        o0 = *(u8 **)(self + 0xB8);
        *(vu0_q *)(self + 0x10) = *(vu0_q *)(o0 + 0x10);
        *(vu0_q *)(self + 0xF0) = *(vu0_q *)(o0 + 0xF0);
        func_00388830(&rec->v10, self + 0xE0, 0.5f);
        vec_add_ab(&rec->v10, &rec->v10, self + 0x10);
        rec->f0 = 0.0f;
        rec->h8 = 0;
        rec->f4 = func_0037E250(rec->f0, 3.14159274f);
        rec->b56 = 0;
        rec->wC = 0;
        for (i0 = 0; i0 < 4; i0++) {
            rec->f60[i0] = func_0037E1D8(255);
        }
        for (i0 = 0; i0 < 4; i0++) {
            rec->h58[i0] = nanotech_glow_frames_us;
        }
        for (i0 = 7; i0 >= 0; i0--) {
            rec->ptr[i0] = 0;
        }
        if (nanotech_holder_leader_us == 0) {
            vu0_v4 *basis;
            vu0_v4 *perpendicular;
            void *right = self + 0xC0;
            void *up = self + 0xD0;
            void *forward = self + 0xE0;

            func_00388BD0(right, self + 0xF0);
            nanotech_holder_leader_us = self;
            self[0x30] = 0xFF;
            rec->b0B = 0;

            basis = D_L01_0026ED10_00301F58;
            func_00388830(&basis[0], right, nanotech_orbit_radius_us);
            perpendicular = D_L01_0026ED90_00301F58;
            *(vu0_q *)&perpendicular[0] = *(vu0_q *)forward;
            func_00388830(&basis[1], up, nanotech_orbit_radius_us);
            *(vu0_q *)&perpendicular[1] = *(vu0_q *)right;
            func_00388830(&basis[2], forward, nanotech_orbit_radius_us);
            *(vu0_q *)&perpendicular[2] = *(vu0_q *)up;

            vec_add_ba(&basis[3], right, forward);
            func_00388830(&basis[3], &basis[3], nanotech_orbit_radius_us);
            func_00388758(&perpendicular[3], &basis[3], up);
            vec_add_ba(&basis[4], right, up);
            func_00388830(&basis[4], &basis[4], nanotech_orbit_radius_us);
            func_00388758(&perpendicular[4], &basis[4], forward);
            vec_sub_ab(&basis[5], up, forward);
            func_00388830(&basis[5], &basis[5], nanotech_orbit_radius_us);
            func_00388758(&perpendicular[5], &basis[5], right);
            {
                vec_sub_ab(&basis[6], right, forward);
                func_00388830(&basis[6], &basis[6], nanotech_orbit_radius_us);
                func_00388758(&perpendicular[6], &basis[6], up);
                vec_sub_ab(&basis[7], right, up);
                func_00388830(&basis[7], &basis[7], nanotech_orbit_radius_us);
                func_00388758(&perpendicular[7], &basis[7], forward);
            }
        }
        a = func_0037E250(0.0f, 6.28318548f);
        b = func_0037E250(-1.57079637f, 1.57079637f);
        func_0037E4B8(rec->v20, 1.0f, a, b);
        rec->f2C = rand_range_signed(0.785398006f, 1.57079637f);
        /* fall through */
    case 1:
        w = *(u8 **)(self + 0xB8);
        if ((s8)w[0x20] < 0 || crate_is_deactivated(w) != 0 || w == self) {
            self[0x20] = 2;
            rec->w50 = 0;
        } else {
            *(vu0_q *)(self + 0x10) = *(vu0_q *)(w + 0x10);
            *(vu0_q *)&rec->v10 = *(vu0_q *)(w + 0x10);
            func_003BFD10(self + 0x10, &rec->v10, &rec->v10, -0.5f);
        }
        /* fall through */
    case 2:
        if (self[0x20] == 2) {
            *(vu0_q *)&rec->v10 = *(vu0_q *)(self + 0x10);
            func_003BFD10(self + 0x10, &rec->v10, &rec->v10, -0.5f);
            nanotech_holder_fall(self);
            for (i3 = 0; i3 < 8; i3++) {
                sq = (NanotechOrbFlight *)rec->ptr[i3];
                if (sq != 0) {
                    sq = (NanotechOrbFlight *)((u8 *)sq + 0x20);
                    f = func_00388978(sq->zC);
                    sq->y8 = nanotech_radius_pulse_us * f + nanotech_orbit_radius_us;
                    sq->zC = func_00389380(sq->zC, nanotech_pulse_speeds_us[i3]);
                }
            }
        }
        hero2 = hero_us;
        tbl2 = player_bolts_us;
        lim2 = *(s32 *)(tbl2 + 8);
        if (hero2[0x25E4] == 1) lim2 = 4;
        if (self[0x20] != 1 && nanotech_holder_leader_us != 0 && *(u8 **)(nanotech_holder_leader_us + 0x68) != 0 &&
            *(s32 *)(hero2 + 0x2850) != 0 &&
            (*(s32 *)(hero2 + 0x2850) + (*(u8 **)(nanotech_holder_leader_us + 0x68))[0xB] < lim2 ||
             (*(s32 *)(hero2 + 0x2850) == *(s32 *)(tbl2 + 8) && hero_has_nanopak_us[0] != 0 &&
              story_flags_us[0xD3] < story_flags_us[0xD4]) ||
             (mirror_mode_enabled_us[1] != 0 && (hero5 = hero_us, *(s16 *)(hero5 + 0x1DC) == 0))) &&
            (rec->ptr[0] != 0 || rec->ptr[1] != 0 || rec->ptr[2] != 0 ||
             rec->ptr[3] != 0 || rec->ptr[4] != 0 || rec->ptr[5] != 0 ||
             rec->ptr[6] != 0 || rec->ptr[7] != 0) &&
            func_003887C8(self + 0x10, hero_us + 0x80) < 10.0f && nanotech_hero_line_clear(self) != 0) {
            self[0x20] = 3;
            (*(u8 **)(nanotech_holder_leader_us + 0x68))[0xB] += 1;
            w = hero_us + 0x80;
            if (mirror_mode_enabled_us[1] != 0) *(s16 *)(w + 0x15C) = 600;
            rec->h54 = nanotech_collect_frames_us;
            w += 0x260;
            func_003886E8(&L.d, w, -nanotech_target_height_us);
            vec_add_ba(&L.d, hero_us + 0x80, &L.d);
            func_003886E8(&L.a, w, -nanotech_arc_size_us);
            vec_sub_ab(&L.c, &L.d, self + 0x10);
            func_003BFD10(self + 0x10, &L.c, &L.c, 0.5f);
            func_00388758(&L.e, &L.c, &L.a);
            func_00388758(&L.a, &L.e, &L.c);
            func_00389158(&L.a, &L.a, &L.c, -1.57079637f);
            func_00388830(&L.a, &L.a, nanotech_arc_size_us);
            func_003886E8(&L.f, &L.c, 0.5f);
            for (i4 = 0; i4 < 8; i4++) {
                p = rec->ptr[i4];
                if (p != 0) {
                    f32 *d3, *d4, *s3;
                    sq = &p->s;
                    func_00389158(&L.b, &L.a, &L.c, (f32)i4 * 0.448549628f);
                    vec_add_ab(&L.g, &L.f, &L.b);
                    ca = nanotech_flight_frames_min_us;
                    cb = nanotech_flight_frames_max_us;
                    d3 = &sq->x4;
                    d4 = &sq->x10;
                    d3[0] = L.g.x;
                    d3[1] = L.g.y;
                    d3[2] = L.g.z;
                    s3 = &rec->ptr[i4]->x10;
                    d4[0] = s3[0];
                    d4[1] = s3[1];
                    d4[2] = s3[2];
                    v2 = func_0037E208(ca, cb);
                    sq->h1C = v2;
                    sq->h1E = v2;
                }
            }
        }
        rec->f0 = nanotech_bob_height_us * func_00388978(rec->f4);
        rec->f4 = func_00389380(rec->f4, nanotech_bob_speed_us);
        if (nanotech_holder_leader_us == self) func_L01_00301E88();
        *(vu0_q *)&L.a = *(vu0_q *)(self + 0x10);
        func_003BFD10(self + 0x10, &L.a, &L.a, -0.5f);
        L.a.w = 1.0f;
        if (func_003894E8(&L.a, 64.0f) >= 0) {
            draw_callback2_add(nanotech_holder_draw, self);
            kind = 40;
            if (10.0f < func_00388800(self + 0x10, camera_transform_us)) kind = 5;
            for (i5 = 0; i5 < 8; i5++) {
                nanotech_orb_position(self, &L.b, i5);
                q = particle_spawn_follow_sparkle(&L.b, kind, 2, 0);
                if (q != 0) {
                    NanotechOrbParticle *pt = (NanotechOrbParticle *)q;
                    NanotechOrbFlight *pq = &pt->s;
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
                    if (rec->b57) {
                        pt->w4 = nanotech_alt_color_us;
                    } else {
                        pt->w4 = nanotech_color_us;
                    }
                    pt->fC = nanotech_glow_size_us[0];
                }
                if (rec->ptr[i5] == 0) {
                    rec->ptr[i5] = (NanotechOrbParticle *)particle_spawn_follow_sparkle(&L.b, 0, 1, 0);
                    if (rec->ptr[i5] != 0) {
                        sqn = &rec->ptr[i5]->s;
                        sqn->zC = 0.0f;
                        sqn->y8 = nanotech_orbit_radius_us;
                        rec->ptr[i5]->fC = nanotech_orb_size_us;
                        if (rec->b57) {
                            rec->ptr[i5]->w4 = nanotech_alt_color_us;
                        } else {
                            rec->ptr[i5]->w4 = nanotech_color_us;
                        }
                    }
                } else {
                    *(vu0_q *)&rec->ptr[i5]->x10 = *(vu0_q *)&L.b;
                    rec->ptr[i5]->b8 += nanotech_orb_spin_us;
                }
            }
        } else if (carry_platform_us != 0 || rec->wC != 0) {
            ppe = rec->ptr;
            for (i6 = 7; i6 >= 0; i6--, ppe++) {
                if (*ppe != 0) *(vu0_q *)&(*ppe)->x10 = *(vu0_q *)(self + 0x10);
            }
        }
        break;
    case 3:
        if (nanotech_holder_leader_us == self) func_L01_00301E88();
        if (rec->b56 != 0) {
            w3a = hero_us + 0x2E0;
            func_003886E8(self + 0x10, w3a, -nanotech_target_height_us);
            vec_add_ab(self + 0x10, w3a - 0x260, self + 0x10);
            *(f32 *)(self + 0xFC) = 0.52359879f;
            if (nanotech_collect_glows(self) != 0) {
                if (func_0037E1D8(5) == 0) nanotech_sparkle_spawn(self);
            }
        }
        hero3b = hero_us;
        tbl3 = player_bolts_us;
        lim3 = *(s32 *)(tbl3 + 8);
        if (hero3b[0x25E4] == 1) lim3 = 4;
        if (*(s32 *)(hero3b + 0x2850) == lim3 && *(s16 *)(hero3b + 0x1DC) != 0 && mirror_mode_enabled_us[1] != 0) {
            v3 = nanotech_hold_frames_us;
            if (rec->h54 < v3) {
                rec->h54 = v3;
                for (i7 = 0; i7 < 4; i7++) rec->h58[i7]++;
            }
        }
        if (func_003883C8(&rec->h54) != 0) {
            ppc = rec->ptr;
            for (i8 = 7; i8 >= 0; i8--, ppc++) {
                if (*ppc != 0) {
                    func_003C7CE0(*ppc);
                    *ppc = 0;
                }
            }
            if (nanotech_holder_leader_us == self) {
                self[0x20] = 4;
            } else {
                func_003BD360(self);
            }
        } else {
            u8 *w3b = hero_gravity_down_us;
            func_003886E8(&L.c, w3b, -nanotech_target_height_us);
            vec_add_ba(&L.c, w3b - 0x260, &L.c);
            hero4 = w3b - 0x2E0;
            ppm = rec->ptr;
            for (i9 = 7; i9 >= 0; i9--, ppm++) {
                p = *ppm;
                if (p != 0) {
                    sq = &p->s;
                    if (func_003883C8(&sq->h1E) != 0) {
                        if (rec->b56 == 0) {
                            f32 sc;
                            f32 amt;
                            tbl4 = player_bolts_us;
                            lim4 = *(s32 *)(tbl4 + 8);
                            if (hero4[0x25E4] == 1) lim4 = 4;
                            v4 = *(s32 *)(hero4 + 0x2850);
                            if (v4 != 0) {
                                s32 n;
                                s32 r;
                                s32 k;
                                if (tbl4[0x32] != 0) sc = nanotech_level_health_scales_us[level_current_us];
                                else sc = 2.0f;
                                k = nanotech_amount_pick(hero4[0x25F7] & 0xF);
                                r = 0;
                                if (k == 3) r = rec->w88;
                                else if (k == 2) r = rec->w84;
                                else if (k == 1) r = rec->w80;
                                if (r <= 0) r = rec->b57 ? 4 : 1;
                                if (player_bolts_us[0x32] == 0 || rec->w8C == 0) sc = 1.0f;
                                amt = (f32)r;
                                if (hero_has_nanopak_us[0] != 0) {
                                    tbl6 = player_bolts_us;
                                    if (*(s32 *)(hero4 + 0x2850) == *(s32 *)(tbl6 + 8)) {
                                        u8 *ir = story_flags_us;
                                        if (ir[0xD3] < ir[0xD4]) {
                                            func_L01_00477C20(0);
                                            ir[0xD3] += (s32)(amt * sc);
                                            if (ir[0xD4] < ir[0xD3]) ir[0xD3] = ir[0xD4];
                                        }
                                    }
                                }
                                n = *(s32 *)(hero4 + 0x2850) + (s32)(amt * sc);
                                if (lim4 < n) n = lim4;
                                *(s32 *)(hero4 + 0x2850) = n;
                                if (v4 != n) func_003DF7C0(360);
                            }
                            {
                                u8 *ir = *(u8 **)(nanotech_holder_leader_us + 0x68);
                                s32 d5 = ir[0xB] - 1;
                                ir[0xB] = d5;
                                if ((s32)(d5 << 24) < 0) ir[0xB] = 0;
                            }
                            if (rec->b57) {
                                class_sound_play(1, 0x20, self, 0x200);
                            } else {
                                class_sound_play(1, 0x20, self, 0x1F5);
                            }
                            rec->b56 = 1;
                        }
                        func_003C7CE0(p);
                        *ppm = 0;
                    } else {
                        NanotechOrbParticle *n2;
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
                        n2 = (NanotechOrbParticle *)particle_spawn_follow_sparkle(&L.f, 20, 0, 0);
                        if (n2 != 0) {
                            n2->w4 = rec->b57 ? nanotech_alt_color_us : nanotech_color_us;
                            n2->fC = nanotech_glow_size_us[0];
                        }
                        vec_add_ba(&L.e, &p->x10, &L.e);
                        func_003886E8(&L.e, &L.e, 0.5f);
                        L.f.x = rand_range_signed(0.0f, 0.00999999978f) + L.e.x;
                        L.f.y = rand_range_signed(0.0f, 0.00999999978f) + L.e.y;
                        L.f.z = rand_range_signed(0.0f, 0.00999999978f) + L.e.z;
                        n2 = (NanotechOrbParticle *)particle_spawn_follow_sparkle(&L.f, 20, 0, 0);
                        if (n2 != 0) {
                            n2->w4 = rec->b57 ? nanotech_alt_color_us : nanotech_color_us;
                            n2->fC = nanotech_glow_size_us[0];
                        }
                    }
                }
            }
        }
        break;
    case 4:
        if (nanotech_holder_leader_us == self) func_L01_00301E88();
        break;
    case 5:
        if ((D_L01_001DFBC0_00301F58 & 1) != 0 && level_chunk_is_current_at(self + 0x10) != 0) moby_set_state(self, 2, -1);
        break;
    }
}
/* localdecomp:end func_L01_00301F58 */
