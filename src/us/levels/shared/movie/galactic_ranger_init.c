#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003CA6D8 (src/levels/shared/L01_003C8DE8.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[16];
    u8 unk31;
    u8 pad32[2];
    u16 unk34;
} CutsceneHiddenMoby;
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);
#include "vu0.h"
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define Q128(p, o) (*(vu0_q *)((u8 *)(p) + (o)))
extern s32 level_current_us;
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);
#undef U8
#undef U16
#undef S16
#undef S32
#undef F32
#undef PTR
#undef Q128
extern s32 galactic_ranger_init_us(u8 *, u8 *);
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);

/* localdecomp:start func_L01_003C8E40 */
typedef int u128_3CA6D8 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x30]; f32 f30; s16 h34; u8 pad36[2]; u8 b38, b39; u8 pad3A[5]; u8 b3F; f32 f40;
    u8 pad44[0x14]; u8 b58; u8 pad59; u8 b5A; u8 pad5B[0x85];
    u8 bE0, bE1, bE2; u8 padE3[3]; u8 bE6; u8 padE7[9];
    f32 fF0, fF4, fF8, fFC, f100, f104; s16 h108; u8 pad10A[2]; f32 f10C; u8 pad110[8];
    u8 b118, b119; u8 pad11A[0x28]; u8 b142, b143; u8 pad144[3]; u8 b147, b148, b149, b14A, b14B; u8 pad14C[0x44];
    f32 f190, f194, f198, f19C, f1A0; u8 pad1A4[0x18]; f32 f1BC, f1C0, f1C4; u8 pad1C8[0x2E8];
    u128_3CA6D8 q4B0, q4C0; u8 pad4D0[0x80]; s32 w550;
} GalacticRangerVars;
typedef struct { u8 pad0[0x7A]; s16 h7A; } GalacticRangerSpawnerVars;
typedef struct { u8 pad0[0x10]; s32 w10; u8 pad14[0x30]; u16 h44; } GalacticRangerClassData;
extern s32 level_current_us;
extern f32 challenge_health_scale_alt_us;
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_health_scales_us[];
extern s32 challenge_mode_active(void);
extern void func_00388440(void *, s32, s32);
extern void moby_follow_parent(void *, void *);
extern u8 *func_003BCFB0(s32, s32);
extern void func_003C26C8(void *);

s32 galactic_ranger_init_us(u8 *self, u8 *other) {
    GalacticRangerVars *s0;
    GalacticRangerClassData *o;
    GalacticRangerSpawnerVars *t4;
    s32 a1;
    s32 a;
    f32 f20;
    u16 fl;
    s32 v;
    f32 k15;
    f32 k02;


    if (self[0x20] >= 2 || self == 0) {
        return 0;
    }
    t4 = *(GalacticRangerSpawnerVars **)(other + 0x68);
    fl = *(u16 *)(self + 0x34) & 0xFFBC;
    o = *(GalacticRangerClassData **)(self + 0x24);
    *(u16 *)(self + 0x34) = fl;
    s0 = *(GalacticRangerVars **)(self + 0x68);
    *(u16 *)(self + 0x34) = fl | (o->h44 & 0x1000);
    *(s32 *)(self + 0x98) = o->w10;
    s0->h108 = 0;
    s0->b118 = 0xFF;
    s0->bE1 = 8;
    s0->bE2 = 8;
    s0->f100 = 0.5f;
    s0->b147 = 1;
    s0->b148 = 0;
    s0->b149 = 0;
    s0->b14A = 0;
    s0->bE0 = 0x1B;
    s0->fF4 = 0.0069444445f;
    k15 = 0.15f;
    k02 = 0.0166666675f;
    s0->bE6 = 8;
    s0->f104 = 0.5f;
    s0->f10C = k15;
    s0->fF8 = 0.00972222257f;
    s0->fF0 = k02;
    s0->fFC = 0.000555555569f;
    s0->b14B = 0xFF;
    s0->b142 = 6;
    s0->b143 = 0x10;
    s0->b119 = 1;
    s0->f190 = 0.4f;
    s0->f194 = 0.3f;
    s0->f198 = 2.2f;
    s0->f19C = 2.0f;
    s0->f1A0 = 1.5707964f;
    s0->f1C0 = 3.1415927f;
    s0->f1BC = 0.00272222236f;
    s0->f1C4 = 2.0f;
    if (level_current_us == 4) {
        a = *(s16 *)(self + 0xB2);
        if (a == 0x20 || (u16)(*(u16 *)(self + 0xB2) - 0x22B) < 7 || a == 0x4ED) {
            s0->f190 = 0.78f;
        }
    }
    s0->b38 = 1;
    s0->f40 = 0.5f;
    s0->b39 = 0;
    s0->b3F = 0;
    a1 = t4->h7A;
    if (a1 != -1) {
        f20 = (f32)a1;
        if (challenge_mode_active() != 0) {
            v = (s32)(f20 * ((level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0) ? challenge_health_scale_alt_us : challenge_health_scales_us[level_current_us]));
        } else {
            v = (s32)f20;
        }
        s0->h34 = v;
    } else if (s0->h34 == 0 || s0->f30 <= 0.0f) {
        if (challenge_mode_active() != 0) {
            s0->h34 = (s32)(((level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0) ? challenge_health_scale_alt_us : challenge_health_scales_us[level_current_us]) * 30.0f);
        } else {
            s0->h34 = 0x1E;
        }
    }
    s0->b58 = 0x14;
    s0->b5A = 0xE;
    s0->f30 = (f32)s0->h34;
    s0->q4B0 = *(u128_3CA6D8 *)(self + 0x10);
    s0->q4C0 = *(u128_3CA6D8 *)(self + 0xF0);
    func_00388440((u8 *)s0 + 0x4D0, 0, 0x80);
    if (s0->w550 == 0) {
        u8 *p = func_003BCFB0(0x19C1, 0x80);
        s0->w550 = (s32)p;
        moby_follow_parent(p, self);
    }
    ((void (*)(u8 *, s32, s32))moby_set_state)(self, 2, -1);
    func_003C26C8(self);
    return 1;
}
/* localdecomp:end func_L01_003C8E40 */
