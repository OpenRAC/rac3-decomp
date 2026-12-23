#include "common.h"

/* localdecomp:start func_L03_0034B440 */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DB48(f32);

/* Evaluates a repeating curve: the phase (time mod period) / period, reversed when invert is 1,
   is passed through a shape (0 linear, 1 cosine ease, 2 quadratic ease, 3 to 5 other sine and
   quadratic curves) and then an output mapping (0 as is, 3 to -1..1, 1 and 2 through
   func_0038DB48 over a full or quarter turn). */
f32 func_L03_0034B440(s32 invert, s32 mode, s32 shape, f32 t, f32 period) {
    f32 phase;
    f32 shaped;
    f32 result;

    phase = (f32)((s32)t % (s32)period) / period;
    if (invert == 1) {
        phase = 1.0f - phase;
    }
    switch (shape) {
    case 0:
        shaped = phase;
        break;
    case 1:
        shaped = 0.5f - func_0038D098(phase * 3.1415927f) * 0.5f;
        break;
    case 2:
        if (phase < 0.5f) {
            shaped = (phase + phase) * phase;
        } else {
            shaped = (phase + phase) * (2.0f - phase) - 1.0f;
        }
        break;
    case 3:
        if (phase < 0.5f) {
            shaped = func_0038D0B0(phase * 3.1415927f) * 0.5f;
        } else {
            shaped = 1.0f - func_0038D0B0((1.0f - phase) * 3.1415927f) * 0.5f;
        }
        break;
    case 4:
        if (phase < 0.5f) {
            shaped = (phase + phase) * (1.0f - phase);
        } else {
            shaped = (phase + phase) * (phase - 1.0f) + 1.0f;
        }
        break;
    case 5:
        shaped = (func_0038D098(phase * 6.2831855f) + 1.0f) * 0.5f;
        break;
    }
    switch (mode) {
    case 0:
        result = shaped;
        break;
    case 3:
        result = (shaped + shaped) - 1.0f;
        break;
    case 1:
        result = func_0038DB48(shaped * 6.2831855f);
        break;
    case 2:
        result = func_0038DB48(shaped * 1.5707964f);
        break;
    }
    return result;
}
/* localdecomp:end func_L03_0034B440 */

