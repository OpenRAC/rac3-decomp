#include "common.h"
#include "vu0.h"

typedef void (*fn_3A2780)(u8 *);

/* localdecomp:start func_L01_0039E1B0 */
extern f32 D_L01_001DE128;
extern f32 D_L01_001DE170;
extern f32 D_L01_001DE124;
extern f32 D_L01_001DE120;
extern f32 D_L01_001DE168;
extern f32 D_L01_001DE164;
extern f32 D_L01_001DE108;
extern f32 D_L01_001DE10C;
extern s32 D_L01_001DE16C;
extern s32 D_L01_001DE150;
extern s32 D_L01_001DE154;
extern s32 D_L01_001DE158;
extern s32 D_L01_001DE15C;
extern s32 D_L01_001DE114;
extern s32 D_L01_001DE110;
extern u8 D_L01_001DE104;
extern f32 D_L01_001DE178[2];
extern f32 D_L01_001D67DC;
extern u8 *D_L01_001E20E0;
extern s32 D_L01_001DAFEC;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DE128, 4");
__asm__(".extern D_L01_001DE170, 4");
__asm__(".extern D_L01_001DE124, 4");
__asm__(".extern D_L01_001DE120, 4");
__asm__(".extern D_L01_001DE168, 4");
__asm__(".extern D_L01_001DE164, 4");
__asm__(".extern D_L01_001DE108, 4");
__asm__(".extern D_L01_001DE10C, 4");
__asm__(".extern D_L01_001DE16C, 4");
__asm__(".extern D_L01_001DE150, 4");
__asm__(".extern D_L01_001DE154, 4");
__asm__(".extern D_L01_001DE158, 4");
__asm__(".extern D_L01_001DE15C, 4");
__asm__(".extern D_L01_001DE114, 4");
__asm__(".extern D_L01_001DE110, 4");
__asm__(".extern D_L01_001DE104, 1");
__asm__(".extern D_L01_001DE178, 8");
__asm__(".extern D_L01_001E20E0, 16");
__asm__(".extern D_L01_001DAFEC, 16");
__asm__(".extern D_L01_001DFB40, 16");
__asm__(".extern D_001D5469, 16");

typedef struct {
    u8 *w4;
    f32 x4, y8, zC;
    f32 x10, y14, z18;
    s16 h1C;
    s16 h1E;
} Sub_39E1B0;

typedef struct {
    u8 p0[4];
    s32 w4;
    u8 b8;
    u8 p9[3];
    f32 fC;
    f32 x10, y14, z18;
    u8 p1C[4];
    Sub_39E1B0 s;
} Pt_39E1B0;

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
    Pt_39E1B0 *ptr[3];
    f32 f3C;
    s32 w40;
    s16 h44;
    u8 b46;
    u8 b47;
    u16 h48[4];
    f32 f50[4];
    u8 p60[0x10];
    s32 w70;
} Rec_39E1B0;

extern u8 D_001A4BE0[];
extern u8 D_001A4EC0[];
extern u8 D_001D5469[8];
extern u8 D_00142660[];
extern u8 D_L01_001E2A40[];
/* the strand basis, declared as small data like func_L40_003DA9A0's D_L40_00249650 (address rebuilt per copy) */
extern vu0_v4 D_L01_001E2080[6] __attribute__((section(".sdata")));

/* Update of a nanotech health pickup, probably the orbs from a health crate: animates its
   particle strands, and once the source moby is gone and the hero can use them, flies them to
   the hero and adds health as each arrives. The strand count is in the pvars, and one pickup at
   a time (D_L01_001E20E0) tracks how many are in flight. */
