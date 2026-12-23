#include "common.h"

/* localdecomp:start func_L39_00554E60 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00554E60;
typedef struct { u8 pad0[0x10]; s32 f10; } C_00554E60;
typedef struct {
    u8 pad0[0x10];
    V_00554E60 pos;      /* 0x10 */
    u8 pad20[0x4];
    C_00554E60 *f24;     /* 0x24 */
    u8 pad28[0x70];
    s32 f98;             /* 0x98 */
    u8 pad9c[0xE];
    s16 hAA;             /* 0xAA */
} M_00554E60;
typedef struct {
    s32 flags;
    u8 pad4[0x2D4];
    u32 *f2D8;           /* 0x2D8 */
    u8 pad2dc[0x34];
    f32 f310;            /* 0x310 */
} E_00554E60;
typedef struct {
    u8 pad0[0x18];
    M_00554E60 *f18;     /* 0x18 */
    u8 pad1c[0x14];
    V_00554E60 v30;      /* 0x30 */
    V_00554E60 v40;      /* 0x40 */
} G_00554E60;
typedef struct {
    u8 pad0[0x24CC];
    u32 f24CC;
    s32 f24D0;
} H_00554E60;

extern G_00554E60 D_L39_0025F740;
extern M_00554E60 *D_L39_002637C0[];
extern f32 D_L39_0024BC30;

extern s32 func_003D4D00(void *, s32, f32, void *, s32);
extern E_00554E60 *func_L39_0061D7B0(void *);
extern f32 func_L01_00446E38(void *, void *, f32, s32, void *);
extern s32 func_003D5630(void);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003FB640(void *, f32, s32, void *);
extern s32 func_L01_003FDCA0(void *, f32, s32);

/* Returns the moby's guber, or 0 when it has none or any of the flag bits 0x0F000000 is set. */
static __inline__ E_00554E60 *alive_00554E60(M_00554E60 *moby) {
    E_00554E60 *guber = func_L39_0061D7B0(moby);
    if (guber == 0) {
        return 0;
    }
    if (guber->flags & 0x0F000000) {
        return 0;
    }
    return guber;
}

/* Moves a moby towards a target point as a sphere of the given radius, sliding along what it
   hits, raised by height (plus step) and capped at a ceiling unless that is -1. Returns 0 for
   nothing hit, 1 for a wall or steep surface, 2 for ground, 3 for a deadly surface or a moving
   vehicle (class 0x107C or 0x107E), 4 for below the level's death height. */