/* localdecomp:start func_L03_0034B6C0 */
/* from the NTSC-U draft of func_L03_0034AB00 (nonmatching/levels/func_L03_0034B6C0.c), PAL names */
typedef int Q_0034B6C0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0034B6C0;
extern s32 func_L01_0044C108(void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_00439880(void *, u16 *, s32 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00452F78(void *, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_L03_0034BBA0(void *arg0);
extern void func_003C2880(void *);
long func_L03_0034BC80(f32 *a, f32 *b);
extern f32 func_003824E0(f32, f32);
extern u8 D_L03_001FC3D0[];
typedef struct { u8 pad[0x18]; u8 *f18; } G9200_0034B6C0;
typedef struct { u8 pad[0x20]; f32 f20; s32 f24; s32 f28; s32 f2C; } G24C0_0034B6C0;
extern G9200_0034B6C0 D_L03_001E9200;
extern G24C0_0034B6C0 D_L03_001E24C0;

/* Updates a breakable container that stands on the ground or on a moby below it. When its hit
   points (pvars +0x30) run out it throws debris, releases its contents and is removed; if its
   support goes away it falls to the ground. */
void func_L03_0034B6C0(u8 *moby) {
    V_0034B6C0 bottom, top;
    u16 bangle_mask;
    s32 bangle_count;
    u8 *pvars;
    s32 i;
    s32 j;
    s32 *content_ids;
    V_0034B6C0 *line_end;
    u16 old_bangles;
    f32 ground_height;

    if (!func_L01_0044C108(moby + 0x10)) return;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x100;
        *(u16 *)(pvars + 0x152) = 0;
        for (i = 0; i < 2; i++) {
            if (((s32 *)(pvars + 0x154))[i] != -1) (*(u16 *)(pvars + 0x152))++;
        }
        content_ids = (s32 *)(pvars + 0x154);
        for (j = 0; j < 2; j++) {
            if (D_L03_001FC3D0[content_ids[j]] == 255) *(u16 *)(pvars + 0x152) = 0;
        }
        *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        func_L01_00439880(moby, &bangle_mask, &bangle_count);
        *(Q_0034B6C0 *)&bottom = *(Q_0034B6C0 *)(moby + 0x10);
        *(Q_0034B6C0 *)&top = *(Q_0034B6C0 *)(moby + 0x10);
        top.z += 0.5f;
        bottom.z -= 1.0f;
        *(u16 *)(moby + 0x7C) = bangle_mask;
        line_end = &bottom;
        if (func_003D3CB0(&top, line_end, 0, moby, 0)) {
            if (D_L03_001E9200.f18) {
                u8 *other;
                *(u16 *)(pvars + 0x152) = 0;
                other = D_L03_001E9200.f18;
                *(u8 **)(pvars + 0x15C) = other;
                *(Q_0034B6C0 *)(moby + 0xF0) = *(Q_0034B6C0 *)(other + 0x10);
            }
        }
        /* Bit 0x80 of pvars +0x152 marks it as resting; the low bits count its contents. */
        *(u16 *)(pvars + 0x152) |= 0x80;
        if (*(f32 *)(pvars + 0x30) <= 0.0f) *(f32 *)(pvars + 0x30) = 30.0f;
        if (*(s16 *)(pvars + 0x34) <= 0) *(f32 *)(pvars + 0x30) = 30.0f;
        func_L01_004450F0(moby, 1, -1);
    /* State 0 runs on into this case. */
    case 1:
        old_bangles = *(u16 *)(moby + 0x7C);
        if (func_L01_00452F78(moby, 0, 0, 0)) *(u16 *)(pvars + 0x36) = *(u16 *)(pvars + 0x150);
        if (old_bangles != *(u16 *)(moby + 0x7C) && !moby[0xBC]) {
            func_003A52A0(0, 0, moby);
            moby[0xBC] = 17;
        }
        if (moby[0xBC]) moby[0xBC]--;
        if (*(f32 *)(pvars + 0x30) <= 0.0f) {
            V_0034B6C0 *p = &bottom;
            *(Q_0034B6C0 *)p = *(Q_0034B6C0 *)(moby + 0xE0);
            func_0038CF68(p, p, 0.0400000028f);
            func_L01_00451FE0(moby, 65535, p, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
            func_003A52A0(0, 0, moby);
            func_L03_0034BBA0(moby);
            func_003C2880(moby);
            return;
        }
        if (*(u8 **)(pvars + 0x15C)) {
            u8 *other = *(u8 **)(pvars + 0x15C);
            if (other[0x20] == 254 || (*(u8 **)(pvars + 0x15C))[0x20] == 253) {
                *(u8 **)(pvars + 0x15C) = 0;
                *(u16 *)(pvars + 0x152) &= 0xFF7F;
            }
        }
        if ((*(u8 **)(pvars + 0x15C) == 0 || func_L03_0034BC80((f32 *)(*(u8 **)(pvars + 0x15C) + 0x10), (f32 *)(moby + 0xF0))) && (*(u16 *)(pvars + 0x152) & 0x80)) return;
        *(u16 *)(pvars + 0x152) &= 0xFF7F;
        ground_height = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        if (ground_height < *(f32 *)(moby + 0x18)) {
            *(f32 *)(moby + 0x18) -= 0.0980000123f;
            if (*(f32 *)(moby + 0x18) < ground_height) {
                D_L03_001E24C0.f20 = func_003824E0(0.0f, 0.25f);
                D_L03_001E24C0.f28 = 17;
                D_L03_001E24C0.f2C = 0;
                *(f32 *)(moby + 0x18) = ground_height;
                *(u16 *)(pvars + 0x152) |= 0x80;
            }
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L03_0034B6C0 */

/* localdecomp:start func_L03_0034BAF0 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 D_L03_001FC3D0[];
extern u8 *func_003C24B0(s32 a, s32 b);
extern void func_003C7C38(u8 *m);

/* Spawns a moby of the given class at the source's position, rotation and tint, remembering the
   source at +0xB8. Returns 0 when the class is 0, not loaded, or no moby is free. */
u8 *func_L03_0034BAF0(u8 *source, s32 class_id) {
    u8 *moby;

    if (D_L03_001FC3D0[class_id] == 255) {
        return 0;
    }
    if (class_id == 0) {
        return 0;
    }
    moby = func_003C24B0(class_id, 128);
    if (moby != 0) {
        *(u128_t *)(moby + 16) = *(u128_t *)(source + 16);
        *(u128_t *)(moby + 240) = *(u128_t *)(source + 240);
        *(long *)(moby + 56) = *(long *)(source + 56);
        *(u8 *)(moby + 48) = *(u8 *)(source + 48);
        *(s16 *)(moby + 50) = *(u8 *)(source + 48);
        *(u8 **)(moby + 184) = source;
        *(u8 *)(moby + 49) = 1;
        if (*(s32 *)(moby + 36) != 0) {
            func_003C7C38(moby);
        }
        return moby;
    }
    return 0;
}
/* localdecomp:end func_L03_0034BAF0 */

/* localdecomp:start func_L03_0034BBA0 */
extern s32 func_00382468(s32);
u8 *func_L03_0034BAF0(u8 *a0, s32 a1);

/* from rac4-decomp's func_L01_004BE460, renamed, constants adapted */
void func_L03_0034BBA0(void *moby) {
    char *pvars = *(char **)((char *)moby + 0x68);
    u16 flags;
    s32 first_class;
    s32 second_class;
    flags = *(u16 *)(pvars + 0x152) & 0xFF7F;
    *(u16 *)(pvars + 0x152) = flags;
    if (flags == 0)
        return;
    first_class = *(s32 *)(pvars + 0x154);
    second_class = *(s32 *)(pvars + 0x158);
    if (first_class != -1 && second_class != -1) {
        switch (func_00382468(3)) {
        case 0:
            func_L03_0034BAF0(moby, *(s32 *)(pvars + 0x154));
            break;
        case 2:
            func_L03_0034BAF0(moby, *(s32 *)(pvars + 0x154));
        case 1:
            func_L03_0034BAF0(moby, *(s32 *)(pvars + 0x158));
            break;
        }
    } else if (first_class != -1 && first_class != second_class) {
        func_L03_0034BAF0(moby, first_class);
    } else if (second_class != -1) {
        func_L03_0034BAF0(moby, second_class);
    }
}
/* localdecomp:end func_L03_0034BBA0 */

/* localdecomp:start func_L03_0034BC80 */
extern s32 func_L02_003E6F38(f32, f32, f32);

/* Returns 1 when the x, y and z of two vectors are each equal to within 0.001, otherwise 0. */
long func_L03_0034BC80(f32 *a, f32 *b) {
    long equal = 0;
    if (func_L02_003E6F38(a[0], b[0], 0.001f) && func_L02_003E6F38(a[1], b[1], 0.001f)) {
        s32 t = func_L02_003E6F38(a[2], b[2], 0.001f) != 0;
        equal = t;
    }
    return equal;
}
/* localdecomp:end func_L03_0034BC80 */
