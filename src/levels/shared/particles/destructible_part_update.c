#include "common.h"

/* localdecomp:start func_L41_0041BDD0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0041BDD0;
typedef struct { u8 b[8]; } B8_0041BDD0;
typedef struct { s32 f0; f32 f4; s32 f8; s32 fC; } V_0041BDD0;
typedef struct {
    u8 p0[0x20]; u8 b20;
    u8 p21[0x2C - 0x21]; f32 f2C;
    u8 b30; u8 p31; s16 h32; u16 h34;
    u8 p36[0x68 - 0x36]; V_0041BDD0 *vars;
    u8 p6C[0xA8 - 0x6C]; u8 bA8;
    u8 pA9[0xC0 - 0xA9]; u8 fC0[0x10];
} M_0041BDD0;

extern V4_0041BDD0 D_L41_00242930 __attribute__((section(".sdata")));
extern B8_0041BDD0 D_L41_00247778[];
extern B8_0041BDD0 D_L41_00247780[];
extern s32 D_001A5DF8[];
extern s32 D_001D5BCC_sda;
__asm__(".extern D_001D5BCC_sda, 4");
extern void func_L41_0048B4B8(M_0041BDD0 *, s32);
extern M_0041BDD0 *func_L41_0041C1E8(M_0041BDD0 *);
extern s32 func_L03_003FB6C8(void *, void *, s32);
extern void func_L41_0041B858(M_0041BDD0 *);
extern void func_L41_0041BAF8(void *, s32, u32, f32);
extern void func_L41_0041C170(void *, s32);
extern void func_L40_004C5C78(s32, s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_004398C8(void *, s32, void *);
extern void func_L41_0041B9C8(void *, s32, f32, f32, f32);
extern void func_L41_00491978(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_L40_004897A8(void *, s32);
extern void func_003C2880(void *);

/* destructible_part_update: update of one destructible machine part: state 0 sets it up (state 1, hidden flags, health at pVar +0x4) and hooks its light. While alive it reads the hits it takes (destructible_hit_get): damage taken off the health, a spark burst for big hits and puffs, and at 0 health func_L41_0041C170 destroys it.
 * Once the timer in pVar +0x0 is due it plays the level's break sound (0x11 to 0x13 by level), puffs smoke at three of its points, throws debris (func_L41_00491978), clears its light and removes itself.
 * @param moby the machine part */
void func_L41_0041BDD0(M_0041BDD0 *moby) {
    V_0041BDD0 *vars = moby->vars;
    M_0041BDD0 *hit;
    s32 flag;
    s32 id;
    B8_0041BDD0 a;
    B8_0041BDD0 b;
    V4_0041BDD0 pts[2];
    V4_0041BDD0 point;

    if (moby->b20 == 0) {
        vars->f0 = -1;
        moby->b20 = 1;
        moby->b30 = 0xFF;
        moby->h32 = 0xFF;
        moby->h34 |= 0x4041;
        vars->f8 = 0;
        func_L41_0048B4B8(moby, vars->fC);
    }
    if (vars->f0 == -1) {
        flag = 0;
        hit = func_L41_0041C1E8(moby);
        if (vars->f8 > 0) {
            vars->f8--;
        }
        if (hit != 0 && vars->f8 == 0) {
            vars->f8 = 0x19;
            vars->f4 = vars->f4 - hit->f2C;
            if (func_L03_003FB6C8(&D_L41_00242930, hit, 0x10) == 0) {
                if (hit->f2C >= 8.0f) {
                    func_L41_0041B858(moby);
                }
                func_L41_0041BAF8(hit, 0x14, 0x80555E6A, 1.0f);
            }
            if (vars->f4 <= 0.0f) {
                vars->f4 = 0.0f;
                flag = 1;
            }
        }
        moby->bA8 = 0xFF;
        if (flag) {
            func_L41_0041C170(moby, 0xFA);
        }
    }
    if (vars->f0 >= 0 && vars->f0 < D_001A5DF8[0]) {
        a = D_L41_00247778[0];
        b = D_L41_00247780[0];
        id = -1;
        switch (D_001D5BCC_sda) {
        case 0x29:
        case 0x33:
            id = 0x13;
            break;
        case 0x2A:
        case 0x34:
            id = 0x12;
            break;
        case 0x2D:
        case 0x37:
            id = 0x11;
            break;
        }
        if (id != -1) {
            func_L40_004C5C78(id, 0, moby, 0);
        }
        func_0038CE20(&pts[0], moby->fC0, -3.0f);
        func_0038CE20(&pts[1], moby->fC0, -6.0f);
        func_L01_004398C8(moby, 0, &point);
        func_L41_0041B9C8(&point, 5, 1.0f, 4.0f, 12.0f);
        func_L41_0041BAF8(&point, 0x14, 0x80555E6A, 1.5f);
        func_L01_004398C8(moby, 1, &point);
        func_L41_0041B9C8(&point, 5, 1.0f, 8.0f, 12.0f);
        func_L41_0041BAF8(&point, 0x14, 0x80555E6A, 1.5f);
        func_L01_004398C8(moby, 2, &point);
        func_L41_0041B9C8(&point, 5, 1.0f, 4.0f, 12.0f);
        func_L41_0041BAF8(&point, 0x14, 0x80555E6A, 1.5f);
        func_L41_00491978(moby, pts, &b, &a, 0xFFFF, -1, -1, 1, 0xFFFF, 0xFF, 0);
        func_L40_004897A8(moby, vars->fC);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L41_0041BDD0 */