s32 func_L39_00554E60(M_00554E60 *moby, V_00554E60 *target, H_00554E60 *player, f32 radius, f32 step, f32 height, f32 ceil) {
    V_00554E60 goal;
    V_00554E60 *goal_ptr;
    V_00554E60 move;
    V_00554E60 slide;
    V_00554E60 normal;
    V_00554E60 push;
    V_00554E60 start_pos;
    M_00554E60 *touched[4];
    V_00554E60 next;
    s32 retried;
    s32 touched_count;
    s32 cnt;
    u32 result;
    s32 hit_count;
    s32 i;
    s32 j;
    s32 k;
    s32 hit;
    f32 t;
    f32 max_z;
    f32 into_surface;
    E_00554E60 *guber;
    M_00554E60 *hit_moby;

    result = 0;
    goal_ptr = &goal;
    *(vu0_q *)goal_ptr = *(vu0_q *)target;
    *(vu0_q *)&start_pos = *(vu0_q *)&moby->pos;
    /* Live mobys nearby have their collision switched off while this one moves; it is restored
       at the end. */
    hit_count = func_003D4D00(&moby->pos, 0, 1.5f, moby, 0);
    retried = 0;
    touched_count = 0;
    for (cnt = 0, i = 0; i < hit_count; i++) {
        if (alive_00554E60(D_L39_002637C0[i]) != 0) {
            touched_count++;
            D_L39_002637C0[i]->f98 = 0;
            touched[cnt++] = D_L39_002637C0[i];
        }
    }
    moby->pos.z += height + step;
    goal_ptr->z += height + step;
    vec_sub_ab(&move, goal_ptr, &moby->pos);
    t = func_L01_00446E38(&moby->pos, goal_ptr, radius, 0x84, moby);
retry:
        k = func_003D5630();
        if (k == 13 || k == 11 || k == 3) {
            result = 3;
        }
        if (k == 12) {
            *(vu0_q *)&moby->pos = *(vu0_q *)&start_pos;
            return 1;
        }
        if (0.0f < t && t < 1.0f) {
            hit_moby = D_L39_0025F740.f18;
            if (hit_moby != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                guber = func_L39_0061D7B0(hit_moby);
                if (fabs_asm(guber->f310) > 0.040000003f) {
                    if (player != 0) {
                        player->f24CC = guber->f2D8 != 0 ? *guber->f2D8 : 0xFFFFFFFF;
                        player->f24D0 = -1;
                    }
                    result = 3;
                }
            }
            *(vu0_q *)&normal = *(vu0_q *)&D_L39_0025F740.v40;
            k = func_003D5630();
            if (k == 13 || k == 11 || k == 3) {
                result = 3;
            }
            if (result != 3) {
                if (D_L39_0025F740.v40.z > 0.7f && k != 12) {
                    result = 2;
                } else if (result != 2) {
                    result = 1;
                }
            }
            into_surface = func_0038CE68(&move, &normal);
            func_0038CE20(&push, &normal, into_surface * -1.01f);
            func_0038CE20(&slide, &move, t);
            vec_add_ba(&move, &move, &push);
            func_0038CE20(&push, &normal, 0.007f);
            vec_add_ba(&slide, &slide, &push);
            vec_add_ab(&moby->pos, &moby->pos, &slide);
            if (retried == 0) {
                func_0038CE20(&move, &move, 1.0f - t);
                vec_add_ba(&next, &moby->pos, &move);
                t = func_L01_00446E38(&moby->pos, &next, radius, 0x84, moby);
                if (t < 1.0f) {
                    if (0.0f <= t) {
                        retried = 1;
                        goto retry;
                    }
                } else {
                    vec_add_ab(&moby->pos, &moby->pos, &move);
                }
            }
        } else if (t == 0.0f) {
            if (func_L01_003FB640(goal_ptr, radius, 4, moby) == 0 && func_L01_003FDCA0(goal_ptr, radius, 0) == 0) {
                *(vu0_q *)&moby->pos = *(vu0_q *)goal_ptr;
            } else {
                hit_moby = D_L39_0025F740.f18;
                if (hit_moby != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                    if (fabs_asm(func_L39_0061D7B0(hit_moby)->f310) > 0.040000003f) {
                        result = 3;
                    }
                }
            }
        } else {
            vec_add_ab(&moby->pos, &moby->pos, &move);
            {
                hit_moby = D_L39_0025F740.f18;
                if (hit_moby != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                    if (fabs_asm(func_L39_0061D7B0(hit_moby)->f310) > 0.040000003f) {
                        result = 3;
                    }
                }
            }
        }
    if (result < 2) {
        moby->pos.z -= step;
    }
    if (ceil != -1.0f) {
        max_z = ceil + height;
        if (max_z < moby->pos.z) {
            moby->pos.z = max_z;
        }
    }
    for (j = 0; j < 3; j++) {
        hit = 0;
        if (result != 2) {
            if (func_L01_003FB640(&moby->pos, radius, 0, moby) != 0) {
                hit = 1;
                k = func_003D5630();
                hit_moby = D_L39_0025F740.f18;
                if (hit_moby != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                    if (fabs_asm(func_L39_0061D7B0(hit_moby)->f310) > 0.040000003f) {
                        result = 3;
                    }
                }
                func_0038CF68(&normal, &D_L39_0025F740.v40, 1.0f);
                if (k == 13 || k == 11 || k == 3) {
                    result = 3;
                } else if (result != 3 && normal.z > 0.7f && k != 12) {
                    result = 2;
                } else if (result == 0) {
                    result = 1;
                }
                *(vu0_q *)&moby->pos = *(vu0_q *)&D_L39_0025F740.v30;
            }
        }
        if (func_L01_003FDCA0(&moby->pos, radius, 0) != 0) {
            *(vu0_q *)&moby->pos = *(vu0_q *)&D_L39_0025F740.v30;
            hit = 1;
        }
        if (hit == 0) {
            break;
        }
    }
    moby->pos.z -= height;
    if (moby->pos.z <= D_L39_0024BC30) {
        result = 4;
    }
    for (i = 0; i < touched_count; i++) {
        touched[i]->f98 = touched[i]->f24->f10;
    }
    return result;
}
/* localdecomp:end func_L39_00554E60 */