void func_L01_0039E1B0(u8 *moby) {
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038D308(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_00382760(void *, f32, f32, f32);
    extern void func_003C5278(void *, void *, void *, f32);
    extern s32 func_L01_0033D178(void *);
    extern void func_L01_0039D938(u8 *);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_0038CF38(void *, void *);
    extern s32 func_L01_0039E158(u8 *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038D890(void *, void *, void *, f32);
    extern s32 func_0038DC20(void *, f32);
    extern void func_L01_0039E0C8(u8 *);
    extern void func_L01_0039E018(u8 *, f32 *, s32);
    extern u8 *func_L01_0046CA28(void *, s32, s32, s32);
    extern void func_L01_0044C870(u8 *, u8 *, u8 *, void *);
    extern s32 func_0038CB00(void *);
    extern s32 func_0038CAD0(void *);
    extern void func_003CD250(void *);
    extern s32 func_L01_0039DCB8(u8 *);
    extern void func_L01_0039DB90(u8 *);
    extern void func_L01_004AAC98(s32, s32, void *, s32);
    extern void func_003E4D10(s32);
    extern void func_003C2880(u8 *);
    extern s32 func_L01_0044C108(void *);
    extern void func_L01_004450F0(u8 *, s32, s32);
    extern f32 func_L01_004451D0(f32, f32, f32, f32, f32);
    Rec_39E1B0 *pvars;
    struct { vu0_v4 a, b, c, d, e, f, g; } L;
    u8 *w;
    u8 *source_init;
    Sub_39E1B0 *flight;
    Pt_39E1B0 *particle;
    u8 *spark;
    s32 i0, i2b, i3, i4, i5, i6, i7, i8, i9;
    u8 *source_follow;
    u8 *hero, *hero_full, *hero_heal;
    u8 *tbl2, *tbl3, *tbl4;
    s32 max_health, full_health, health_cap;
    s32 flight_ticks, boost_ticks, health;
    s32 particle_type;
    f32 *sp;
    s32 ticks_min;
    s32 ticks_max;
    f32 yaw;
    f32 pitch;
    f32 f;

    pvars = *(Rec_39E1B0 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x41;
        moby[0x20] = 1;
        *(s32 *)(moby + 0x98) = 0;
        moby[0xBC] = 0;
        source_init = *(u8 **)(moby + 0xB8);
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)(source_init + 0x10);
        *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(source_init + 0xF0);
        func_0038CF68(&pvars->v10, moby + 0xE0, 0.5f);
        vec_add_ab(&pvars->v10, &pvars->v10, moby + 0x10);
        pvars->f0 = 0.0f;
        pvars->h8 = 0;
        pvars->f4 = func_003824E0(pvars->f0, 3.14159274f);
        pvars->b46 = 0;
        pvars->wC = 0;
        for (i0 = 0; i0 < 4; i0++) {
            pvars->f50[i0] = func_00382468(255);
        }
        for (i0 = 0; i0 < 4; i0++) {
            pvars->h48[i0] = (D_L01_001DE16C * 5 + 2) / 6;
        }
        for (i0 = 0; i0 < pvars->b0A; i0++) {
            pvars->ptr[i0] = 0;
        }
        if (D_L01_001E20E0 == 0) {
            void *right = moby + 0xC0;
            func_0038D308(right, moby + 0xF0);
            D_L01_001E20E0 = moby;
            moby[0x30] = 0xFF;
            pvars->b0B = 0;
            func_0038CF68(&D_L01_001E2080[0], right, D_L01_001DE128);
            D_L01_001E2080[3] = *(vu0_v4 *)(moby + 0xE0);
            func_0038CF68(&D_L01_001E2080[1], moby + 0xD0, D_L01_001DE128);
            D_L01_001E2080[4] = *(vu0_v4 *)right;
            func_0038CF68(&D_L01_001E2080[2], moby + 0xE0, D_L01_001DE128);
            D_L01_001E2080[5] = *(vu0_v4 *)(moby + 0xD0);
        }
        yaw = func_003824E0(0.0f, 6.28318548f);
        pitch = func_003824E0(-1.57079637f, 1.57079637f);
        func_00382760(pvars->v20, 1.0f, yaw, pitch);
        pvars->f2C = func_L01_00443A18(0.785398006f, 1.57079637f);
        /* fall through */
    case 1:
        source_follow = *(u8 **)(moby + 0xB8);
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)(source_follow + 0x10);
        *(vu0_q *)&pvars->v10 = *(vu0_q *)(source_follow + 0x10);
        func_003C5278(moby + 0x10, &pvars->v10, &pvars->v10, -0.5f);
        w = *(u8 **)(moby + 0xB8);
        if ((s8)w[0x20] < 0 || func_L01_0033D178(w) != 0 || w == moby) {
            moby[0x20] = 2;
            pvars->w40 = 0;
        }
        /* fall through */
    case 2:
        if (moby[0x20] == 2) {
            *(vu0_q *)&pvars->v10 = *(vu0_q *)(moby + 0x10);
            func_003C5278(moby + 0x10, &pvars->v10, &pvars->v10, -0.5f);
            func_L01_0039D938(moby);
            for (i3 = 0; i3 < pvars->b0A; i3++) {
                flight = (Sub_39E1B0 *)pvars->ptr[i3];
                if (flight != 0) {
                    flight = (Sub_39E1B0 *)((u8 *)flight + 0x20);
                    f = func_0038D0B0(flight->zC);
                    flight->y8 = D_L01_001DE170 * f + D_L01_001DE128;
                    flight->zC = func_0038DAB8(flight->zC, D_L01_001DE178[i3]);
                }
            }
        }
        tbl2 = D_00142660;
        hero = D_001A4BE0;
        max_health = *(s32 *)(tbl2 + 8);
        if (hero[0x25E4] == 1) max_health = 4;
        if (moby[0x20] != 1 && D_L01_001E20E0 != 0 && *(u8 **)(D_L01_001E20E0 + 0x68) != 0 &&
            *(s32 *)(hero + 0x2850) != 0 &&
            (*(s32 *)(hero + 0x2850) + (*(u8 **)(D_L01_001E20E0 + 0x68))[0xB] < max_health ||
             (D_001D5469[1] != 0 && *(s16 *)(hero + 0x1DC) == 0)) &&
            (pvars->ptr[0] != 0 || pvars->ptr[1] != 0 || pvars->ptr[2] != 0) &&
            func_0038CF00(moby + 0x10, D_001A4BE0 + 0x80) < 10.0f && func_L01_0039E158(moby) != 0) {
            moby[0x20] = 3;
            (*(u8 **)(D_L01_001E20E0 + 0x68))[0xB] += 1;
            w = D_001A4BE0 + 0x80;
            if (D_001D5469[1] != 0) *(s16 *)(w + 0x15C) = 500;
            pvars->h44 = (D_L01_001DE150 * 5 + 2) / 6;
            w += 0x260;
            func_0038CE20(&L.d, w, -D_L01_001DE168);
            vec_add_ba(&L.d, D_001A4BE0 + 0x80, &L.d);
            func_0038CE20(&L.a, w, -D_L01_001DE164);
            vec_sub_ab(&L.c, &L.d, moby + 0x10);
            func_003C5278(moby + 0x10, &L.c, &L.c, 0.5f);
            func_0038CE90(&L.e, &L.c, &L.a);
            func_0038CE90(&L.a, &L.e, &L.c);
            func_0038D890(&L.a, &L.a, &L.c, -1.57079637f);
            func_0038CF68(&L.a, &L.a, D_L01_001DE164);
            func_0038CE20(&L.f, &L.c, 0.5f);
            for (i4 = 0; i4 < pvars->b0A; i4++) {
                particle = pvars->ptr[i4];
                if (particle != 0) {
                    f32 *d3, *d4, *s3;
                    flight = &particle->s;
                    func_0038D890(&L.b, &L.a, &L.c, (f32)i4 * 0.448549628f);
                    vec_add_ab(&L.g, &L.f, &L.b);
                    ticks_min = D_L01_001DE158;
                    ticks_max = D_L01_001DE15C;
                    d3 = &flight->x4;
                    d4 = &flight->x10;
                    d3[0] = L.g.x;
                    d3[1] = L.g.y;
                    d3[2] = L.g.z;
                    s3 = &pvars->ptr[i4]->x10;
                    d4[0] = s3[0];
                    d4[1] = s3[1];
                    d4[2] = s3[2];
                    flight_ticks = (func_00382498(ticks_min, ticks_max) * 5 + 2) / 6;
                    flight->h1C = flight_ticks;
                    flight->h1E = flight_ticks;
                }
            }
        }
        pvars->f0 = D_L01_001DE124 * func_0038D0B0(pvars->f4);
        pvars->f4 = func_0038DAB8(pvars->f4, D_L01_001DE120);
        if (D_L01_001E20E0 == moby) func_L01_0039E0C8(moby);
        *(vu0_q *)&L.a = *(vu0_q *)(moby + 0x10);
        func_003C5278(moby + 0x10, &L.a, &L.a, -0.5f);
        L.a.w = 1.0f;
        if (func_0038DC20(&L.a, 64.0f) >= 0) {
            particle_type = 0x21;
            if (10.0f < func_0038CF38(moby + 0x10, D_L01_001E2A40)) particle_type = 4;
            for (i5 = 0; i5 < pvars->b0A; i5++) {
                func_L01_0039E018(moby, (f32 *)&L.b, i5);
                spark = func_L01_0046CA28(&L.b, particle_type, 2, 0);
                if (spark != 0) {
                    Pt_39E1B0 *pt = (Pt_39E1B0 *)spark;
                    Sub_39E1B0 *pq = &pt->s;
                    *(vu0_q *)&L.c = *(vu0_q *)(moby + 0x10);
                    qzero(&L.d);
                    if (moby[0x20] == 1) {
                        func_L01_0044C870(moby, *(u8 **)(moby + 0xB8), moby + 0x10, &L.d);
                    } else if (pvars->wC != 0) {
                        func_L01_0044C870(moby, (u8 *)pvars->wC, moby + 0x10, &L.d);
                        vec_sub_ab(&L.c, &L.c, &L.d);
                    }
                    vec_add_ab(&L.b, &L.b, &L.d);
                    pq->x10 = pt->x10 - L.c.x;
                    pq->y14 = pt->y14 - L.c.y;
                    pq->z18 = pt->z18 - L.c.z;
                    if (moby[0x20] == 2) {
                        *(u8 **)&pq->x4 = moby;
                    } else {
                        *(u8 **)&pq->x4 = *(u8 **)(moby + 0xB8);
                    }
                    if (pvars->b47) {
                        pt->w4 = D_L01_001DE114;
                    } else {
                        pt->w4 = D_L01_001DE110;
                    }
                    pt->fC = D_L01_001DE108;
                }
                if (pvars->ptr[i5] == 0) {
                    pvars->ptr[i5] = (Pt_39E1B0 *)func_L01_0046CA28(&L.b, 0, 1, 0);
                    if (pvars->ptr[i5] != 0) {
                        Sub_39E1B0 *sqn = &pvars->ptr[i5]->s;
                        sqn->zC = 0.0f;
                        sqn->y8 = D_L01_001DE128;
                        pvars->ptr[i5]->fC = D_L01_001DE10C;
                        if (pvars->b47) {
                            pvars->ptr[i5]->w4 = D_L01_001DE114;
                        } else {
                            pvars->ptr[i5]->w4 = D_L01_001DE110;
                        }
                    }
                } else {
                    *(vu0_q *)&pvars->ptr[i5]->x10 = *(vu0_q *)&L.b;
                    pvars->ptr[i5]->b8 += D_L01_001DE104;
                }
            }
        } else if (D_L01_001DAFEC != 0 || pvars->wC != 0) {
            for (i6 = 0; i6 < pvars->b0A; i6++) {
                if (pvars->ptr[i6] != 0) *(vu0_q *)&pvars->ptr[i6]->x10 = *(vu0_q *)(moby + 0x10);
            }
        }
        if (func_0038CAD0(&pvars->w70) != 0) {
            for (i2b = 0; i2b < pvars->b0A; i2b++) {
                if (pvars->ptr[i2b] != 0) {
                    func_003CD250(pvars->ptr[i2b]);
                    pvars->ptr[i2b] = 0;
                }
            }
            if (D_L01_001E20E0 == moby) {
                moby[0x20] = 4;
            } else {
                func_003C2880(moby);
            }
        }
        break;
    case 3:
        if (D_L01_001E20E0 == moby) func_L01_0039E0C8(moby);
        if (pvars->b46 != 0) {
            u8 *w3a = D_001A4EC0;
            func_0038CE20(moby + 0x10, w3a, -D_L01_001DE168);
            vec_add_ab(moby + 0x10, w3a - 0x260, moby + 0x10);
            *(f32 *)(moby + 0xFC) = 0.52359879f;
            if (func_L01_0039DCB8(moby) != 0) {
                if (func_00382468(5) == 0) func_L01_0039DB90(moby);
            }
        }
        hero_full = D_001A4BE0;
        tbl3 = D_00142660;
        full_health = *(s32 *)(tbl3 + 8);
        if (hero_full[0x25E4] == 1) full_health = 4;
        if (*(s32 *)(hero_full + 0x2850) == full_health && *(s16 *)(hero_full + 0x1DC) != 0 && D_001D5469[1] != 0) {
            boost_ticks = (D_L01_001DE154 * 5 + 2) / 6;
            if (pvars->h44 < boost_ticks) {
                pvars->h44 = boost_ticks;
                for (i7 = 0; i7 < 4; i7++) pvars->h48[i7]++;
            }
        }
        if (func_0038CB00(&pvars->h44) != 0) {
            for (i8 = 0; i8 < pvars->b0A; i8++) {
                if (pvars->ptr[i8] != 0) {
                    func_003CD250(pvars->ptr[i8]);
                    pvars->ptr[i8] = 0;
                }
            }
            if (D_L01_001E20E0 == moby) {
                moby[0x20] = 4;
            } else {
                func_003C2880(moby);
            }
        } else {
            u8 *w3b = D_001A4EC0;
            func_0038CE20(&L.c, w3b, -D_L01_001DE168);
            vec_add_ab(&L.c, w3b - 0x260, &L.c);
            for (i9 = 0; i9 < pvars->b0A; i9++) {
                particle = pvars->ptr[i9];
                if (particle != 0) {
                    flight = &particle->s;
                    if (func_0038CB00(&flight->h1E) != 0) {
                        if (pvars->b46 == 0) {
                            s32 new_health;
                            hero_heal = D_001A4BE0;
                            tbl4 = D_00142660;
                            health_cap = *(s32 *)(tbl4 + 8);
                            if (hero_heal[0x25E4] == 1) health_cap = 4;
                            health = *(s32 *)(hero_heal + 0x2850);
                            if (health != 0) {
                                new_health = health + (s32)pvars->f3C;
                                if (health_cap < new_health) new_health = health_cap;
                                *(s32 *)(hero_heal + 0x2850) = new_health;
                                D_L01_001D67DC += pvars->f3C;
                                if (health != new_health) func_003E4D10(300);
                            }
                            {
                                u8 *leader_pvars = *(u8 **)(D_L01_001E20E0 + 0x68);
                                s32 in_flight = leader_pvars[0xB] - 1;
                                leader_pvars[0xB] = in_flight;
                                if ((s32)(in_flight << 24) < 0) leader_pvars[0xB] = 0;
                            }
                            if (pvars->b47) {
                                func_L01_004AAC98(1, 0x20, moby, 0x200);
                            } else {
                                func_L01_004AAC98(1, 0x20, moby, 0x1F5);
                            }
                            pvars->b46 = 1;
                        }
                        func_003CD250(particle);
                        pvars->ptr[i9] = 0;
                    } else {
                        Pt_39E1B0 *trail;
                        *(vu0_q *)&L.e = *(vu0_q *)&particle->x10;
                        f = 1.0f - (f32)flight->h1E / (f32)flight->h1C;
                        sp = &particle->s.x10;
                        L.b.x = sp[0];
                        L.b.y = sp[1];
                        L.b.z = sp[2];
                        L.b.w = 0.0f;
                        L.a.x = L.b.x - flight->x4;
                        L.a.y = L.b.y - flight->y8;
                        L.a.z = L.b.z - flight->zC;
                        L.d.x = L.c.x - flight->x4;
                        L.d.y = L.c.y - flight->y8;
                        L.d.z = L.c.z - flight->zC;
                        particle->x10 = func_L01_004451D0(L.a.x, L.b.x, L.c.x, L.d.x, f);
                        particle->y14 = func_L01_004451D0(L.a.y, L.b.y, L.c.y, L.d.y, f);
                        particle->z18 = func_L01_004451D0(L.a.z, L.b.z, L.c.z, L.d.z, f);
                        L.f.x = func_L01_00443A18(0.0f, 0.00999999978f) + particle->x10;
                        L.f.y = func_L01_00443A18(0.0f, 0.00999999978f) + particle->y14;
                        L.f.z = func_L01_00443A18(0.0f, 0.00999999978f) + particle->z18;
                        trail = (Pt_39E1B0 *)func_L01_0046CA28(&L.f, 0x11, 0, 0);
                        if (trail != 0) {
                            if (pvars->b47) trail->w4 = D_L01_001DE114;
                            else trail->w4 = D_L01_001DE110;
                            trail->fC = D_L01_001DE108;
                        }
                        vec_add_ba(&L.e, &particle->x10, &L.e);
                        func_0038CE20(&L.e, &L.e, 0.5f);
                        L.f.x = func_L01_00443A18(0.0f, 0.00999999978f) + L.e.x;
                        L.f.y = func_L01_00443A18(0.0f, 0.00999999978f) + L.e.y;
                        L.f.z = func_L01_00443A18(0.0f, 0.00999999978f) + L.e.z;
                        trail = (Pt_39E1B0 *)func_L01_0046CA28(&L.f, 0x11, 0, 0);
                        if (trail != 0) {
                            if (pvars->b47) trail->w4 = D_L01_001DE114;
                            else trail->w4 = D_L01_001DE110;
                            trail->fC = D_L01_001DE108;
                        }
                    }
                }
            }
        }
        break;
    case 4:
        if (D_L01_001E20E0 == moby) func_L01_0039E0C8(moby);
        break;
    case 5:
        if ((D_L01_001DFB40 & 1) != 0 && func_L01_0044C108(moby + 0x10) != 0) func_L01_004450F0(moby, 2, -1);
        break;
    }
}
/* localdecomp:end func_L01_0039E1B0 */

