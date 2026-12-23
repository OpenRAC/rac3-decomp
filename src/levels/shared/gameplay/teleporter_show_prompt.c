#include "common.h"

typedef struct { u8 p0[0x23]; u8 f23; u8 p24[0x10]; u16 f34; } E_00318E78;

typedef struct { char pad[0x10]; unsigned int kind; } B;
typedef struct { char pad[0x68]; B *b; } A;

typedef struct { u8 p0[0x23]; s8 f23; } E_00318CA8;
typedef struct { u8 p0[0x1200]; E_00318CA8 *e[3]; u8 pad[0x50 - 0xC]; } S_00318CA8;
typedef struct { u8 p0[0x25C0]; E_00318CA8 *g; } T_00318CA8;

/* localdecomp:start func_L02_00318910 */
extern void func_L01_00452560(int, int, int, int, int, int, int);
/* Shows the prompt of a teleporter pad. The message is picked by the kind stored at +0x10 of the
   pad's pvars, with 0x850 as the default. */
void func_L02_00318910(A *moby)
{
    int message_id;
    switch (moby->b->kind) {
    case 10: message_id = 0x8C9; break;
    case 13: message_id = 0x1871; break;
    case 14: message_id = 0xEFC; break;
    case 19: message_id = 0x1872; break;
    case 40: message_id = 0xC88; break;
    case 41: message_id = 0xC87; break;
    case 50: message_id = 0x1266; break;
    case 51: message_id = 0x1264; break;
    case 69: message_id = 0x141E; break;
    case 101: message_id = 0x11E4; break;
    case 102: message_id = 0x11D8; break;
    case 11: message_id = 0x15E2; break;
    case 28: message_id = 0x16FE; break;
    case 0:
    default: message_id = 0x850; break;
    }
    func_L01_00452560(0, 12, message_id, 1, 0, 0, 0);
}
/* localdecomp:end func_L02_00318910 */

/* localdecomp:start func_L02_003189D8 */
typedef struct { u8 p0[0x2C]; f32 fade; } V_318528;
typedef struct { u8 p0[0x68]; V_318528 *v; } M_318528;
extern f32 D_L02_001DE2D0;
/* Draw callback that sets D_L02_001DE2D0 to one minus the pad's fade value (pvars +0x2C, clamped
   to 0..1); probably a brightness level for the screen fade. */
void func_L02_003189D8(M_318528 *moby) {
    f32 fade = moby->v->fade;
    if (fade > 1.0f) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        fade = 0.0f;
    }
    D_L02_001DE2D0 = 1.0f - fade;
}
/* localdecomp:end func_L02_003189D8 */