/* localdecomp:start func_L39_00555548 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00555548;

struct O_00555548;
typedef struct { u8 pad0[0x7C]; f32 f7C; s32 s80; s32 s84; u8 pad88[8]; s32 s90; u8 pad94[8]; s32 s9C; s32 sA0; f32 fA4; s32 sA8; } A_00555548;
typedef struct { u8 pad0[0x240]; struct O_00555548 *p240; u8 pad244[0x254 - 0x244]; s32 i254; u8 pad258[0x27B - 0x258]; u8 b27B; } S2530_00555548;
typedef struct { u8 pad0[0x1A4]; s32 i1A4; u8 pad1A8[0x1D4 - 0x1A8]; s32 i1D4; } S2534_00555548;
typedef struct {
    u8 pad0[0x20];
    u8 m20[0x80];
    V4_00555548 vA0;
    V4_00555548 vB0;
    u8 padC0[0x60];
    V4_00555548 v120;
    u8 pad130[0x1A0A - 0x130];
    u8 b1A0A;
    u8 pad1A0B[9];
    u8 b1A14;
    u8 pad1A15[0x2458 - 0x1A15];
    s32 i2458;
    u8 pad245C[0x24CC - 0x245C];
    u32 i24CC;
    s32 i24D0;
    u8 pad24D4[0x2530 - 0x24D4];
    S2530_00555548 *p2530;
    S2534_00555548 *p2534;
    u8 pad2538[0x2548 - 0x2538];
    s32 i2548;
    u8 pad254C[0x4D30 - 0x254C];
    V4_00555548 v4D30;
    u8 pad4D40[0x4D68 - 0x4D40];
    f32 f4D68;
} W_00555548;
typedef struct O_00555548 {
    u8 pad0[0x10];
    V4_00555548 pos;
    u8 state;
    u8 pad21[0x10];
    u8 b31;
    u8 pad32[0x43 - 0x32];
    u8 b43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 b60;
    u8 pad61[7];
    A_00555548 *a68;
    u8 pad6C[3];
    u8 b6F;
    u8 pad70[0x96 - 0x70];
    u16 h96;
    u8 pad98[0xA8 - 0x98];
    u8 bA8;
    u8 padA9[0xF0 - 0xA9];
    V4_00555548 vF0;
} O_00555548;
typedef struct { u8 pad0[0xAA]; s16 hAA; } X_00555548;
typedef struct S17_00555548 { u32 i0; u8 pad4[0x10]; struct { u8 pad[0x1C]; s32 (*f1C)(struct S17_00555548 *, s32); } *vt14; } S17_00555548;
typedef struct { u8 pad0[0x20]; X_00555548 *p20; } S18_00555548;
typedef struct { u8 pad0[0x2D8]; s32 *p2D8; u8 pad2DC[0x310 - 0x2DC]; f32 f310; } E_00555548;

__asm__(".extern D_L39_0024B294, 4");
__asm__(".extern D_L39_0024B298, 4");
__asm__(".extern D_L39_0024B29C, 4");
__asm__(".extern D_L39_0024B274, 4");
__asm__(".extern D_L39_0024B278, 4");
__asm__(".extern D_L39_0024B28C, 4");
__asm__(".extern D_L39_0024B290, 4");
__asm__(".extern D_L39_0024B26C, 4");
__asm__(".extern D_L39_0024B270, 4");
__asm__(".extern D_L39_0024B284, 4");
__asm__(".extern D_L39_0024B288, 4");
__asm__(".extern D_L39_0024B268, 4");
__asm__(".extern D_L39_0024B27C, 4");
__asm__(".extern D_L39_0024B280, 4");
__asm__(".extern D_L39_0024CE20, 32");
extern W_00555548 *D_L39_0024CE20[1];
extern u8 D_L39_0024DE80[];
extern X_00555548 *D_L39_0025F758[];
extern f32 D_L39_0024B294;
extern f32 D_L39_0024B298;
extern f32 D_L39_0024B29C;
extern f32 D_L39_0024B274;
extern f32 D_L39_0024B278;
extern f32 D_L39_0024B28C;
extern f32 D_L39_0024B290;
extern f32 D_L39_0024B26C;
extern f32 D_L39_0024B270;
extern f32 D_L39_0024B284;
extern f32 D_L39_0024B288;
extern s32 D_L39_0024B268;
extern s32 D_L39_0024B27C;
extern s32 D_L39_0024B280;

extern void func_L39_00556638(void *, s32, s32);
extern s32 func_L39_00554E60(M_00554E60 *, V_00554E60 *, H_00554E60 *, f32, f32, f32, f32);
extern S18_00555548 *func_L01_00447490(void *, s32, s32);
extern S17_00555548 *func_L39_0061CEA0(void *);
extern void func_L01_004471A8(void *, f32);
extern s32 func_0038CAD0(void *);
extern void func_L39_00620AF8(void *, s32, s32, s32);
extern void func_0038D328(void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern f32 func_003C3D30(void *, s32, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L39_005C42E8(s32, s32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_L39_006384B0(void *);
extern void func_L39_00632D78(void *, s32, f32);
extern void func_L39_00633308(void *, s32, f32, f32, f32);
extern void func_L39_00633620(void *, f32, f32);
extern void func_L39_00633670(void *, f32);
extern s32 func_L01_004561B8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L01_00448690(void *, s32, f32, f32);
extern void func_L39_00630548(void *);
extern void func_L39_0063B0A8(void *);

/* Update of the animal a player is turned into, probably by the Morph-o-Ray: the hero's pad
   drives walking, jumping and falling, the camera and hero follow the moby, and it ends the
   change when its time is up or the player dies or is hit. */