LINKER_REMNANT("asm/levels", func_L01_0039F0F0);

/* localdecomp:start func_L01_0039F0F8 */
extern s32 D_L01_001DAFEC_0039F0F8;
extern u8 D_001A4BE0[];
extern u8 D_L01_001EAA00_0039F0F8[];
extern s32 D_L01_001D673C_0039F0F8_b;
extern s32 D_L01_001D6740_0039F0F8_b;
extern s32 D_L01_001D673C_0039F0F8;
extern s32 D_L01_001D6740_0039F0F8;
__asm__(".extern D_L01_001D673C_0039F0F8, 4");
__asm__(".extern D_L01_001DAFEC_0039F0F8, 16");
__asm__(".extern D_L01_001D673C_0039F0F8_b, 16");
__asm__(".extern D_L01_001D6740_0039F0F8_b, 16");
__asm__(".extern D_L01_001D6740_0039F0F8, 4");

extern void func_0038D570(void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_L01_0044C638(u8 *, s32, void *, void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void *func_L01_00447490(u8 *, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_0039FEB0(u8 *);
extern void func_L01_004471A8(u8 *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004455E8(u8 *, f32, f32, void *, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003A52A0(s32, s32, u8 *);
extern void func_L01_003A0528(u8 *);
extern s32 func_L01_00445728(u8 *, void *, void *, f32, f32, f32, f32, s32);
extern u8 *func_L01_00450010(void *, s32, f32, f32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003C3DA0(void *, void *, f32, s32, s32);
extern s32 func_003D5630(void);
extern void func_L01_003D42D0(u8 *);
extern void func_L01_00451290(u8 *, void *, s32);
extern s32 func_003D3CB0(void *, void *, s32, u8 *, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);

/* Per-frame update of a Qwack-O-Ray V4 duck: it idles with random calls and animations, wanders,
   searches for an enemy and runs at it laying eggs, and explodes when it is hit or its path is
   blocked. The state byte (+0x20) selects the behavior. */
void func_L01_0039F0F8(u8 *moby) {
    struct { vu0_v4 a, b, c, d, e, g; } L;
    u8 *hero;
    u8 *target;
    f32 target_yaw;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 angle;
    f32 f;
    s32 material;
    void *hit;

    if (moby[0x20] != 0 && D_L01_001DAFEC_0039F0F8 != 0) {
        func_0038D570(&L.c, moby + 0xC0);
        func_003C48A8(&L.c, &L.a);
        func_L01_0044C638(moby, D_L01_001DAFEC_0039F0F8, moby + 0x10, &L.a, moby + 0x10, &L.b);
        func_0038D308(moby + 0xC0, &L.b);
        *(vu0_q *)(moby + 0xF0) = *(vu0_q *)&L.b;
    }
    hit = func_L01_00447490(moby, 0x8010000, 0);
    if ((func_0038CAD0(pvars + 0xA8) && D_L01_001D673C_0039F0F8) || hit != 0) {
        func_L01_0039FEB0(moby);
    }
    func_L01_004471A8(moby, 0.400000006f);
    hero = D_001A4BE0;
    *(s32 *)(pvars + 0x98) += 1;
    angle = func_0038D160(*(f32 *)(moby + 0x10) - *(f32 *)(hero + 0x80),
                        *(f32 *)(moby + 0x14) - *(f32 *)(hero + 0x84));
    switch (moby[0x20]) {
    case 1:
        if (moby[0x60] & 2) {
            angle = func_003824E0(0.0f, 100.0f);
            if (0.0f <= angle && angle < 10.0f) func_003C3A10(moby, 0, 0, 8);
            if (10.0f <= angle && angle < 20.0f) func_003C3A10(moby, 1, 0, 8);
            if (20.0f <= angle && angle < 40.0f) func_003C3A10(moby, 2, 0, 8);
            if (40.0f <= angle && angle < 100.0f && D_L01_001D6740_0039F0F8 == 0 && D_L01_001D673C_0039F0F8_b == 0) {
                *(vu0_q *)&L.c = *(vu0_q *)(moby + 0x10);
                target = func_L01_00450010(&L.c, 0, 1.57079637f, 999.0f, -1.0f, -1.0f);
                *(u8 **)(pvars + 0x9C) = target;
                if (target != 0) {
                    func_L01_004450F0(moby, 8, -1);
                    func_003C3A10(moby, 4, 0, 1);
                    *(f32 *)(moby + 0x48) = 1.0f;
                }
            }
        }
        if (func_0038CF38(moby + 0x10, D_001A4BE0 + 0x80) < 2.0f && D_L01_001D6740_0039F0F8 == 0 && D_L01_001D673C_0039F0F8 == 0) {
            func_L01_004450F0(moby, 2, -1);
            func_003C3A10(moby, 4, 0, 1);
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        if (func_0038CAD0(pvars + 0x90)) {
            if (D_L01_001D6740_0039F0F8 != 0) return;
            if (D_L01_001D673C_0039F0F8_b == 0) {
                if (func_00382468(2)) {
                    func_L01_004450F0(moby, 5, -1);
                    *(s32 *)(pvars + 0x90) = (func_00382498(400, 600) * 5 + 2) / 6;
                    func_003C3A10(moby, 3, 0, 8);
                } else {
                    func_L01_004450F0(moby, 6, -1);
                    *(s32 *)(pvars + 0x90) = (func_00382498(180, 360) * 5 + 2) / 6;
                    func_003C3A10(moby, 4, 0, 8);
                }
            }
        }
        break;
    case 8:
        target = *(u8 **)(pvars + 0x9C);
        target_yaw = func_0038D160(*(f32 *)(target + 0x10) - *(f32 *)(moby + 0x10), *(f32 *)(target + 0x14) - *(f32 *)(moby + 0x14));
        func_L01_004455E8(moby, target_yaw, 0.00031415929f, pvars + 0x78, 0.000628318579f, 0.0209439527f);
        func_0038CF68(&L.b, moby + 0xC0, 0.0500000045f);
        vec_add_ba(&L.a, moby + 0x10, &L.b);
        if (func_0038CAD0(pvars + 0xA0)) {
            func_003A52A0(0, 0, moby);
            func_L01_003A0528(moby);
        }
        if (!func_L01_00445728(moby, moby + 0x10, &L.a, 0.5f, 0.6f, 0.25f, 0.52359879f, 0))
            func_L01_0039FEB0(moby);
        break;
    case 6:
        if (moby[0x60] & 2) func_003C3A10(moby, 4, 0, 8);
        if (func_0038CAD0(pvars + 0x90)) {
            func_L01_004450F0(moby, 1, -1);
            *(s32 *)(pvars + 0x90) = (func_00382498(120, 600) * 5 + 2) / 6;
            func_003C3A10(moby, func_00382468(2), 0, 8);
        }
        break;
    case 5:
        if (moby[0x60] & 2) func_003C3A10(moby, 3, 0, 2);
        if (func_0038CF38(moby + 0x10, D_001A4BE0 + 0x80) < 2.0f) {
            func_L01_004450F0(moby, 2, -1);
            func_003C3A10(moby, 4, 0, 1);
        }
        if (func_0038CAD0(pvars + 0x90)) {
            func_L01_004450F0(moby, 1, -1);
            *(s32 *)(pvars + 0x90) = (func_00382498(400, 600) * 5 + 2) / 6;
        }
        f = func_003824E0(-30.0f, 30.0f);
        func_L01_004455E8(moby, func_0038DAB8(*(f32 *)(moby + 0xF8), f * 0.0174532924f), 0.000209439531f, pvars + 0x78, 0.000628318579f, 0.0157079641f);
        func_0038CF68(&L.b, moby + 0xC0, 0.00500000035f);
        vec_add_ba(&L.a, moby + 0x10, &L.b);
        if (!func_L01_00445728(moby, moby + 0x10, &L.a, 0.1f, 0.5f, 0.25f, 0.52359879f, 0)) {
            f = func_003824E0(20.0f, 135.0f);
            func_L01_004455E8(moby, func_0038DAB8(*(f32 *)(moby + 0xF8), f * 0.0174532924f), 6.98131698e-05f, pvars + 0x78, 0.000628318579f, 0.0157079641f);
        }
        break;
    case 2:
        *(vu0_q *)&L.c = *(vu0_q *)(moby + 0x10);
        target = func_L01_00450010(&L.c, 0, 1.57079637f, 999.0f, -1.0f, -1.0f);
        *(u8 **)(pvars + 0x9C) = target;
        if (target != 0) {
            target_yaw = func_0038D160(*(f32 *)(target + 0x10) - *(f32 *)(moby + 0x10), *(f32 *)(target + 0x14) - *(f32 *)(moby + 0x14));
            func_L01_004455E8(moby, target_yaw, 0.00031415929f, pvars + 0x78, 0.000628318579f, 0.0209439527f);
            func_0038CF68(&L.b, moby + 0xC0, 0.0500000045f);
            vec_add_ba(&L.a, moby + 0x10, &L.b);
        }
        if (!func_L01_00445728(moby, moby + 0x10, &L.a, 0.5f, 0.6f, 0.25f, 0.52359879f, 0)) {
            func_L01_0039FEB0(moby);
        } else if (func_0038DBA0(angle, *(f32 *)(moby + 0xF8)) > 0.52359879f) {
            func_L01_004455E8(moby, angle, 0.000558505359f, pvars + 0x78, 0.000628318579f, 0.0157079641f);
        }
        break;
    case 10:
        func_003C3DA0(moby + 0x10, moby + 0x10, 0.5f, 0, 0);
        material = func_003D5630();
        if (material > 0 && material != 10 && material != 7 && D_L01_001D6740_0039F0F8 == 0) {
            func_L01_003D42D0(moby);
            return;
        }
    case 0:
        func_L01_004450F0(moby, 1, -1);
        break;
    case 4:
        func_L01_00451290(moby, &L.c, 0);
        func_0038CF68(&L.c, &L.c, 4.0f);
        vec_add_ba(&L.d, moby + 0x10, &L.c);
        func_0038CF68(&L.c, &L.c, -1.0f);
        vec_add_ba(&L.e, moby + 0x10, &L.c);
        if (func_003D3CB0(&L.e, &L.d, 0, moby, 0)) {
            u8 *hero_data = D_001A4BE0;
            u8 *ground_hit = D_L01_001EAA00_0039F0F8;
            if (*(s32 *)(ground_hit + 0x18) != *(s32 *)(hero_data + 0x25C0)) {
                *(vu0_q *)(moby + 0x10) = *(vu0_q *)(ground_hit + 0x20);
            }
        }
        material = func_003D5630();
        if (material > 0 && material != 10 && material != 7 && D_L01_001D6740_0039F0F8 == 0) {
            func_L01_0039FEB0(moby);
            return;
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    }
    if (D_L01_001D6740_0039F0F8_b == 0 && D_L01_001D673C_0039F0F8_b == 0) {
        *(vu0_q *)&L.c = *(vu0_q *)(moby + 0x10);
        *(f32 *)((u8 *)&L.c + 8) += 0.5f;
        *(f32 *)(moby + 0x18) = func_003C3D30(&L.c, 0, 0, 0.5f);
        material = func_003D5630();
        if (material > 0 && material != 10 && material != 7 && D_L01_001D6740_0039F0F8 == 0) func_L01_0039FEB0(moby);
    }
}
/* localdecomp:end func_L01_0039F0F8 */

/* localdecomp:start func_L01_0039FBD0 */
typedef int u128_t_0039FBD0 __attribute__((mode(TI)));

typedef struct E_0039FBD0 {
    u8 b0;
    u8 b1;
    u8 pad2[0xEE];
} E_0039FBD0;

extern s32 D_L01_001D6740_0039FBD0;
__asm__(".extern D_L01_001D6740_0039FBD0, 16");
extern s32 D_L01_001D673C_0039FBD0;
__asm__(".extern D_L01_001D673C_0039FBD0, 16");
extern s32 D_L01_001D67B0_0039FBD0;
__asm__(".extern D_L01_001D67B0_0039FBD0, 16");
extern s32 D_L01_001D67B0_sda_0039FBD0 __attribute__((section(".sdata")));
extern u8 D_001425C0_0039FBD0[];
extern E_0039FBD0 D_L01_002C5600_0039FBD0[];
extern f32 D_001A4BE0_0039FBD0[];
extern s32 D_001D545C_0039FBD0;
__asm__(".extern D_001D545C_0039FBD0, 16");

extern u8 *func_003C24B0(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern void func_0038D570(void *, void *);
extern void func_003C48A8(void *, void *);
extern f32 func_0038D160(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_003D4788(void *);
extern u8 *func_00382348(void *);
extern void func_L01_00459C50(s32);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_003C2880(void *);
extern void func_003C7C38(void *);

/* Turns an enemy into a Qwack-O-Ray V4 duck: spawns the duck (class 0x189B) at the enemy's
   position, initializes it, removes the enemy and returns the duck, or 0 when no moby slot is
   free. */
u8 *func_L01_0039FBD0(u8 *enemy) {
    u8 *duck;
    u8 *pvars;
    u8 *damage_record;
    f32 matrix[16] __attribute__((aligned(16)));
    f32 f;

    duck = func_003C24B0(0x189B, 0xC0);
    if (duck != 0) {
        duck[0x30] = 0x7F;
        *(s16 *)(duck + 0x32) = 0x7F;
        duck[0x31] = 1;
        pvars = *(u8 **)(duck + 0x68);
        *(f32 *)(duck + 0x48) = func_003824E0(0.85f, 1.15f);
        *(u16 *)(duck + 0x34) |= 0x20;
        func_L01_0043B9E8(duck, 0x40, 0x10, 0x10);
        *(u128_t_0039FBD0 *)(duck + 0x10) = *(u128_t_0039FBD0 *)(enemy + 0x10);
        if (D_L01_001D6740_0039FBD0 != 0 || D_L01_001D673C_0039FBD0 != 0) {
            func_0038D570(&matrix, enemy + 0xC0);
            func_003C48A8(&matrix, duck + 0xF0);
        } else {
            qzero(duck + 0xF0);
            *(f32 *)(duck + 0xF8) = func_0038D160(*(f32 *)(duck + 0x10) - D_001A4BE0_0039FBD0[0x80 / 4], *(f32 *)(duck + 0x14) - D_001A4BE0_0039FBD0[0x84 / 4]);
        }
        duck[0x20] = 1;
        *(s16 *)(pvars + 0x76) = 0;
        *(s16 *)(pvars + 0x74) = func_00382498(100, 250);
        *(s32 *)(pvars + 0x90) = 0x1F4;
        *(s32 *)(pvars + 0x94) = 12;
        *(s32 *)(pvars + 0x7C) = 0;
        *(s32 *)(pvars + 0x98) = 0;
        if (((E_0039FBD0 *)(D_001425C0_0039FBD0[0x8F] * 0xF0 + (u32)D_L01_002C5600_0039FBD0))->b1 >= 4) {
            *(s32 *)(pvars + 0xA4) = 1;
        } else {
            *(s32 *)(pvars + 0xA4) = 0;
        }
        if (D_L01_001D673C_0039FBD0 != 0) {
            duck[0x20] = 0xA;
        } else {
            duck[0x20] = 4;
        }
        *(u8 **)pvars = pvars + 0x30;
        pvars[0x39] = 1;
        *(s32 *)(duck + 0x98) = *(s32 *)(*(u8 **)(duck + 0x24) + 0x10);
        func_L01_003D4788(duck);
        *(s32 *)(pvars + 0xA8) = (func_00382498(100, 350) * 5 + 2) / 6;
        f = 1.0f;
        if (((E_0039FBD0 *)(D_001425C0_0039FBD0[0x8F] * 0xF0 + (u32)D_L01_002C5600_0039FBD0))->b1 != 0) {
            f = 4.0f;
        }
        *(f32 *)(pvars + 0x88) = f;
        *(s32 *)(pvars + 0x80) = -1;
        damage_record = func_00382348(enemy);
        if (damage_record != 0) {
            damage_record[0x17] = 0x8F;
        }
        if (D_001D545C_0039FBD0 == 5 && *(s16 *)(enemy + 0xAA) == 0x19DB) {
            D_L01_001D67B0_sda_0039FBD0 = D_L01_001D67B0_0039FBD0 + 1;
            if (D_L01_001D67B0_sda_0039FBD0 >= 0xF) {
                func_L01_00459C50(7);
            }
        }
        if ((*(u16 *)(duck + 0x34) & 0x1000) != 0) {
            func_L01_004443E8(enemy, 0, 3);
        }
        if (damage_record != 0 && damage_record[0xE] == 1) {
            damage_record[0xE] = 2;
        } else {
            func_003C2880(enemy);
        }
        func_003C7C38(duck);
    }
    return duck;
}
/* localdecomp:end func_L01_0039FBD0 */

/* localdecomp:start func_L01_0039FEB0 */
extern s32 D_L01_001DDB8C;
extern s32 D_L01_001DAFEC;
__asm__(".extern D_L01_001DDB8C, 16");
__asm__(".extern D_L01_001DAFEC, 4");
typedef struct { u8 pad0[0x140]; f32 position[4]; } G_0039FEB0;
extern G_0039FEB0 D_L01_001E2880;
extern u8 D_001425C0[];
typedef struct { u8 pad0[0x6C]; f32 f6C; u8 pad70[0xF0 - 0x70]; } W_0039FEB0;
extern W_0039FEB0 D_L01_002C5600[];
extern u8 *D_L01_001EEA80[];
extern void func_003A52A0(s32, s32, u8 *);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004668A0(void *, void *, s32, s32, f32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_004749C8(void *, void *, s32);
extern void func_L01_003D6158(void *, s32, s32, s32, s32, f32, f32);
extern void func_L01_003002A8(void *, void *, void *);
extern u8 *func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
extern void func_L01_003D4750(void *);
extern void func_003C2880(void *);
/* Blows up a Qwack-O-Ray V4 duck: throws particles and debris, spawns an explosion, damages the
   enemies within 3 units and removes the duck. */
void func_L01_0039FEB0(u8 *duck) {
    vu0_v4 velocity, position;
    struct { vu0_v4 v; u8 pad10[8]; u8 b18, b19; u16 h1a; u8 pad1c[4]; s32 w20; } damage;
    s32 i, j, k, l, victim_count;
    u8 *explosion;
    f32 a, b, angle, speed, dir;
    if (duck) func_003A52A0(1, 0, duck);
    for (i = 0; i < 25 - D_L01_001DDB8C; i++) {
        a = func_003824E0(0.0f, 0.37f);
        func_00382760(&position, a, func_00382538(), func_00382538());
        position.z += func_003824E0(0.35f, 0.6f);
        vec_add_ba(&position, &position, duck + 0x10);
        a = func_003824E0(0.0030000003f, 0.024000002f);
        func_00382760(&velocity, a, func_00382538(), func_00382538());
        func_L01_004668A0(&position, &velocity, 0x4F7F7F7F, 0x202020, 150000.0f, func_00382498(25, 47));
    }
    for (j = 0; j < 30 - D_L01_001DDB8C; j++) {
        dir = func_0038D160(D_L01_001E2880.position[0] - *(f32 *)(duck + 0x10), D_L01_001E2880.position[1] - *(f32 *)(duck + 0x14));
        func_L01_00443A18(1.0f, 2.0f);
        velocity.x = *(f32 *)(duck + 0x10) + func_L01_00443A18(0.0f, 0.15f);
        velocity.y = *(f32 *)(duck + 0x14) + func_L01_00443A18(0.0f, 0.15f);
        velocity.z = *(f32 *)(duck + 0x18) + func_L01_00443A18(0.0f, 0.15f);
        speed = func_003824E0(3.0f, 7.0f);
        angle = func_0038DAB8(dir, func_L01_00443A18(0.0f, 2.61799383f));
        position.x = func_0038D098(angle) * (speed * 0.020000001f);
        position.y = func_0038D0B0(angle) * (speed * 0.020000001f);
        position.z = 0.0f;
        position.z = func_003824E0(5.0f, 10.0f) * 0.020000001f;
        func_L01_004749C8(&velocity, &position, 142);
    }
    func_L01_003D6158(duck, 78, 79, 10, 1, 1.5f, 1.2f);
    for (k = 9; k >= 0; k--) {
        a = func_003824E0(0.0f, 0.35f);
        func_00382760(&position, a, func_00382538(), func_00382538());
        position.z += 0.25f;
        vec_add_ba(&position, &position, duck + 0x10);
        b = func_003824E0(0.060000002f, 0.120000005f);
        func_00382760(&velocity, b, func_00382538(), 1.22173047f);
        velocity.z = func_003824E0(3.0f, 5.0f) * 0.020000001f;
        func_L01_003002A8(duck, &position, &velocity);
    }
    explosion = func_L01_003303B8(duck + 0x10, 1, 25, 20, 20, 20, 45, 2, 0.8f, 0.0f, 0.0f, 0.0f,
                              0, 1, 1, 0, 0, 0, 0x10000, D_L01_001DAFEC, 0x388EF7, 0x63F7, 0x407FFF,
                              0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    if (explosion) *(s32 *)(explosion + 0xB8) = *(s32 *)(duck + 0xB8);
    victim_count = func_003D4D00(duck + 0x10, 0, duck, 0, 3.0f);
    for (l = 0; l < victim_count; l++) {
        u8 *victim = D_L01_001EEA80[l];
        if ((*(u8 **)(victim + 0x24))[0x46] == 5 || (*(u16 *)(victim + 0x34) & 0x4000)) {
            vec_sub_ba(&velocity, victim + 0x10, duck + 0x10);
            func_0038CF68(&velocity, &velocity, 1.0f);
            func_0038CF68(&damage, &damage, 1.0f); /* as retail: scales the hit record before anything is written to it */
            func_L01_00446760(&damage, duck, 0x1010000, (D_L01_002C5600 + D_001425C0[0x8F])->f6C * 0.2f, &velocity);
            damage.v = velocity;
            damage.v.w = 5627.9248f;
            damage.w20 = 1;
            damage.b18 = 5;
            damage.b19 = 3;
            damage.h1a = *(u16 *)(victim + 0xAA);
            func_L01_00446978(victim, &damage);
        }
    }
    D_L01_001DDB8C--;
    func_L01_003D4750(duck);
    func_003C2880(duck);
}
/* localdecomp:end func_L01_0039FEB0 */
