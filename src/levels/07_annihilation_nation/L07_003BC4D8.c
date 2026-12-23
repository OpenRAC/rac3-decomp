#include "common.h"

typedef struct { f32 f0; s16 h4; } P_003BB1F0;

typedef struct S_003BB7A8 {
    u8 pad[0xA4];
    u16 flags;
} S_003BB7A8;

/* declared by functions of L07_003BB360.c, which this file was cut from */
extern s32 func_L07_003A2380_003BB840(s32, s32, s32, s32) __asm__("func_L07_003A2380");

/* localdecomp:start func_L07_003BC4D8 */
typedef int Q_003BC4D8 __attribute__((mode(TI)));
extern void func_L01_00445F40(void *, s32);
extern s32 func_L07_003C1AF8(void);
extern f32 func_L07_003C1B40(s32);
extern void func_L01_00446058(void *, s32, s32);
extern void func_L07_003BCD80(void *);
/* localdecomp:start func_L07_003BC4D8 */
/* Sets up the hovering enemy: class 0x19D2, stats scaled by the challenge mode, saved spawn
   transform and walker tuning, then resets it. */
void func_L07_003BC4D8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *stats;
    u8 *walker;
    u8 *hit_config;
    s32 arena_mode;
    f32 scale;
    func_L01_00445F40(moby, 0x19D2);
    stats = vars + 0x120;
    arena_mode = func_L07_003C1AF8();
    scale = func_L07_003C1B40(arena_mode);
    *(s16 *)(stats + 4) = (s16)(*(s16 *)(vars + 0x124) * scale);
    *(f32 *)(vars + 0x120) = *(s16 *)(stats + 4);
    stats[0x14] = (u8)(vars[0x134] * scale);
    stats[0x15] = (u8)(vars[0x135] * scale);
    stats[0x16] = (u8)(vars[0x136] * scale);
    if (arena_mode == 1 || arena_mode == 3) func_L01_00446058(moby, 0x1D88, 0x19D2);
    stats[0x28] = 20;
    stats[0x2A] = 14;
    *(f32 *)(stats + 0x10) = 0.25f;
    stats[9] = 0;
    *(Q_003BC4D8 *)(vars + 0x240) = *(Q_003BC4D8 *)(moby + 0x10);
    *(Q_003BC4D8 *)(vars + 0x250) = *(Q_003BC4D8 *)(moby + 0xF0);
    hit_config = vars + 0x160;
    hit_config[0x10] = 7;
    hit_config[0x48] = 255;
    hit_config[0x11] = 255;
    hit_config[0x12] = 255;
    walker = vars + 0x30;
    *(f32 *)(vars + 0x30) = 0.8f;
    *(u32 *)(walker + 0x38) |= 0x404;
    *(f32 *)(walker + 4) = -0.3f;
    *(f32 *)(walker + 0x34) = 0.3f;
    *(f32 *)(walker + 0x2C) = 0.003920000046491623f;
    *(f32 *)(walker + 0xB4) = 0.1256637126f;
    *(f32 *)(walker + 0x14) = 0.005026548635214567f;
    *(f32 *)(walker + 0x18) = 0.005026548635214567f;
    *(s32 *)(walker + 0xEC) = 0;
    moby[0x62] = 0;
    func_L07_003BCD80(moby);
}
/* localdecomp:end func_L07_003BC4D8 */
/* localdecomp:end func_L07_003BC4D8 */

/* localdecomp:start func_L07_003BC6C0 */
extern u8 D_L07_001E1EC0[];
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
extern s32 D_L07_001DEF40;
__asm__(".extern D_L07_001DEF40, 16");
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L07_003BCB10(void *, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_L07_003BCD80(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Handles the hovering enemy's hits, death, infection and target search each frame. A killing
   hit with a knockback direction sends it flying (state 14); otherwise it explodes at once. */
void func_L07_003BC6C0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *push;
    f32 pitch;
    f32 yaw;
    s32 ia;
    f32 fa;

    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L07_001E1EC0, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    hit = func_L01_00447490(moby, 0x10000, 0);
    if (func_L01_00452FB0(moby, vars + 0x160, 0, 0, 0) != 0) {
        if (hit != 0) {
            push = hit + 0x10;
            if (0.0f < func_0038CE68(push, push)) {
                pitch = -func_0038D160(func_0038CED8(push), *(f32 *)(hit + 0x18));
                if (pitch > 0.34906584f) {
                    pitch = 0.34906584f;
                } else if (pitch < 0.0f) {
                    pitch = 0.0f;
                }
                yaw = func_0038D160(*(f32 *)(hit + 0x10), *(f32 *)(hit + 0x14));
                func_00382760(vars + 0xD0, 1.2f, yaw, pitch);
                func_L07_003BCB10(moby, 0xE);
                return;
            }
        }
        func_L01_003303B8(moby + 0x10, 0, 5, 10, 10, 3, 20, 0, 0.3f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L01_00451FE0(moby, 0x1F, D_L07_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_004443E8(moby, 0, 3);
        func_L07_003BCD80(moby);
        return;
    }
    if (vars[0x14E] != 0 || vars[0x150] != 0 || vars[0x12E] == 2) {
        func_L01_004443E8(moby, 0, 3);
        func_L07_003BCD80(moby);
        return;
    }
    func_L01_00452860(moby, vars + 0x120, 0);
    if (vars[0x14F] != 0) {
        func_L01_00456BD0(moby, 5);
        if ((D_L07_001DEF40 & 0xF) == (((s32)moby >> 8) & 0xF)) {
            ia = moby[0x20] >= 7 ? *(s32 *)(vars + 0x288) : *(s32 *)(vars + 0x280);
            fa = moby[0x20] >= 7 ? *(f32 *)(vars + 0x28C) : *(f32 *)(vars + 0x284);
            func_L01_00456C98(moby, ia, 0, 0, 0, 0, 3, 0, 0, 0, fa, 10.0f, 1.0f);
        }
    } else {
        func_L01_00456BD0(moby, 3);
        if ((D_L07_001DEF40 & 0xF) == (((s32)moby >> 8) & 0xF)) {
            ia = moby[0x20] >= 7 ? *(s32 *)(vars + 0x288) : *(s32 *)(vars + 0x280);
            fa = moby[0x20] >= 7 ? *(f32 *)(vars + 0x28C) : *(f32 *)(vars + 0x284);
            func_L01_00456C98(moby, ia, 0, 0, 0, 0, 1, 0, 0, 0, fa, 10.0f, 1.0f);
        }
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L07_001E1EC0, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L07_003BC6C0 */

/* localdecomp:start func_L07_003BCB10 */
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Sets the hovering enemy's state and starts the matching animation. */
void func_L07_003BCB10(void *moby, s32 state) {
    switch (state) {
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        if (((u8 *)moby)[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        break;
    case 11:
        if (((u8 *)moby)[0x43] != 1) func_003C3A10(moby, 1, 0, 7);
        break;
    case 12:
        if (((u8 *)moby)[0x43] != 3) func_003C3A10(moby, 3, 0, 7);
        break;
    case 13: case 14:
        if (((u8 *)moby)[0x43] != 3) func_003C3A10(moby, 3, 0, 7);
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_003BCB10 */
