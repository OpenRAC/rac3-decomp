#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_00319BB0 (src/levels/shared/L02_00318910.c) */
typedef struct { u8 p0[0x23]; u8 f23; u8 p24[0x10]; u16 f34; } HeroOpacityMoby;

typedef struct { char pad[0x10]; unsigned int kind; } B;
typedef struct { char pad[0x68]; B *b; } A;

typedef struct { u8 p0[0x23]; s8 f23; } HeroFadeMoby;
typedef struct { u8 p0[0x1200]; HeroFadeMoby *e[3]; u8 pad[0x50 - 0xC]; } HeroAttachmentFadeSlot;
typedef struct { u8 p0[0x25C0]; HeroFadeMoby *g; } HeroFadeRecord;

typedef struct { u8 p0[0x2C]; f32 f2C; } TeleporterPadFadeVars;
typedef struct { u8 p0[0x68]; TeleporterPadFadeVars *v; } TeleporterPadFadeMoby;
typedef int u128_t_00318A28 __attribute__((mode(TI)));
extern u8 hero_us[];
extern u8 particle_type_textures_florana_us[];
extern void func_00388830(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 hero_us[];
extern u8 hero_us[];
#include "vu0.h"
typedef struct { u8 p0[0x18]; f32 f18; f32 f1C; u8 p20[0x24]; f32 f44; f32 f48; f32 f4C; } TeleporterPadDepartureVars;
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x14]; u16 f34; u8 p36[0x32]; TeleporterPadDepartureVars *s; u8 p6C[0x74]; vu0_q vE0; } TeleporterPadDepartureMoby;
extern u8 hero_us[];
extern u8 particle_type_textures_florana_us[];
extern s32 teleporter_pad_spark_colors_us[] __attribute__((section(".sdata")));
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_00388830(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
#define F28_FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
#define F28_BURST(ang, r, lo, hi, NEWV) \
    { \
        pos.x = func_00388960(ang) * s->r; \
        pos.y = func_00388978(ang) * s->r; \
        pos.z = 0.0f; \
        vec_add_ba(&pos, &pos, &m->pos); \
        pos.z = pos.z + 0.15f; \
        a = (s32)func_L01_00440918(2.0f, 5.0f); \
        f = func_0037E250(0.1f, 0.2f); \
        NEWV \
        func_L01_0046DCB8(&pos, &v, (func_0037E208(lo, hi) * 5 + 2) / 6, D_L02_001DC6F0[0], a, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.0012f, 1); \
        a = -(a * 2); \
        p = func_L01_0046DCB8(&pos, &v, (func_0037E208(lo, hi) * 5 + 2) / 6, D_L02_001DC6F0[1], a, 0x30, 0x30, f * 2.0f * 210000.0f, 4200.0f, -0.0012f, 0); \
        if (p != 0) { \
            p[2] = **(u8 **)(D_L02_0021E158 + 0xD4); \
        } \
    }
#define F28_NEWV v = m->vE0; func_00388830(&v, &v, 0.040000003f);
#define F28_SAMEV

/* localdecomp:start func_L02_00319540 */
#include "vu0.h"

typedef struct { u8 p0[0x14]; f32 f14; f32 f18; f32 f1C; u8 p20[0x24]; f32 f44; f32 f48; f32 f4C; } TeleporterPadArrivalVars;
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x14]; u16 f34; u8 p36[0x32]; TeleporterPadArrivalVars *s; u8 p6C[0x74]; vu0_v4 vE0; } TeleporterPadArrivalMoby;

extern u8 hero_us[];
extern u8 particle_type_textures_florana_us[];
extern s32 teleporter_pad_spark_colors_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6F0, 8");
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_00388830(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

#define BB0_FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
/* one burst at angle `ang` on the ring of radius s->r; NEWV recomputes the velocity */
#define BB0_BURST(ang, r, lo, hi, NEWV) \
    { \
        pos.x = func_00388960(ang) * s->r; \
        pos.y = func_00388978(ang) * s->r; \
        pos.z = 0.0f; \
        vec_add_ba(&pos, &pos, &m->pos); \
        pos.z = pos.z + 0.15f; \
        a = (s32)func_L01_00440918(2.0f, 5.0f); \
        f = func_0037E250(0.1f, 0.2f); \
        NEWV \
        func_L01_0046DCB8(&pos, &v, (s32)((f32)func_0037E208(lo, hi) * s->f14), D_L02_001DC6F0[0], a, 0x7F, 0x7F, f * 210000.0f, 2100.0f, -0.00083333337f, 1); \
        a = -(a * 2); \
        p = func_L01_0046DCB8(&pos, &v, (s32)((f32)func_0037E208(lo, hi) * s->f14), D_L02_001DC6F0[1], a, 0x30, 0x30, f * 2.0f * 210000.0f, 4200.0f, -0.00083333337f, 0); \
        if (p != 0) { \
            p[2] = **(u8 **)(D_L02_0021E158 + 0xD4); \
        } \
    }
#define BB0_NEWV v = m->vE0; func_00388830(&v, &v, s->f14 * 0.033333335f);
#define BB0_SAMEV

void teleporter_pad_arrival_effect_us(TeleporterPadArrivalMoby *m) {
    vu0_v4 pos;
    vu0_v4 v;
    TeleporterPadArrivalVars *s;
    f32 b;
    s32 a;
    f32 f;
    u8 *p;

    s = m->s;
    if (m->f34 & 1) return;
    b = func_00389380(s->f44, 0.7853982f);
    BB0_BURST(s->f44, f4C, 40, 45, BB0_NEWV)
    BB0_BURST(func_00389380(s->f44, 3.1415927f), f4C, 40, 45, BB0_SAMEV)
    BB0_BURST(func_00389380(s->f44, 4.712389f), f4C, 40, 45, BB0_SAMEV)
    BB0_BURST(func_00389380(s->f44, 1.5707964f), f4C, 40, 45, BB0_SAMEV)
    BB0_BURST(b, f18, 20, 25, BB0_NEWV)
    BB0_BURST(func_00389380(b, 3.1415927f), f18, 20, 25, BB0_SAMEV)
    BB0_BURST(func_00389380(b, 4.712389f), f18, 20, 25, BB0_SAMEV)
    BB0_BURST(func_00389380(b, 1.5707964f), f18, 20, 25, BB0_SAMEV)

    s->f44 = func_003893C8(s->f44, s->f48);
    s->f48 = s->f48 - 0.0016968478f;
    if (s->f48 < 0.0f) s->f48 = 0.0f;
    s->f4C = s->f4C + 0.0083333338f;
    s->f18 = s->f18 + 0.0025000001f;
    if (0.8f < s->f4C) s->f4C = 0.8f;
    if (0.8f < s->f18) s->f18 = 0.8f;
    BB0_FLD(hero_us, s16, 0x2888) = 1;
    BB0_FLD(hero_us, f32, 0x22D0) = BB0_FLD(hero_us, f32, 0x22D4) = s->f1C;
    BB0_FLD(hero_us, f32, 0x22D8) = 1.0f;
    s->f1C = s->f1C + 0.26666668f;
    if (1.0f < s->f1C) s->f1C = 1.0f;
    s->f14 = s->f14 - 0.038333334f;
    if (s->f14 < 0.0f) s->f14 = 0.0f;
}
/* localdecomp:end func_L02_00319540 */