/* localdecomp:start func_L02_00318A28 */
typedef int u128_t_00318A28 __attribute__((mode(TI)));
extern u8 D_001A4BE0[];
extern u8 D_L02_0021E0D8[];
extern u8 D_L02_0026F7A0[];
extern void func_L02_003BAFA0(void *, void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns 24 pairs of sprite particles at points taken from the hero's moby, moving along the
   pad's up axis. The strength at pvars +0x14 scales their speed and lifetime and grows a little
   on each call, up to 1. */
void func_L02_00318A28(u8 *moby, s32 *colors) {
    u128_t_00318A28 v[2];
    u8 *pvars;
    s32 i;
    s32 spin;
    f32 size;
    u8 *particle;
    u8 *hero;
    u8 *fx_table;

    pvars = *(u8 **)(moby + 0x68);
    for (i = 0; i < 24; i++) {
        hero = D_001A4BE0;
        func_L02_003BAFA0(*(void **)(hero + 0x25C0), D_L02_0026F7A0, &v[0], 0, 0.0f);
        v[1] = *(u128_t_00318A28 *)(moby + 0xE0);
        func_0038CF68(&v[1], &v[1], *(f32 *)(pvars + 0x14) * 0.040000003f);
        spin = (s32)func_L01_00443A18(2.0f, 5.0f);
        size = func_003824E0(0.05f, 0.1f);
        func_L01_004713C8(&v[0], &v[1], (s32)((f32)((func_00382498(20, 25) * 5 + 2) / 6) * *(f32 *)(pvars + 0x14)), colors[0], spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
        spin = -(spin * 2);
        particle = func_L01_004713C8(&v[0], &v[1], (s32)((f32)((func_00382498(20, 25) * 5 + 2) / 6) * *(f32 *)(pvars + 0x14)), colors[1], spin, 0x30, 0x30, size * 4.0f * 210000.0f, 4200.0f, -0.0012f, 0);
        if (particle != 0) {
            fx_table = D_L02_0021E0D8;
            particle[2] = **(u8 **)(fx_table + 0xD4);
        }
    }
    *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x14) + 0.035000004f;
    if (*(f32 *)(pvars + 0x14) > 1.0f) {
        *(f32 *)(pvars + 0x14) = 1.0f;
    }
}
/* localdecomp:end func_L02_00318A28 */

/* localdecomp:start func_L02_00318CA8 */
extern u8 D_001A4BE0[];

/* Adds a step to a 0..1 visibility value and applies it as opacity: the hero's moby gets 12 to
   127, and the same step is added to the opacity of the mobys attached to the hero. Used to fade
   the hero out and back in. */
void func_L02_00318CA8(f32 *visibility, f32 step) {
    T_00318CA8 *hero;
    S_00318CA8 *slot;
    s32 i;

    *visibility += step;
    if (*visibility > 1.0f) {
        *visibility = 1.0f;
    } else if (*visibility < 0.0f) {
        *visibility = 0.0f;
    }
    hero = (T_00318CA8 *)D_001A4BE0;
    hero->g->f23 = (s32)(*visibility * 115.0f) + 12;
    if (hero->g->f23 < 0) {
        hero->g->f23 = 0x7F;
    } else if ((u8)hero->g->f23 < 12) {
        hero->g->f23 = 12;
    }
    for (i = 0; i < 7; i++) {
        slot = (S_00318CA8 *)(D_001A4BE0 + i * 0x50);
        /* Slot 3 is left alone. */
        if (i == 3) continue;
        if (slot->e[0] != 0) {
            slot->e[0]->f23 = (u8)slot->e[0]->f23 + step;
            if (slot->e[0]->f23 < 0) {
                slot->e[0]->f23 = 0x7F;
            } else if ((u8)slot->e[0]->f23 < 12) {
                slot->e[0]->f23 = 12;
            }
        }
        if (slot->e[1] != 0) {
            slot->e[1]->f23 = (u8)slot->e[1]->f23 + step;
            if (slot->e[1]->f23 < 0) {
                slot->e[1]->f23 = 0x7F;
            } else if ((u8)slot->e[1]->f23 < 12) {
                slot->e[1]->f23 = 12;
            }
        }
        if (slot->e[2] != 0) {
            slot->e[2]->f23 = (u8)slot->e[2]->f23 + step;
            if (slot->e[2]->f23 < 0) {
                slot->e[2]->f23 = 0x7F;
            } else if ((u8)slot->e[2]->f23 < 12) {
                slot->e[2]->f23 = 12;
            }
        }
    }
}
/* localdecomp:end func_L02_00318CA8 */

/* localdecomp:start func_L02_00318E78 */
extern u8 D_001A4BE0[];

/* Makes the hero's moby and every attached moby fully opaque again (0x7F) and clears flag 0x2000
   on each. */
void func_L02_00318E78(void) {
    u8 *hero = D_001A4BE0;
    s32 slot;
    s32 end;
    s32 opaque;

    (*(E_00318E78 **)(hero + 0x25C0))->f23 = 0x7F;
    (*(E_00318E78 **)(hero + 0x25C0))->f34 &= 0xDFFF;
    opaque = 0x7F;
    slot = (s32)hero;
    end = (s32)hero + 0x230;
    do {
        if (*(E_00318E78 **)(slot + 0x1200) != 0) {
            (*(E_00318E78 **)(slot + 0x1200))->f23 = opaque;
            (*(E_00318E78 **)(slot + 0x1200))->f34 &= 0xDFFF;
        }
        if (*(E_00318E78 **)(slot + 0x1204) != 0) {
            (*(E_00318E78 **)(slot + 0x1204))->f23 = opaque;
            (*(E_00318E78 **)(slot + 0x1204))->f34 &= 0xDFFF;
        }
        if (*(E_00318E78 **)(slot + 0x1208) != 0) {
            (*(E_00318E78 **)(slot + 0x1208))->f23 = opaque;
            (*(E_00318E78 **)(slot + 0x1208))->f34 &= 0xDFFF;
        }
        slot += 0x50;
    } while (slot < end);
}
/* localdecomp:end func_L02_00318E78 */

/* localdecomp:start func_L02_00318F28 */
#include "vu0.h"

typedef struct { u8 p0[0x18]; f32 f18; f32 hero_glow; u8 p20[0x24]; f32 angle; f32 turn_speed; f32 f4C; } S_318F28;
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x14]; u16 f34; u8 p36[0x32]; S_318F28 *s; u8 p6C[0x74]; vu0_q vE0; } M_318F28;

