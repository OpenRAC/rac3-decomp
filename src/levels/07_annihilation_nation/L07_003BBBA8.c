#include "common.h"

typedef struct { f32 f0; s16 h4; } P_003BB1F0;

typedef struct S_003BB7A8 {
    u8 pad[0xA4];
    u16 flags;
} S_003BB7A8;

/* declared by functions of L07_003BB360.c, which this file was cut from */
extern s32 func_L07_003A2380_003BB840(s32, s32, s32, s32) __asm__("func_L07_003A2380");

/* localdecomp:start func_L07_003BBBA8 */
#include "vu0.h"

typedef int u128_t_003BBBA8 __attribute__((mode(TI)));

extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern u8 *D_L07_001ECC80[];
extern u8 *D_L07_0021D2C0[];
extern u8 D_L07_001D66B0[8];

extern void func_L07_003BC4D8(void *);
extern void func_L07_003BC6C0(void *);
extern s32 func_L07_003BD078(void *);
extern void func_L07_003BCBE8(void *);
extern void func_L07_003BCDD0(void *);
extern void func_L07_003BCE50(void *);
extern void func_L07_003BCE68(void *);
extern void func_L07_003BCC88(void *);
extern void func_L07_003BCB10(void *, s32);
extern void func_L07_003BD118(void *);
extern void func_L07_003BCC30(void *);
extern void func_L07_003BCD80(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_00409598(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_L03_004497E8(void *, s32, s32, s32);
extern void func_L03_004495A8(void *, s32);
extern s32 func_L06_004591F8(void *, void *, u8);
extern s32 func_L01_0045BDE8(void *, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_0045A748(void *, void *);
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_004443E8(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);

/* Per-frame update of the hovering arena enemy (class 0x19D2 and its variants): setup, damage,
   then states for spawning, following paths, approaching, winding up an attack and exploding on
   death. */
void func_L07_003BBBA8(u8 *moby) {
    u8 *vars;
    vu0_v4 point;
    vu0_v4 rotation;

    if (moby[0x20] == 0) {
        func_L07_003BC4D8(moby);
    }
    func_L07_003BC6C0(moby);
    vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(s16 *)(vars + 0x29E) = (*(s16 *)(vars + 0x29C) * 5 + 2) / 6;
        }
        if (func_L07_003BD078(moby)) {
            if (func_0038CB00(vars + 0x29E)) {
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    case 3: {
        u8 *e;
        s32 n;
        s32 i;
        s32 ok;
        e = D_L07_001DF41C + (*(s32 *)(vars + 0x298) << 8);
        func_0038CF68(&point, e + 0xE0, 0.8f);
        vec_add_ab(&point, e + 0x10, &point);
        n = func_003D4D00(&point, 1, 0.8f, moby, 0);
        ok = 1;
        for (i = 0; i < n; i++) {
            s16 c = *(s16 *)(D_L07_001ECC80[i] + 0xAA);
            if (c == 0x1A85 || c == 0x19D2 || c == 0x1D88) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            qzero(&rotation);
            rotation.z = func_0038D160(*(f32 *)(vars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x224) - *(f32 *)(moby + 0x14));
            func_L01_00409598(moby, &point, &rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            func_L07_003BCBE8(moby);
        }
        break;
    }
    case 4:
        func_L07_003BCDD0(moby);
        if (func_L07_003BD078(moby)) {
            func_L07_003BCC88(moby);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            u8 *q = vars + 0x30;
            *(f32 *)(q + 0x20) = *(f32 *)(vars + 0x2A0) * 0.00040000002f;
            *(f32 *)(q + 0x24) = *(f32 *)(vars + 0x2A0) * 0.00040000002f;
            *(f32 *)(q + 0x28) = *(f32 *)(vars + 0x2A0) * 0.020000001f;
            func_L03_004497E8(moby, *(s32 *)(vars + 0x290), 1, -1);
        }
        func_L07_003BCE50(moby);
        func_L03_004495A8(moby, *(s32 *)(vars + 0x290));
        func_L07_003BCE68(moby);
        if (func_L07_003BD078(moby)) {
            func_L07_003BCC88(moby);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            u8 *q = vars + 0x30;
            u8 *t;
            *(f32 *)(q + 0x20) = *(f32 *)(vars + 0x2A4) * 0.00040000002f;
            *(f32 *)(q + 0x24) = *(f32 *)(vars + 0x2A4) * 0.00040000002f;
            *(f32 *)(q + 0x28) = *(f32 *)(vars + 0x2A4) * 0.020000001f;
            t = D_L07_0021D2C0[*(s32 *)(vars + 0x294)];
            *(u8 **)(q + 0xC4) = t;
            *(u128_t_003BBBA8 *)&point = *(u128_t_003BBBA8 *)(moby + 0x10);
            *(s16 *)(q + 0xC8) = func_L06_004591F8(&point, t, 1);
            *(s16 *)(q + 0xCA) = 0;
        }
        if (func_L07_003BD078(moby)) {
            func_L07_003BCC88(moby);
            break;
        }
        func_L07_003BCE50(moby);
        {
        s32 r = (u8)func_L01_0045BDE8(moby, *(s32 *)(vars + 0x294));
        func_L07_003BCE68(moby);
        if (r) {
            func_L07_003BCBE8(moby);
        }
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            *(s16 *)(vars + 0x29E) = (func_003824E0(0.0f, 0.5f) + 1.0f) * 100.0f;
        }
        func_L07_003BCDD0(moby);
        if (func_L07_003BD078(moby)) {
            func_L07_003BCB10(moby, 8);
        } else if (func_0038CB00(vars + 0x29E)) {
            func_L07_003BCC30(moby);
        }
        break;
    case 9:
        if (func_L01_004561B8(moby)) {
            u8 *q = vars + 0x30;
            u8 *t;
            *(f32 *)(q + 0x20) = *(f32 *)(vars + 0x2A4) * 0.00040000002f;
            *(f32 *)(q + 0x24) = *(f32 *)(vars + 0x2A4) * 0.00040000002f;
            *(f32 *)(q + 0x28) = *(f32 *)(vars + 0x2A4) * 0.020000001f;
            t = D_L07_0021D2C0[*(s32 *)(vars + 0x294)];
            *(u8 **)(q + 0xC4) = t;
            *(u128_t_003BBBA8 *)&point = *(u128_t_003BBBA8 *)(moby + 0x10);
            *(s16 *)(q + 0xC8) = func_L06_004591F8(&point, t, 1);
            *(s16 *)(q + 0xCA) = *(u16 *)t - 1;
        }
        if (!func_L07_003BD078(moby)) {
            func_L07_003BCB10(moby, 8);
            break;
        }
        func_L07_003BCE50(moby);
        {
        s32 r = (u8)func_L01_0045BDE8(moby, *(s32 *)(vars + 0x294));
        func_L07_003BCE68(moby);
        if (r) {
            func_L07_003BCB10(moby, 0xA);
        }
        }
        break;
    case 10:
        if (func_L01_004561B8(moby)) {
            u8 *q = vars + 0x30;
            *(f32 *)(q + 0x20) = 0.024f;
            *(f32 *)(q + 0x28) = 0.6f;
            *(f32 *)(q + 0x24) = 0.024f;
        }
        vec_sub_ba(&point, moby + 0x10, vars + 0x220);
        point.z = 0.0f;
        func_0038CF68(&point, &point, 3.0f);
        vec_add_ba(&point, vars + 0x220, &point);
        func_L07_003BCE50(moby);
        {
        s32 r = func_L01_0045A748(moby, &point);
        func_L07_003BCE68(moby);
        if (r & 0x80) {
            func_L07_003BCB10(moby, 0xB);
        }
        }
        break;
    case 11:
        *(f32 *)(moby + 0xF0) *= 0.97f;
        *(f32 *)(moby + 0xF4) *= 0.97f;
        if (moby[0x60] & 2) {
            func_L07_003BCB10(moby, 0xC);
        }
        break;
    case 12:
        if (func_L01_004561B8(moby)) {
            *(f32 *)(moby + 0x48) = 0.0f;
        }
        *(f32 *)(moby + 0x48) += 0.024f;
        *(f32 *)(moby + 0xF0) *= 0.97f;
        *(f32 *)(moby + 0xF4) *= 0.97f;
        if (*(f32 *)(moby + 0x48) >= 1.0f) {
            *(f32 *)(moby + 0x48) = 1.0f;
            func_L07_003BCB10(moby, 0xD);
        }
        break;
    case 13:
        if (func_L01_004561B8(moby)) {
            u8 *q = vars + 0x30;
            *(f32 *)(q + 0x20) = 0.0016000001f;
            *(f32 *)(q + 0x28) = 0.060000002f;
            *(f32 *)(q + 0x24) = 0.0016000001f;
        }
        *(f32 *)(moby + 0xF0) *= 0.97f;
        *(f32 *)(moby + 0xF4) *= 0.97f;
        func_L01_0045A748(moby, vars + 0x220);
        func_L07_003BD118(moby);
        if (!func_L07_003BD078(moby)) {
            func_L07_003BCC30(moby);
        } else if (func_L01_0040E570(moby + 0x10, vars + 0x220) > 144.0f) {
            func_L07_003BCB10(moby, 0xA);
        }
        break;
    case 14: {
        u8 *pos;
        vu0_v4 *p;
        if (func_L01_004561B8(moby)) {
            *(s16 *)(vars + 0x29E) = 0x19;
        }
        pos = moby + 0x10;
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.50265485f);
        p = &point;
        vec_add_ba(moby + 0x10, moby + 0x10, vars + 0xD0);
        *(u128_t_003BBBA8 *)p = *(u128_t_003BBBA8 *)(moby + 0x10);
        point.z += 0.8f;
        if (func_0038CB00(vars + 0x29E) || func_L01_003FB640(p, 0, moby, 0.9f)) {
            func_L01_003303B8(pos, 0, 5, 10, 10, 3, 0x14, 0, 0.3f, 0.0f, vars[0x135], 1.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_00451FE0(moby, 0x1F, D_L07_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                              -1.0f, -1.0f, 1.0f, 1.0f);
            func_L01_004443E8(moby, 0, 3);
            func_L07_003BCD80(moby);
            func_003A52A0(2, 0, moby);
        }
        break;
    }
    }
}
/* localdecomp:end func_L07_003BBBA8 */
