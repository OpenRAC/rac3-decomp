#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00352E60 (src/levels/shared/L01_003500B8.c). */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x2E8];
    s32 x2E8;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 x2F8;
} TyhrranoidGroupVars;
typedef struct {
    u8 pad0[33];
    u8 x21;
    u8 pad22[104 - 34];
    TyhrranoidGroupVars *x68;
    u8 pad6C[170 - 108];
    s16 xAA;
} TyhrranoidGroupMember;
typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} Class19E1Interface;

typedef struct S_351E18o {
    u8 pad0[0x10];
    s32 x10;
} S_351E18o;
typedef struct S_351E18m {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
    f32 x18;
    u8 pad1c[4];
    u8 x20;
    u8 pad21[3];
    S_351E18o *x24;
    u8 pad28[8];
    u8 x30;
    u8 x31;
    u8 pad32[2];
    u8 x34;
    u8 pad35[0x33];
    struct S_351E18v *x68;
    u8 pad6c[3];
    u8 x6F;
    u8 pad70[0x25];
    u8 x95;
    u8 pad96[2];
    s32 x98;
    u8 pad9c[0x16];
    s16 xB2;
} S_351E18m;

/* localdecomp:start func_L01_00352328 */
typedef int u128_00352E60 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x34];
    u16 x34;
    u8 pad36[0x62];
    s32 x98;
    u8 pad9C[0x0E];
    s16 xAA;
    u8 padAC[0x54];
} TyhrranoidHelperMoby;
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern void path_node_collect(u8 *, u8 *, s32, u8 *);
extern f32 rand_range_signed(f32, f32);
extern void walker_set_params(u8 *, f32, f32, f32, f32);
extern Class19E1Interface *class_vtable_get_kind0(s32, s32);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_sounds_stop(u8 *, s32);
extern s32 level_current_us;
extern u8 *moby_array_base_veldin_us;
extern u8 *moby_array_end_veldin_us;

typedef struct {
    u8 pad0[0x17C];
    f32 f17C, f180, f184, f188, f18C;
    u8 pad190[0x10];
    f32 f1A0;
    u8 pad1A4[5];
    u8 b1A9;
    s16 h1AA;
    u8 pad1AC[0x2C];
    u8 b1D8, b1D9, b1DA, b1DB;
} TyhrranoidMoveSettings;