void func_L39_00555548(O_00555548 *moby) {
    A_00555548 *pvars = moby->a68;
    W_00555548 *hero = D_L39_0024CE20[pvars->s9C];
    V4_00555548 target;
    V4_00555548 offset;
    f32 dist;
    s32 result;
    u8 is_local;

    if (pvars->s84 > 0 || hero == 0 || hero->i2458 == 0) {
        func_L39_00556638(moby, pvars->s84 == 2, pvars->s84 == 3);
        return;
    }
    if (hero->b1A14 != 0) {
        S18_00555548 *s18 = func_L01_00447490(moby, 0x0B030001, 0);
        if (s18 != 0) {
            S17_00555548 *s17 = (s18->p20 != 0) ? func_L39_0061CEA0(s18->p20) : 0;
            if (s17 == 0 || s17->vt14->f1C(s17, hero->i2548) == 0 || (s18->p20 != 0 && s18->p20->hAA == 0x18AB)) {
                hero->i24CC = (s17 != 0) ? s17->i0 : 0xFFFFFFFF;
                hero->i24D0 = -1;
                func_L39_00620AF8(hero, 0, 1, 0);
                return;
            }
        }
    }
    moby->bA8 = 0xFF;
    func_L01_004471A8(moby, 0.5f);
    func_0038CAD0(&pvars->s80);
    if (pvars->s80 == 0) {
        if (hero != 0 && hero->b1A14 != 0) {
            func_L39_00620AF8(hero, 1, 1, 0);
            return;
        }
    }
    is_local = hero->b1A14;
    if (is_local != 0) {
        V4_00555548 *p = &moby->pos;
        *(u128_t *)&hero->vA0 = *(u128_t *)p;
        *(u128_t *)&hero->vB0 = *(u128_t *)&moby->vF0;
        hero->b1A0A = 2;
        func_0038D328(hero->m20, &hero->vB0);
        if (moby->b31 != 0) {
            dist = func_L01_0040E548(D_L39_0024DE80, p);
            if (dist < 144.0f) {
                func_L01_004472C0(moby);
                moby->b6F = 0xB;
            }
        }
    } else {
        if (moby->b31 != 0) {
            dist = func_L01_0040E548(D_L39_0024DE80, &moby->pos);
            if (dist < 144.0f) {
                func_L01_004472C0(moby);
                moby->b6F = 0xB;
            }
        }
    }
    switch (moby->state) {
    case 0:
        dist = moby->pos.z - func_003C3D30(&moby->pos, 0, moby, 0.5f);
        if (D_L39_0024B274 < dist) {
            pvars->f7C = 0.0f;
            func_L01_004450F0(moby, 4, -1);
            if (dist > 0.5f) {
                if (moby->b43 != 6) {
                    func_003C3A10(moby, 6, 0, 8);
                }
            }
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        moby->f48 = 1.0f;
        if (hero->p2534->i1D4 == 0) {
            func_L01_004450F0(moby, 2, -1);
            pvars->s90 = (func_L39_005B43C8(400, 600) * 5 + 2) / 6;
            if (moby->b43 != 3) {
                func_003C3A10(moby, 3, 0, 3);
            }
            moby->f48 = D_L39_0024B28C;
        } else {
            result = func_L39_005C42E8(0x40, 0);
            if (hero->p2534->i1A4 & result) {
                func_L01_004450F0(moby, 3, -1);
                pvars->fA4 = moby->pos.z + D_L39_0024B278;
                pvars->f7C = D_L39_0024B26C * 0.020000001f;
                pvars->sA0 = (D_L39_0024B27C * 5 + 2) / 6;
                if (moby->b43 != 6) {
                    func_003C3A10(moby, 6, 0, 8);
                }
                moby->f48 = D_L39_0024B290;
            } else if (hero->p2534->i1A4 & 0xA0) {
                func_L01_004450F0(moby, 5, -1);
                pvars->s90 = (func_L39_005B43C8(180, 360) * 5 + 2) / 6;
                if (moby->b43 != 5) {
                    func_003C3A10(moby, 5, 0, 5);
                }
            } else if (moby->b60 & 2) {
                f32 f20 = 0.0f;
                f32 f21 = func_L39_005B4410(f20, 150.0f);
                if (f20 <= f21 && f21 < 50.0f) {
                    if (moby->b43 != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                }
                if (50.0f <= f21 && f21 < 100.0f) {
                    if (moby->b43 != 1) {
                        func_003C3A10(moby, 1, 0, 8);
                    }
                }
                if (150.0f <= f21 && f21 < 150.0f) {
                    if (moby->b43 != 2) {
                        func_003C3A10(moby, 2, 0, 8);
                    }
                }
            }
        }
        *(u128_t *)&target = *(u128_t *)&moby->pos;
        target.z += 0.5f;
        if (func_L01_003FB640(&target, D_L39_0024B298, 4, moby) != 0) {
            X_00555548 *x = D_L39_0025F758[0];
            if (x != 0) {
                s16 id = x->hAA;
                if (id == 0x107C || id == 0x107E) {
                    E_00555548 *e = (E_00555548 *)func_L39_0061D7B0(x);
                    if (fabs_asm(e->f310) > 0.060000002f) {
                        s32 *p = e->p2D8;
                        hero->i24CC = (p != 0) ? *p : -1;
                        hero->i24D0 = -1;
                        func_L39_00620AF8(hero, 0, 1, 0);
                    }
                }
            }
        }
        break;
    case 5:
        func_L39_006384B0(hero);
        if (moby->b60 & 2) {
            func_L01_004450F0(moby, 1, -1);
            if (moby->b43 != 0) {
                func_003C3A10(moby, 0, 0, 3);
            }
        }
        break;
    case 3:
        func_0038CAD0(&pvars->sA0);
        if (pvars->sA0 <= 0) {
            if (hero->p2534->i1A4 & 0x40) {
                pvars->sA0 = (D_L39_0024B27C * 5 + 2) / 6;
                moby->f48 = D_L39_0024B290;
                pvars->f7C += D_L39_0024B26C * 0.020000001f;
            }
        }
        if ((D_L39_0024B280 * 5 + 2) / 6 < moby->h96) {
            pvars->f7C -= D_L39_0024B270 * 0.00040000002f;
        }
        if (pvars->f7C < -0.14000002f) {
            pvars->f7C = -0.14000002f;
        }
        if ((D_L39_0024B268 * 5 + 2) / 6 < moby->h96) {
            func_L01_004450F0(moby, 4, -1);
            if (moby->b43 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
        }
        func_L39_00632D78(hero, 0, D_L39_0024B284 * 0.020000001f);
        func_L39_00633308(hero, 0, 0.072000004f, 0.36f, 0.13962635f);
        moby->vF0.z = hero->vB0.z;
        func_L39_00633620(hero, D_L39_0024B288 * 0.014800001f, D_L39_0024B288 * 0.012f);
        func_L39_00633670(hero, 99999.0f);
        vec_add_ba(&target, &moby->pos, &hero->v120);
        target.z += pvars->f7C;
        if (pvars->fA4 < target.z) {
            target.z = pvars->fA4;
            if (0.0f < pvars->f7C) {
                pvars->f7C = 0.0f;
            }
        }
        result = func_L39_00554E60((M_00554E60 *)moby, (V_00554E60 *)&target, (H_00554E60 *)hero, D_L39_0024B298, D_L39_0024B29C, D_L39_0024B294, pvars->fA4);
        if (result < 3) {
            if (result == 2) {
                if (moby->h96 >= 9) {
                    func_L01_004450F0(moby, 1, -1);
                    if (moby->b43 != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                }
            }
        } else {
            func_L39_00620AF8(hero, 0, 1, result == 4);
            return;
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            pvars->sA8 = func_L39_005B43C8(40, 200);
        }
        pvars->sA8 = pvars->sA8 - 1;
        if (moby->b60 & 2) {
            if (pvars->sA8 <= 0) {
                if (moby->b43 == 4) {
                    func_003C3A10(moby, 3, 0, 4);
                } else {
                    func_003C3A10(moby, 4, 0, 4);
                }
                pvars->sA8 = func_L39_005B43C8(40, 200);
            }
        }
        moby->f48 = D_L39_0024B28C;
        if (hero->p2534->i1D4 != 0) {
            func_L01_004450F0(moby, 1, -1);
            pvars->s90 = (func_L39_005B43C8(400, 600) * 5 + 2) / 6;
        }
        pvars->f7C = -0.040000003f;
        result = func_L39_005C42E8(0x40, 0);
        if (hero->p2534->i1A4 & result) {
            func_L01_004450F0(moby, 3, -1);
            pvars->fA4 = moby->pos.z + D_L39_0024B278;
            pvars->f7C = D_L39_0024B26C * 0.020000001f;
            pvars->sA0 = (D_L39_0024B27C * 5 + 2) / 6;
            if (moby->b43 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            moby->f48 = D_L39_0024B290;
        } else if (hero->p2534->i1A4 & 0xA0) {
            func_L01_004450F0(moby, 5, -1);
            if (moby->b43 != 5) {
                func_003C3A10(moby, 5, 0, 5);
            }
        }
        func_L39_00632D78(hero, 0, D_L39_0024B284 * 0.020000001f);
        func_L39_00633308(hero, 0, 0.072000004f, 0.36f, 0.13962635f);
        moby->vF0.z = hero->vB0.z;
        func_L39_00633620(hero, D_L39_0024B288 * 0.014800001f, D_L39_0024B288 * 0.012f);
        func_L39_00633670(hero, 99999.0f);
        vec_add_ba(&target, &moby->pos, &hero->v120);
        target.z += pvars->f7C;
        *(u128_t *)&offset = *(u128_t *)&moby->pos;
        result = func_L39_00554E60((M_00554E60 *)moby, (V_00554E60 *)&target, (H_00554E60 *)hero, D_L39_0024B298, D_L39_0024B29C, D_L39_0024B294, -1.0f);
        if (result >= 3) {
            func_L39_00620AF8(hero, 0, 1, result == 4);
            return;
        }
        if (pvars->f7C < 0.0f) {
            if (result == 0 || result == 1) {
                dist = moby->pos.z - func_003C3D30(&moby->pos, 0, moby, 0.5f);
                if (D_L39_0024B274 < dist) {
                    pvars->f7C = 0.0f;
                    func_L01_004450F0(moby, 4, -1);
                    if (dist > 0.5f) {
                        if (moby->b43 != 6) {
                            func_003C3A10(moby, 6, 0, 8);
                        }
                    }
                }
            }
        }
        break;
    case 4:
        pvars->f7C -= 0.00392f;
        if (pvars->f7C < 1.2f) {
            if (moby->b43 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
        }
        func_L39_00632D78(hero, 0, D_L39_0024B284 * 0.020000001f);
        func_L39_00633308(hero, 0, 0.072000004f, 0.36f, 0.13962635f);
        moby->vF0.z = hero->vB0.z;
        func_L39_00633620(hero, D_L39_0024B288 * 0.014800001f, D_L39_0024B288 * 0.012f);
        func_L39_00633670(hero, 99999.0f);
        vec_add_ba(&target, &moby->pos, &hero->v120);
        target.z += pvars->f7C;
        result = func_L39_00554E60((M_00554E60 *)moby, (V_00554E60 *)&target, (H_00554E60 *)hero, D_L39_0024B298, D_L39_0024B29C, D_L39_0024B294, -1.0f);
        if (result >= 3) {
            func_L39_00620AF8(hero, 0, 1, result == 4);
            return;
        }
        if (result == 2) {
            pvars->f7C = 0.0f;
            func_L01_004450F0(moby, 0, -1);
        }
        break;
    }
    if (moby->state == 1) {
        dist = moby->pos.z - func_003C3D30(&moby->pos, 0, moby, 0.5f);
        if (D_L39_0024B274 < dist) {
            pvars->f7C = 0.0f;
            func_L01_004450F0(moby, 4, -1);
            if (dist > 0.5f) {
                if (moby->b43 != 6) {
                    func_003C3A10(moby, 6, 0, 8);
                }
            }
        }
    }
    if (hero->b1A14 == 0) {
        vec_sub_ba(&offset, &hero->v4D30, &moby->pos);
        func_0038CE20(&offset, &offset, 0.125f);
        vec_add_ab(&moby->pos, &moby->pos, &offset);
        dist = func_0038DBA0(moby->vF0.z, hero->f4D68);
        {
            f32 k = 15.0f;
            if (dist > 0.7853982f) {
                k = 120.0f;
            }
            func_L01_00448690(&moby->vF0.z, 0, hero->f4D68, k * 0.017453292f * 0.020000001f);
        }
    }
    moby->h96 = moby->h96 + 1;
    if (hero != 0) {
        *(u128_t *)&hero->vA0 = *(u128_t *)&moby->pos;
        *(u128_t *)&hero->vB0 = *(u128_t *)&moby->vF0;
        func_L39_00630548(hero);
        func_L39_0063B0A8(hero);
        hero->p2530->p240 = moby;
        hero->p2530->i254 = 0;
        hero->p2530->b27B = 1;
    }
}
/* localdecomp:end func_L39_00555548 */

/* localdecomp:start func_L39_00556448 */
#include "vu0.h"

extern s32 D_001A5DF8[];
extern vu0_v4 D_L39_0025F760[];
extern u8 *func_003C24B0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L39_00556CC0(void *);
extern void func_003C7C38(void *);

/* Spawns the animal (class 0x10AD) that replaces a player, at the body moby's position (nudged
   ahead on some surfaces and dropped onto what is below), lasting until the given network time.
   Adds it to the list of such animals and returns it, or 0. */
u8 *func_L39_00556448(u8 *body, u8 *hero, s32 end_time) {
    u8 *moby;
    u8 *pvars;
    f32 seconds_left;
    vu0_v4 above;

    moby = func_003C24B0(0x10AD, 0xC0);
    if (moby != 0) {
        moby[0x30] = 0x7F;
        *(s16 *)(moby + 0x32) = 0x7F;
        moby[0x31] = 1;
        pvars = *(u8 **)(moby + 0x68);
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)(body + 0x10);
        *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(body + 0xF0);
        *(f32 *)(moby + 0xF0) = 0.0f;
        *(f32 *)(moby + 0xF4) = 0.0f;
        if (*(s16 *)(hero + 0x2D8) != 0) {
            func_0038CF68(moby + 0x10, hero + 0x40, 1.5f);
            vec_add_ab(moby + 0x10, moby + 0x10, hero + 0xA0);
        }
        above = *(vu0_v4 *)(moby + 0x10);
        above.z += 1.0f;
        if (func_003D3CB0(&above, moby + 0x10, 2, 0, 0) != 0) {
            func_0038CF68(&above, &D_L39_0025F760[2], 0.005f);
            vec_add_ab(moby + 0x10, &D_L39_0025F760[0], &above);
        }
        moby[0x20] = 0;
        *(s16 *)(pvars + 0x76) = 0;
        *(s16 *)(pvars + 0x74) = func_L39_005B43C8(100, 250);
        *(s32 *)(pvars + 0x90) = 500;
        *(s32 *)(pvars + 0x94) = 25;
        *(s32 *)(pvars + 0x7C) = 0;
        *(s32 *)(pvars + 0x98) = 0;
        *(s32 *)(pvars + 0x9C) = *(s32 *)(hero + 0x2544);
        func_L39_00556CC0(moby);
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(f32 *)(pvars + 0x88) = 1.0f;
        seconds_left = (f32)(end_time - D_001A5DF8[0]) / 1000.0f;
        if (seconds_left < 0.0f) {
            seconds_left = 0.017f;
        }
        *(s32 *)(pvars + 0x80) = (s32)(seconds_left * 50.0f);
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00556448 */

/* localdecomp:start func_L39_00556638 */
#include "vu0.h"

extern vu0_q D_L39_0025F770;
extern u8 D_L39_004997E0[];
extern f32 D_L39_0024DCC0[];
extern void func_L39_00628760(void *);
extern s32 func_00382348(u8 *);
extern void func_L39_00637EC8(void *, void *, void *, s32, s32, s32, s32);
extern void func_L39_00628038(void *, s32);
extern f32 func_L39_005B44C8(void);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L39_005C8CA8(void *, void *, s32, s32, s32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_004749C8(void *, void *, s32);
extern void func_L01_003D6158(void *, s32, s32, s32, s32, f32, f32);
extern void func_L39_0051AE58(void *, void *, void *);
extern void func_L39_00556C78(void *);
extern void func_003C2880(void *);

/* Ends a player's animal form: hands the position back to the hero, restores or ends the hero's
   state according to place_hero, bursts the animal into particles and debris, takes it off the
   list and removes it. The third argument is unused. */
void func_L39_00556638(void *moby_arg, s32 place_hero, s32 a2) {
    u8 *moby = moby_arg;
    vu0_v4 point;
    vu0_v4 point2;
    u8 *hero;
    s32 i;
    s32 j2;

    hero = (u8 *)D_L39_0024CE20[*(s32 *)(*(u8 **)(moby + 0x68) + 0x9C)];
    if (hero != 0) {
        *(s32 *)(hero + 0x2458) = 0;
        if (hero[0x1A14] != 0) {
            *(vu0_q *)&point = *(vu0_q *)(moby + 0x10);
            *(vu0_q *)&point2 = *(vu0_q *)&point;
            point2.z += 2.0f;
            point.z -= 0.5f;
            if (func_L01_00446E38(&point2, &point, *(f32 *)(hero + 0x1F4), 0x80, moby) < 1.0f) {
                *(vu0_q *)(moby + 0x10) = D_L39_0025F770;
            }
            *(vu0_q *)(hero + 0xA0) = *(vu0_q *)(moby + 0x10);
            *(vu0_q *)(hero + 0xB0) = *(vu0_q *)(moby + 0xF0);
        }
        if (place_hero != 0) {
            u8 *q;
            func_L39_00628760(hero);
            q = (u8 *)func_00382348(*(u8 **)(hero + 0x2524));
            if (q != 0) {
                q[0xE] = 1;
            }
            if (hero[0x1A14] != 0) {
                hero[0x1A0A] = 1;
                func_L39_00637EC8(hero, moby + 0x10, moby + 0xF0, 0, 1, 1, 0);
            }
        } else {
            s16 flag;
            if (*(u8 **)(hero + 0x2530) != 0 && (*(u8 **)(hero + 0x2530))[0x27B] != 0) {
                u8 *q;
                long t;
                s32 x;
                flag = 0;
                q = hero + 0x19E4;
                t = *q;
                x = 0;
                if (t != 0) {
                    u8 *d;
                    s32 m;
                    s32 k;
                    s32 n = *q;
                    s32 j;
                    m = n + 1;
                    k = ((s32)q - n) & 7;
                    d = (u8 *)&point;
                    for (j = 0; j < 40; j += 5) {
                        *d++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
                    }
                    ((u32 *)&point)[0] ^= (u32)q;
                    ((u32 *)&point)[1] ^= ((u32 *)&point)[0];
                    x = ((u32 *)&point)[1];
                }
                if ((x ^ 0x31) == 0) {
                    flag++;
                }
            } else {
                flag = 0;
            }
            if ((u8)flag) {
                func_L39_00628038(hero, 0);
                (*(s32 (**)(void *, s32, s32, s32, s32))(*(u8 **)(hero + 0x14) + 0x34))(hero, 0x76, 0, 1, 0);
                if (hero[0x1A14] == 0) {
                    hero[0x1A0A] = 2;
                }
            }
        }
    }

    for (j2 = 0; j2 < 15; j2++) {
        f32 x, y, z;
        x = func_L39_005B4410(0.0f, 0.37f);
        y = func_L39_005B44C8();
        z = func_L39_005B44C8();
        func_00382760(&point2, x, y, z);
        point2.z += func_L39_005B4410(0.35f, 0.6f);
        vec_add_ba(&point2, &point2, moby + 0x10);
        x = func_L39_005B4410(0.0030000002f, 0.024000002f);
        y = func_L39_005B44C8();
        z = func_L39_005B44C8();
        func_00382760(&point, x, y, z);
        func_L39_005C8CA8(&point2, &point, 0x4F7F7F7F, 0x202020, func_L39_005B43C8(0x19, 0x2F), 150000.0f);
    }

    for (i = 0; i < 20; i++) {
        f32 r, ang, t, h;
        ang = func_0038D160(D_L39_0024DCC0[0x50] - *(f32 *)(moby + 0x10), D_L39_0024DCC0[0x51] - *(f32 *)(moby + 0x14));
        func_L39_005B4468(1.0f, 2.0f);
        point.x = *(f32 *)(moby + 0x10) + func_L39_005B4468(0.0f, 0.15f);
        point.y = *(f32 *)(moby + 0x14) + func_L39_005B4468(0.0f, 0.15f);
        point.z = *(f32 *)(moby + 0x18) + func_L39_005B4468(0.0f, 0.15f);
        r = func_L39_005B4410(3.0f, 7.0f);
        t = func_L39_005B4468(0.0f, 2.6179938f);
        r *= 0.020000001f;
        h = func_0038DAB8(ang, t);
        point2.x = func_0038D098(h) * r;
        point2.y = func_0038D0B0(h) * r;
        point2.z = 0.0f;
        point2.z = func_L39_005B4410(5.0f, 10.0f) * 0.020000001f;
        func_L01_004749C8(&point, &point2, 0x8E);
    }

    func_L01_003D6158(moby, 0x4E, 0x4F, 0xA, 1, 1.5f, 1.2f);

    for (i = 0; i < 10; i++) {
        f32 x, y, z, w, v;
        x = func_L39_005B4410(0.0f, 0.35f);
        y = func_L39_005B44C8();
        z = func_L39_005B44C8();
        func_00382760(&point2, x, y, z);
        point2.z += 0.25f;
        vec_add_ba(&point2, &point2, moby + 0x10);
        w = func_L39_005B4410(0.060000002f, 0.120000005f);
        v = func_L39_005B44C8();
        func_00382760(&point, w, v, 1.2217305f);
        point.z = func_L39_005B4410(3.0f, 5.0f) * 0.020000001f;
        func_L39_0051AE58(moby, &point2, &point);
    }

    func_L39_00556C78(moby);
    func_003C2880(moby);
}
/* localdecomp:end func_L39_00556638 */
