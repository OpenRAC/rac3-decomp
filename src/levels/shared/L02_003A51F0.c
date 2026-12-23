#include "common.h"

/* localdecomp:start func_L02_003A51F0 */
typedef struct {
    s32 trigger_cuboid;
    s32 dest_cuboid;
    s32 destination;
    s32 prompt_kind;
    s32 flythrough;
    s32 walk_cuboid;
} P_003A51F0;

typedef struct {
    u8 p0[0x30];
    u8 v30[0x8];
    f32 f38;
    u8 p3C[0x34];
    u8 v70[0x8];
    f32 f78;
} R_003A51F0;

extern void func_L02_003C5DC0(s32);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_003EC9E0(s32);
extern void func_L01_00511A40(void *, s32, f32);
extern void func_00392DF0(s32, s32);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_0042B068(s32, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_004A3610(u8 *, u8 *);
extern void func_L01_00451F60(s32, s32, s32);
extern s32 func_L01_003ECA10(s32);
extern void func_L02_004D36C0(s32, s32);

extern s32 D_001D545C;
extern u8 *D_001D52FC;
extern u8 D_001A4C60[];
extern u8 D_001426E0[];
extern s32 D_L02_002CF1B0[];
extern u8 *D_L02_001DEA80;
extern f32 D_L02_001DE2D0;

/* Update of a travel trigger. While the hero stands in its cuboid it shows a prompt and, on the
   button press, changes level, starts a camera flythrough, walks the hero to a cuboid, or fades
   out, loads a level chunk and teleports him to the destination cuboid. */
void func_L02_003A51F0(u8 *moby) {
    P_003A51F0 *vars = *(P_003A51F0 **)(moby + 0x68);
    s32 level;

    if (vars->flythrough != -1 && moby[0xBC] == 0) {
        moby[0xBC] = 1;
        func_L02_003C5DC0(vars->flythrough);
    }
    if (moby[0x20] == 0) {
        moby[0x30] = 0xFF;
        if (D_001D545C == 4) {
            if (func_00382380(D_001A4C60, vars->trigger_cuboid, 0)) {
                func_L01_00452560(0, 9, 0xA48, 1, 0, 0, 0);
                if (*(s32 *)(D_001D52FC + 0x1A4) == 0x10 && D_L02_002CF1B0[0] == 9) {
                    func_L01_004450F0(moby, 1, -1);
                }
            }
        } else if (D_001D545C == 8 || D_001D545C == 0x1B || D_001D545C == 0x1C) {
            if (D_001D545C == 8 && vars->destination == 0x1B && D_001426E0[0x17] == 1) {
            } else if (func_00382380(D_001A4C60, vars->trigger_cuboid, 0)) {
                switch (vars->prompt_kind) {
                case 1:
                    break;
                case 0:
                    func_L01_00452560(0, 9, 0xC53, 1, 0, 0, 0);
                    break;
                case 2:
                    func_L01_00452560(0, 9, 0x850, 1, 0, 0, 0);
                    break;
                case 3:
                    func_L01_00452560(0, 9, 0xC54, 1, 0, 0, 0);
                    break;
                default:
                    func_L01_00452560(0, 9, 0x850, 1, 0, 0, 0);
                    break;
                }
                level = D_001D545C;
                if ((level == 0x1B && vars->prompt_kind == 1)
                    || (*(s32 *)(D_001D52FC + 0x1A4) == 0x10 && D_L02_002CF1B0[0] == 9)) {
                    if (vars->dest_cuboid == -1) {
                        if (level == 0x1C && vars->destination == 8) {
                            D_001426E0[0x17] = 1;
                        }
                        if (vars->destination == 0x1B) {
                            D_001426E0[0x17] = 1;
                        }
                        if (vars->flythrough != -1) {
                            func_L01_004450F0(moby, 3, -1);
                            func_L01_003EC9E0(vars->flythrough);
                        } else if (vars->walk_cuboid != -1) {
                            R_003A51F0 *cuboid;
                            func_L01_004450F0(moby, 4, -1);
                            cuboid = (R_003A51F0 *)(D_L02_001DEA80 + (vars->walk_cuboid << 7));
                            func_L01_00511A40(cuboid->v30, 0, cuboid->f78);
                        } else {
                            func_00392DF0(vars->destination, 1);
                        }
                    } else {
                        func_L01_004450F0(moby, 1, -1);
                    }
                }
            }
        } else {
            if (func_00382380(D_001A4C60, vars->trigger_cuboid, 0)) {
                func_L01_004450F0(moby, 1, -1);
            }
        }
    }
    /* State 1 fades out, then moves the hero; state 2 fades back in. */
    if (moby[0x20] == 1) {
        f32 one = 1.0f;
        func_003C4138(&D_L02_001DE2D0, one, 0.040000003f);
        if (D_L02_001DE2D0 == one) {
            D_L02_001DE2D0 = 1.5f;
        }
        if (one <= D_L02_001DE2D0) {
            R_003A51F0 *cuboid;
            func_L01_0042B068(vars->destination, 0);
            cuboid = (R_003A51F0 *)(D_L02_001DEA80 + (vars->dest_cuboid << 7));
            func_L01_004F50C8(cuboid->v30, cuboid->v70, 0, 1);
            func_L01_004A3610(cuboid->v30, cuboid->v70);
            if (D_001D545C == 2 && cuboid->f38 < 50.0f) {
                func_L01_00451F60(0xC7A, -1, 0);
            }
            func_L01_004450F0(moby, 2, -1);
        }
    }
    if (moby[0x20] == 2) {
        f32 zero = 0.0f;
        func_003C4138(&D_L02_001DE2D0, zero, 0.040000003f);
        if (D_L02_001DE2D0 <= zero) {
            D_L02_001DE2D0 = zero;
            func_L01_004450F0(moby, 0, -1);
        }
    }
    /* State 3 waits for the flythrough, state 4 for a timed fade, then both change level. */
    if (moby[0x20] == 3) {
        if (func_L01_003ECA10(vars->flythrough)) {
            func_00392DF0(vars->destination, 1);
        }
    }
    if (moby[0x20] == 4) {
        *(u16 *)(moby + 0x96) += 1;
        if (*(u16 *)(moby + 0x96) == 0x47) {
            func_L02_004D36C0(0x69, 1);
        }
        if (*(u16 *)(moby + 0x96) >= 0x54) {
            func_003C4138(&D_L02_001DE2D0, 1.0f, 0.060000002f);
        }
        if (*(u16 *)(moby + 0x96) == 0x6C) {
            func_00392DF0(vars->destination, 1);
        }
    }
}
/* localdecomp:end func_L02_003A51F0 */