extern u8 D_001A4BE0[];
extern u8 D_L02_0021E0D8[];
extern s32 D_L02_001DC6B0[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6B0, 8");
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

#define F28_FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
/* one burst at angle `ang` on the ring of radius s->r; NEWV recomputes the velocity */
#define F28_BURST(ang, r, lo, hi, NEWV) \
    { \
        pos.x = func_0038D098(ang) * s->r; \
        pos.y = func_0038D0B0(ang) * s->r; \
        pos.z = 0.0f; \
        vec_add_ba(&pos, &pos, &m->pos); \
        pos.z = pos.z + 0.15f; \
        a = (s32)func_L01_00443A18(2.0f, 5.0f); \
        f = func_003824E0(0.1f, 0.2f); \
        NEWV \
        func_L01_004713C8(&pos, &v, (func_00382498(lo, hi) * 5 + 2) / 6, D_L02_001DC6B0[0], a, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0012f, 1); \
        a = -(a * 2); \
        p = func_L01_004713C8(&pos, &v, (func_00382498(lo, hi) * 5 + 2) / 6, D_L02_001DC6B0[1], a, 0x30, 0x30, f * 2.0f * 210000.0f, 4200.0f, -0.0012f, 0); \
        if (p != 0) { \
            p[2] = **(u8 **)(D_L02_0021E0D8 + 0xD4); \
        } \
    }
#define F28_NEWV v = m->vE0; func_0038CF68(&v, &v, 0.040000003f);
#define F28_SAMEV

/* Departure effect of the teleporter pad: spawns sparks at four points on an outer ring and four
   on an inner ring, then turns the rings faster and shrinks them. Once the outer radius is below
   0.3 it also drives the hero values at +0x22D0, probably a glow, downward. Does nothing while
   flag 1 of the pad is set. */
void func_L02_00318F28(M_318F28 *m) {
    vu0_v4 pos;
    vu0_q v;
    S_318F28 *s;
    f32 b;
    s32 a;
    f32 f;
    u8 *p;

    s = m->s;
    if (m->f34 & 1) return;
    b = func_0038DAB8(s->angle, 0.7853982f);
    F28_BURST(s->angle, f4C, 40, 45, F28_NEWV)
    F28_BURST(func_0038DAB8(s->angle, 3.1415927f), f4C, 40, 45, F28_SAMEV)
    F28_BURST(func_0038DAB8(s->angle, 4.712389f), f4C, 40, 45, F28_SAMEV)
    F28_BURST(func_0038DAB8(s->angle, 1.5707964f), f4C, 40, 45, F28_SAMEV)
    F28_BURST(b, f18, 20, 25, F28_NEWV)
    F28_BURST(func_0038DAB8(b, 3.1415927f), f18, 20, 25, F28_SAMEV)
    F28_BURST(func_0038DAB8(b, 4.712389f), f18, 20, 25, F28_SAMEV)
    F28_BURST(func_0038DAB8(b, 1.5707964f), f18, 20, 25, F28_SAMEV)

    s->angle = func_0038DAB8(s->angle, s->turn_speed);
    s->f4C = s->f4C - 0.008f;
    s->turn_speed = s->turn_speed + 0.0017453294f;
    if (s->f4C < 0.1f) s->f4C = 0.1f;
    s->f18 = s->f18 - 0.002f;
    if (s->f18 < 0.2f) s->f18 = 0.2f;
    if (s->f4C < 0.3f) {
        F28_FLD(D_001A4BE0, s16, 0x2888) = 1;
        F28_FLD(D_001A4BE0, f32, 0x22D0) = F28_FLD(D_001A4BE0, f32, 0x22D4) = s->hero_glow;
        F28_FLD(D_001A4BE0, f32, 0x22D8) = 1.0f;
        s->hero_glow = s->hero_glow - 0.030000001f;
    }
}
/* localdecomp:end func_L02_00318F28 */

/* localdecomp:start func_L02_00319BB0 */
#include "vu0.h"

typedef struct { u8 p0[0x14]; f32 f14; f32 f18; f32 hero_glow; u8 p20[0x24]; f32 angle; f32 turn_speed; f32 f4C; } S_319BB0;
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x14]; u16 f34; u8 p36[0x32]; S_319BB0 *s; u8 p6C[0x74]; vu0_v4 vE0; } M_319BB0;