s32 tyhrranoid_one_eyed_init(S_351E18m *m) {
    u8 *obj = (u8 *)m;
    u8 *p = *(u8 **)(obj + 0x68);
    TyhrranoidMoveSettings *state = (TyhrranoidMoveSettings *)p;
    TyhrranoidHelperMoby *e;
    s32 i;
    s32 k;
    f32 a, b, r;
    Class19E1Interface *t;
    u8 **w;
    u8 *c1;
    u8 *c2;
    if (func_0037E1D8(2)) {
        *(u16 *)(obj + 0x34) |= 0x8000;
    }
    obj[0x30] = 0x40;
    i = 0;
    c1 = p + 0x410;
    c2 = p + 0x3E8;
    r = func_0037E250(1.25f, 1.5f);
    w = (u8 **)(p + 0x3F0);
    *(f32 *)(p + 0x5D4) = r;
    *(f32 *)(obj + 0x2C) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * r;
    *(s16 *)(p + 0x5DC) = 30;
    *(s16 *)(p + 0x5DE) = 0;
    for (k = 7; k >= 0; k--) {
        w[k] = 0;
    }
    for (e = (TyhrranoidHelperMoby *)moby_array_base_veldin_us; (u8 *)e < moby_array_end_veldin_us; e++) {
        if (e->xAA == 0x1BAF || e->xAA == 0x1BBE || e->xAA == 0x1E8D) {
            w[i] = (u8 *)e;
            e->x98 = 0;
            e->x34 = (e->x34 | 0x41) & 0xEFFF;
            moby_sounds_stop((u8 *)e, 1);
            i++;
            if (i >= 8) {
                break;
            }
        }
    }
    if (*(s32 *)(p + 0x240) != 0 && level_current_us == 1) {
        *(s32 *)(p + 0x478) = level_current_us;
    } else {
        *(s32 *)(p + 0x478) = 0;
    }
    *(s32 *)(p + 0x3E8) = 0;
    path_node_collect(obj, c1, 12, c2);
    *(u128_00352E60 *)(p + 0x2F0) = *(u128_00352E60 *)(obj + 0x10);
    *(u128_00352E60 *)(p + 0x310) = *(u128_00352E60 *)(obj + 0x10);
    *(f32 *)(p + 0x308) = rand_range_signed(0.0f, 15.0f) * 0.01745329238474369f;
    p[0x170] = 0x10;
    p[0x1A8] = 4;
    *(f32 *)(p + 0x190) = 0.5f;
    *(f32 *)(p + 0x194) = 0.5f;
    *(f32 *)(p + 0x19C) = 0.15f;
    p[0x1D7] = 1;
    if (func_0037E1D8(2)) {
        p[0x176] = 7;
        p[0x1D3] = 0x11;
        p[0x1D2] = 0xB;
    } else {
        p[0x176] = 8;
        p[0x1D3] = 0x13;
        p[0x1D2] = 0xA;
    }
    state->f17C = 0.25f;
    state->f180 = 0.0166666675f;
    state->f184 = 0.0069444445f;
    state->f188 = 0.00972222257f;
    state->f18C = 0.000555555569f;
    state->b1DA = 4;
    state->b1DB = 0xFF;
    state->b1D8 = 0;
    state->b1D9 = 0;
    state->b1A9 = 1;
    state->f1A0 = m->x18 - 10.0f;
    if (level_current_us == 12) {
        state->h1AA = 0x280B;
    }
    b = 0.5f;
    a = 1.0f;
    *(f32 *)(p + 0x78) = b;
    *(f32 *)(p + 0x7C) = a;
    *(f32 *)(p + 0x70) = 0.4f;
    *(f32 *)(p + 0x74) = 0.25f;
    *(f32 *)(p + 0x80) = 1.39626336f;
    *(f32 *)(p + 0xA0) = 0.34906584f;
    *(f32 *)(p + 0x9C) = 0.00138888892f;
    walker_set_params(obj, 0.00333333341f, 0.0666666701f, 0.00349065871f, 0.104719765f);
    p[0x58] = 0x14;
    p[0x5A] = 0xE;
    if (*(s16 *)(p + 0x34) == 0) {
        *(f32 *)(p + 0x30) = a;
        *(s16 *)(p + 0x34) = 1;
    }
    *(f32 *)(p + 0x40) = b;
    p[0x38] = 0;
    p[0x39] = 1;
    p[0x3E] = 1;
    p[0x5E] = 0;
    p[0x5F] = 0;
    *(s32 *)(p + 0x2E0) = 0;
    *(s16 *)(p + 0x2E4) = 0;
    *(s16 *)(p + 0x2E6) = 0;
    *(s32 *)(p + 0x2E8) = 0;
    *(s32 *)(p + 0x330) = 0;
    if (*(s32 *)(p + 0x47C) != 0) {
        p[0x3F] = 0;
        p[0x64] = 0;
    }
    if (*(f32 *)(p + 0x2DC) < *(f32 *)(p + 0x2D4)) {
        *(f32 *)(p + 0x2DC) = *(f32 *)(p + 0x2D4) + *(f32 *)(p + 0x2D4);
    }
    if (*(s32 *)(p + 0x240) != 0) {
        obj[0x62] = 0;
    }
    if (level_current_us == 1) {
        s32 h = *(s16 *)(obj + 0xB2);
        if (h == 10) {
            obj[0x62] = 0;
        } else if (h == 12 || h == 14 || h == 16 || h == 0x255 || h == 0x256) {
            obj[0x62] = 0;
        }
    }
    if (*(s32 *)(p + 0x240) > 0) {
        t = class_vtable_get_kind0(0x19E1, 0x6C);
        *(s32 *)(p + 0x240) = -1;
        if (obj[0x43] != 0) {
            func_003BE4F0(obj, 0, 0, 0);
        }
        p[0x24E] = 0x11;
        p[0x24F] = 5;
        t->f0(obj);
    } else if (*(s16 *)(p + 0x346) != 0 || *(s32 *)(p + 0x47C) != 0) {
        if (obj[0x43] != 0) {
            func_003BE4F0(obj, 0, 0, 0);
        }
        moby_set_state(obj, 0x12, 7);
        *(u16 *)(obj + 0x34) = (*(u16 *)(obj + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(obj + 0x98) = 0;
        moby_sounds_stop(obj, 1);
        *(s16 *)(p + 0x2E6) = 0xF;
    } else if (*(s16 *)(p + 0x344) != 0) {
        moby_set_state(obj, 0x12, 7);
        *(u16 *)(obj + 0x34) = (*(u16 *)(obj + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(obj + 0x98) = 0;
        moby_sounds_stop(obj, 1);
    } else if (*(s32 *)(p + 0x334) != -1) {
        moby_set_state(obj, 1, 0);
        if (obj[0x43] != 0) {
            func_003BE4F0(obj, 0, func_0037E208(0, 10), 0);
        }
    } else {
        moby_set_state(obj, 4, 1);
        if (obj[0x43] != 3) {
            func_003BE4F0(obj, 3, func_0037E208(0, 10), 0);
        }
        if (*(s32 *)(p + 0x340) != 0) {
            s32 x = func_0037E208(0, 7);
            if (obj[0x43] != 2) {
                func_003BE4F0(obj, 2, x << 1, 0);
            }
            moby_set_state(obj, 2, -1);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00352328 */