extern u8 D_001A4BE0[];
extern u8 D_L02_0021E0D8[];
extern s32 D_L02_001DC6B0[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6B0, 8");
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

#define BB0_FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
/* one burst at angle `ang` on the ring of radius s->r; NEWV recomputes the velocity */
#define BB0_BURST(ang, r, lo, hi, NEWV) \
    { \
        pos.x = func_0038D098(ang) * s->r; \
        pos.y = func_0038D0B0(ang) * s->r; \
        pos.z = 0.0f; \
        vec_add_ba(&pos, &pos, &m->pos); \
        pos.z = pos.z + 0.15f; \
        a = (s32)func_L01_00443A18(2.0f, 5.0f); \
        f = func_003824E0(0.1f, 0.2f); \
        NEWV \
        func_L01_004713C8(&pos, &v, (s32)((f32)((func_00382498(lo, hi) * 5 + 2) / 6) * s->f14), D_L02_001DC6B0[0], a, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0012f, 1); \
        a = -(a * 2); \
        p = func_L01_004713C8(&pos, &v, (s32)((f32)((func_00382498(lo, hi) * 5 + 2) / 6) * s->f14), D_L02_001DC6B0[1], a, 0x30, 0x30, f * 2.0f * 210000.0f, 4200.0f, -0.0012f, 0); \
        if (p != 0) { \
            p[2] = **(u8 **)(D_L02_0021E0D8 + 0xD4); \
        } \
    }
#define BB0_NEWV v = m->vE0; func_0038CF68(&v, &v, s->f14 * 0.040000003f);
#define BB0_SAMEV

/* Arrival effect of the teleporter pad, the reverse of the departure one: the rings turn back
   and slow down, grow to radius 0.8, and the sparks weaken as the strength at pvars +0x14 runs
   out, while the hero glow value rises to 1. */
void func_L02_00319BB0(M_319BB0 *m) {
    vu0_v4 pos;
    vu0_v4 v;
    S_319BB0 *s;
    f32 b;
    s32 a;
    f32 f;
    u8 *p;

    s = m->s;
    if (m->f34 & 1) return;
    b = func_0038DAB8(s->angle, 0.7853982f);
    BB0_BURST(s->angle, f4C, 40, 45, BB0_NEWV)
    BB0_BURST(func_0038DAB8(s->angle, 3.1415927f), f4C, 40, 45, BB0_SAMEV)
    BB0_BURST(func_0038DAB8(s->angle, 4.712389f), f4C, 40, 45, BB0_SAMEV)
    BB0_BURST(func_0038DAB8(s->angle, 1.5707964f), f4C, 40, 45, BB0_SAMEV)
    BB0_BURST(b, f18, 20, 25, BB0_NEWV)
    BB0_BURST(func_0038DAB8(b, 3.1415927f), f18, 20, 25, BB0_SAMEV)
    BB0_BURST(func_0038DAB8(b, 4.712389f), f18, 20, 25, BB0_SAMEV)
    BB0_BURST(func_0038DAB8(b, 1.5707964f), f18, 20, 25, BB0_SAMEV)

    s->angle = func_0038DB00(s->angle, s->turn_speed);
    s->turn_speed = s->turn_speed - 0.002443461f;
    if (s->turn_speed < 0.0f) s->turn_speed = 0.0f;
    s->f4C = s->f4C + 0.010000001f;
    s->f18 = s->f18 + 0.0030000003f;
    if (0.8f < s->f4C) s->f4C = 0.8f;
    if (0.8f < s->f18) s->f18 = 0.8f;
    BB0_FLD(D_001A4BE0, s16, 0x2888) = 1;
    BB0_FLD(D_001A4BE0, f32, 0x22D0) = BB0_FLD(D_001A4BE0, f32, 0x22D4) = s->hero_glow;
    BB0_FLD(D_001A4BE0, f32, 0x22D8) = 1.0f;
    s->hero_glow = s->hero_glow + 0.32000002f;
    if (1.0f < s->hero_glow) s->hero_glow = 1.0f;
    s->f14 = s->f14 - 0.046000004f;
    if (s->f14 < 0.0f) s->f14 = 0.0f;
}
/* localdecomp:end func_L02_00319BB0 */
