#include "common.h"

/* localdecomp:start func_L07_003BCDD0 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);

/* Bobs the moby up and down: removes last frame's offset from its height, advances the phase and
   adds a new offset of up to 0.2 units. */
void func_L07_003BCDD0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 phase;
    f32 offset;

    *(f32 *)(moby + 0x18) -= *(f32 *)(vars + 0x2AC);
    phase = func_0038DAB8(*(f32 *)(vars + 0x2A8), 0.12566371f);
    *(f32 *)(vars + 0x2A8) = phase;
    offset = func_0038D0B0(phase) * 0.2f;
    *(f32 *)(vars + 0x2AC) = offset;
    *(f32 *)(moby + 0x18) += offset;
}
/* localdecomp:end func_L07_003BCDD0 */

/* localdecomp:start func_L07_003BCE50 */
/* Takes the bob offset back off the moby's height, before it is moved. */
void func_L07_003BCE50(void *moby) {
    *(f32 *)((u8 *)moby + 0x18) = (f32) ((*(f32 *)((u8 *)moby + 0x18)) - (*(f32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x2AC)));
}
/* localdecomp:end func_L07_003BCE50 */

/* localdecomp:start func_L07_003BCE68 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_L07_003BCEE8(void *, void *, f32);
/* Advances the bob and adds it back to the height, then banks the moby from its velocity. */
void func_L07_003BCE68(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 phase = func_0038DAB8(*(f32 *)(vars + 0x2A8), 0.12566371f);
    f32 offset;
    *(f32 *)(vars + 0x2A8) = phase;
    offset = func_0038D0B0(phase) * 0.2f;
    *(f32 *)(vars + 0x2AC) = offset;
    *(f32 *)(moby + 0x18) += offset;
    func_L07_003BCEE8(moby, vars + 0xD0, *(f32 *)(vars + 0xE4));
}
/* localdecomp:end func_L07_003BCE68 */

/* localdecomp:start func_L07_003BCEE8 */
extern f32 func_0038CE68(void *, void *);

/* Eases the moby's x and y rotation toward lean angles of up to 20 degrees taken from how
   velocity lies along the moby's axes; t also tips the x rotation. */
void func_L07_003BCEE8(void *moby_arg, void *velocity, f32 t) {
    u8 *moby = (u8 *)moby_arg;
    f32 lean_x;
    f32 along_side;
    f32 along_forward;
    f32 lean_y;

    *(f32 *)(moby + 0xF0) -= t * 0.2f * 1.164f;
    along_side = func_0038CE68(velocity, moby + 0xD0) / 0.6f;
    if (along_side < 1.0f) {
        lean_x = func_0038CE68(velocity, moby + 0xD0) / 0.6f * -0.34906584f;
    } else {
        lean_x = -0.34906584f;
    }
    *(f32 *)(moby + 0xF0) = *(f32 *)(moby + 0xF0) * 0.9640000462532043f + lean_x * 0.035999953746795654f;
    along_forward = func_0038CE68(velocity, moby + 0xC0) / 0.6f;
    if (along_forward < 1.0f) {
        lean_y = func_0038CE68(velocity, moby + 0xC0) / 0.6f * 0.34906584f;
    } else {
        lean_y = 0.34906584f;
    }
    *(f32 *)(moby + 0xF4) = *(f32 *)(moby + 0xF4) * 0.9640000462532043f + lean_y * 0.035999953746795654f;
}
/* localdecomp:end func_L07_003BCEE8 */

/* localdecomp:start func_L07_003BD078 */
extern s32 D_001DF41C;
s32 func_L07_003BAC58(s32);
s32 func_L07_003BADA8(s32);
s32 func_L07_003BAF28(void *);

/* Returns whether the hovering enemy may attack: it has a target, the moby and group it waits on
   are done, and its queue place is below its limit. */
s32 func_L07_003BD078(void *moby) {
    u8 *vars;
    s32 slot;

    vars = *(u8 **)((u8 *)moby + 0x68);
    if (*(s16 *)(vars + 0x234) == 0) {
        return 0;
    }
    if (*(s32 *)(vars + 0x278) != -1) {
        if (func_L07_003BAC58(D_001DF41C + (*(s32 *)(vars + 0x278) << 8)) == 0) {
            return 0;
        }
    }
    if (*(s32 *)(vars + 0x27C) != -1) {
        if (func_L07_003BADA8(*(s32 *)(vars + 0x27C)) == 0) {
            return 0;
        }
    }
    slot = func_L07_003BAF28(moby);
    *(s16 *)(vars + 0x260) = slot;
    return (s16)slot < *(s16 *)(vars + 0x262);
}
/* localdecomp:end func_L07_003BD078 */

/* localdecomp:start func_L07_003BD118 */
/* The callee's own parameters are (f32, f32, f32, void *, s32, s32, s32, s32, s32);
 * this ABI-equivalent order gives retail's argument moves here. */
extern s32 func_L01_004468C8(void *, s32, f32, s32, f32, f32, s32, s32, s32);

/* Deals the enemy's contact damage at joints 0 and 1, with an extra flag while infected. */
void func_L07_003BD118(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 damage_flags = *(u8 *)(vars + 0x14F) != 0 ? 0x10001 : 1;

    func_L01_004468C8(moby, 0, 0.17f, damage_flags, (f32)*(u8 *)(vars + 0x134), 1.0f, 0, 1, 0);
    func_L01_004468C8(moby, 1, 0.17f, damage_flags, (f32)*(u8 *)(vars + 0x134), 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003BD118 */

/* localdecomp:start func_L07_003BD1E8 */
#include "vu0.h"
typedef int Quad_003BD1E8 __attribute__((mode(TI)));
extern u8 *D_L07_001DF41C;
extern u8 *D_L07_001DF500;
extern s32 *D_L07_0021D2C0[];

/* Per-frame update of the bladed arena enemy (class 0x19BE and its variants): setup and damage,
   then states for spawning, following paths, waiting, closing in, swinging its blades and attack
   runs. */
void func_L07_003BD1E8(u8 *moby) {
    extern void func_L07_003BD9D0(u8 *);
    extern void func_L07_003BDC08(u8 *);
    extern void func_L07_003BDFB8(u8 *, f32 *);
    extern s32 func_L07_003BE570(void *);
    extern void func_L07_003BE3A8(void *, s32);
    extern void func_L07_003BE5F8(void *);
    extern void func_L07_003BE678(void *);
    extern void func_L07_003BE6C0(char *);
    extern void func_L07_003BE708(void *);
    extern void func_L07_003BE750(void *);
    extern void func_L07_003BE7C8(void *);
    extern void func_L07_003BE818(void *);
    extern void func_L07_003BE870(u8 *);
    extern void func_L07_003BE9B8(u8 *);
    extern void func_L07_003BEAC0(void *);
    extern s32 func_L01_004561B8(u8 *);
    extern s32 func_0038CB00(void *);
    extern void func_L01_00409598(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
    extern s32 func_L06_004591F8(void *, s32 *, s32);
    extern s32 func_L01_0045BDE8(void *, s32);
    extern s32 func_L01_0045A9F0(void *);
    extern s32 func_L01_00454370(void *, void *);
    extern s32 func_L01_0045A748(void *, void *);
    extern f32 func_L01_0040E570(void *, void *);
    extern f32 func_L01_004395E0(void *);
    extern void func_L01_00404808(void (*)(void *), void *);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_00382538(void);
    u8 *vars;
    union { Quad_003BD1E8 q; vu0_v4 v; } old_position;
    union { Quad_003BD1E8 q; vu0_v4 v; } point;
    f32 d;

    if (moby[0x20] == 0) {
        func_L07_003BD9D0(moby);
    }
    func_L07_003BDC08(moby);
    old_position.q = *(Quad_003BD1E8 *)(moby + 0x10);
    vars = *(u8 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            *(s16 *)(vars + 0x4F6) = (*(s16 *)(vars + 0x4F4) * 5 + 2) / 6;
        }
        if (func_L07_003BE570(moby) != 0) {
            if (func_0038CB00(vars + 0x4F6) != 0) {
                func_L07_003BE3A8(moby, 3);
            }
        }
        break;
    case 3: {
        u8 *base = D_L07_001DF41C + (*(s32 *)(vars + 0x3AC) << 8);
        func_L01_00409598(moby, base + 0x10, base + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
        func_L07_003BE5F8(moby);
        break;
    }
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            s32 *p = D_L07_0021D2C0[*(s32 *)(vars + 0x398)];
            s32 v;
            *(s32 **)(vars + 0x214) = p;
            point.q = *(Quad_003BD1E8 *)(moby + 0x10);
            v = func_L06_004591F8(&point, p, 0);
            *(s16 *)(vars + 0x218) = v;
            if ((p[0] >> 1) < (s16)v) {
                *(s16 *)(vars + 0x21A) = 0;
            } else {
                *(s16 *)(vars + 0x21A) = *(u16 *)p - 1;
            }
        }
        if (func_L07_003BE570(moby) != 0) {
            func_L07_003BE3A8(moby, 0xA);
        } else if (func_L01_0045BDE8(moby, *(s32 *)(vars + 0x398)) != 0) {
            func_L07_003BE3A8(moby, 4);
        }
        break;
    case 5:
        func_L01_0045A9F0(moby);
        if (func_L07_003BE570(moby) != 0) {
            func_L07_003BE3A8(moby, 0xA);
        }
        break;
    case 10:
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) {
            func_L07_003BE708(moby);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0) {
            s32 *p = D_L07_0021D2C0[*(s32 *)(vars + 0x39C)];
            s32 v;
            *(s32 **)(vars + 0x214) = p;
            point.q = *(Quad_003BD1E8 *)(moby + 0x10);
            v = func_L06_004591F8(&point, p, 1);
            *(s16 *)(vars + 0x218) = v;
            *(s16 *)(vars + 0x21A) = 0;
        }
        if (func_L07_003BE570(moby) != 0) {
            func_L07_003BE3A8(moby, 0xB);
        } else if (func_L01_0045BDE8(moby, *(s32 *)(vars + 0x39C)) != 0) {
            func_L07_003BE678(moby);
        }
        break;
    case 7:
        if (func_L07_003BE570(moby) != 0) {
            func_L07_003BE818(moby);
        }
        break;
    case 8:
        func_L01_0045A9F0(moby);
        if ((func_L01_00454370(moby, vars + 0x70) & 2) != 0) {
            if (*(long *)(vars + 0x3A0) == -1) {
                func_L07_003BE3A8(moby, 9);
            } else {
                func_L07_003BE818(moby);
            }
        }
        break;
    case 9:
        if (func_L01_004561B8(moby) != 0) {
            *(s16 *)(vars + 0x4F6) = 0xFA;
        }
        if (func_L07_003BE570(moby) != 0) {
            func_L07_003BE708(moby);
        } else if (func_0038CB00(vars + 0x4F6) != 0) {
            func_L07_003BE6C0(moby);
        }
        break;
    case 11:
        if (func_L01_004561B8(moby) != 0) {
            s32 *p = D_L07_0021D2C0[*(s32 *)(vars + 0x39C)];
            s32 v;
            *(s32 **)(vars + 0x214) = p;
            point.q = *(Quad_003BD1E8 *)(moby + 0x10);
            v = func_L06_004591F8(&point, p, 1);
            *(s16 *)(vars + 0x218) = v;
            *(s16 *)(vars + 0x21A) = *(u16 *)p - 1;
        }
        if (func_L07_003BE570(moby) == 0) {
            func_L07_003BE3A8(moby, 9);
        } else if (func_L01_0045BDE8(moby, *(s32 *)(vars + 0x39C)) != 0) {
            func_L07_003BE3A8(moby, 0xC);
        }
        break;
    case 12:
        if (func_L01_004561B8(moby) != 0) {
            u8 *q = vars + 0x150;
            *(u32 *)(q + 0x38) |= 0x10;
        }
        func_L01_0045A748(moby, vars + 0x130);
        if (func_L07_003BE570(moby) == 0) {
            func_L07_003BE3A8(moby, 9);
        } else if (func_0038CB00(vars + 0x4F8) != 0) {
            d = func_L01_0040E570(moby + 0x10, vars + 0x130);
            if (d < 6.25f) {
                func_L07_003BE750(moby);
            }
        }
        break;
    case 13:
    case 14:
        func_L01_0045A9F0(moby);
        d = func_L01_004395E0(moby);
        if (d > 10.0f) {
            *(u16 *)(vars + 0x4F6) += 1;
            if (*(u16 *)(vars + 0x4F6) % 2 == 0) {
                func_L07_003BE9B8(moby);
            }
            func_L01_00404808(func_L07_003BEAC0, moby);
        }
        if (d > 13.0f && d < 16.0f) {
            func_L07_003BE870(moby);
        }
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) {
            func_L07_003BE7C8(moby);
        }
        break;
    case 15:
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) {
            func_L07_003BE3A8(moby, 0xC);
        }
        break;
    case 16:
        if (func_L01_004561B8(moby) != 0) {
            u8 *q = vars + 0x150;
            s32 *p;
            s32 v;

            *(u32 *)(q + 0x38) |= 0x10;
            *(f32 *)(q + 0x20) = 0.003200000151991844f;
            *(f32 *)(q + 0x28) = 0.10000000894069672f;
            *(f32 *)(q + 0x14) = 0.005026548635214567f;
            *(f32 *)(q + 0x24) = 0.003200000151991844f;
            *(f32 *)(q + 0x1C) = 0.12566371262073517f;
            *(f32 *)(q + 0x18) = 0.005026548635214567f;
            p = D_L07_0021D2C0[*(s32 *)(vars + 0x3A0)];
            *(s32 **)(vars + 0x214) = p;
            point.q = *(Quad_003BD1E8 *)(moby + 0x10);
            v = func_L06_004591F8(&point, p, 0);
            *(s16 *)(vars + 0x218) = v;
            if ((p[0] >> 1) < (s16)v) {
                *(s16 *)(vars + 0x21A) = 0;
            } else {
                *(s16 *)(vars + 0x21A) = *(u16 *)p - 1;
            }
        }
        if (func_L07_003BE570(moby) != 0) {
            *(u16 *)(vars + 0x4F6) += 1;
            if (*(u16 *)(vars + 0x4F6) % 2 == 0) {
                func_L07_003BE9B8(moby);
            }
            func_L01_00404808(func_L07_003BEAC0, moby);
            func_L07_003BE870(moby);
            if (func_L01_0045BDE8(moby, *(s32 *)(vars + 0x3A0)) != 0) {
                func_L07_003BE3A8(moby, 0x10);
            }
        } else {
            func_L07_003BE3A8(moby, 7);
        }
        break;
    case 17:
        if (func_L01_004561B8(moby) != 0) {
            u8 *q = vars + 0x150;
            f32 ang;
            *(u32 *)(q + 0x38) |= 0x10;
            *(f32 *)(q + 0x20) = 0.20000000298023224f;
            *(f32 *)(q + 0x28) = 0.20000001788139343f;
            *(f32 *)(q + 0x14) = 0.010053097270429134f;
            *(f32 *)(q + 0x24) = 0.20000000298023224f;
            *(f32 *)(q + 0x1C) = 0.5026548504829407f;
            *(f32 *)(q + 0x18) = 0.010053097270429134f;
            ang = func_00382538();
            point.v.x = func_0038D098(ang) * *(f32 *)(vars + 0x3A8);
            point.v.y = func_0038D0B0(ang) * *(f32 *)(vars + 0x3A8);
            point.v.z = 0.0f;
            vec_add_ba((vu0_v4 *)(vars + 0x360), (vu0_v4 *)(D_L07_001DF500 + (*(s32 *)(vars + 0x3A4) << 7) + 0x30), &point.v);
        }
        if (func_L07_003BE570(moby) != 0) {
            *(u16 *)(vars + 0x4F6) += 1;
            if (*(u16 *)(vars + 0x4F6) % 2 == 0) {
                func_L07_003BE9B8(moby);
            }
            func_L01_00404808(func_L07_003BEAC0, moby);
            func_L07_003BE870(moby);
            if ((func_L01_0045A748(moby, vars + 0x360) & 0x80) != 0) {
                func_L07_003BE3A8(moby, 0x11);
            }
        } else {
            func_L07_003BE3A8(moby, 7);
        }
        break;
    case 1:
    default:
        break;
    }
    func_L07_003BDFB8(moby, (f32 *)&old_position);
}
/* localdecomp:end func_L07_003BD1E8 */

/* localdecomp:start func_L07_003BD9D0 */
typedef int u128_t __attribute__((mode(TI)));
extern void func_L01_00445F40(u8 *moby, s32 class_id);
extern s32 func_L07_003C1AF8(void);
extern f32 func_L07_003C1B40(s32);
extern void func_L01_00446058(void *, s32, s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L07_003BE368(char *);

/* Initialises the walker class, tuning constants and saved transform. */
void func_L07_003BD9D0(u8 *moby) {
    u8 *vars;
    u8 *stats;
    u8 *hit_config;
    s32 arena_mode;
    f32 mode_scale;

    vars = *(u8 **)(moby + 0x68);
    func_L01_00445F40(moby, 0x19BE);
    stats = vars + 0x30;
    arena_mode = func_L07_003C1AF8();
    mode_scale = func_L07_003C1B40(arena_mode);
    *(s16 *)(stats + 4) = (f32)*(s16 *)(vars + 0x34) * mode_scale;
    *(f32 *)(vars + 0x30) = (f32)*(s16 *)(stats + 4);
    stats[0x14] = (f32)vars[0x44] * mode_scale;
    stats[0x15] = (f32)vars[0x45] * mode_scale;
    stats[0x16] = (f32)vars[0x46] * mode_scale;
    if (arena_mode == 1 || arena_mode == 3) {
        func_L01_00446058(moby, 0x1D89, 0x19BE);
    }
    stats[0x28] = 0x14; stats[0x2A] = 0xE; *(f32 *)(stats + 0x10) = 1.0f; stats[0xF] = 0; stats[9] = 0;
    hit_config = vars + 0x70;
    hit_config[0x48] = 0xFF; hit_config[0x10] = 8; *(f32 *)(hit_config + 0x3C) = 0.15f; *(f32 *)(hit_config + 0x58) = 0.35f; *(f32 *)(hit_config + 0x30) = 1.0f; *(f32 *)(hit_config + 0x34) = 0.5f; *(f32 *)(hit_config + 0xB0) = 1.0f; *(f32 *)(hit_config + 0x5C) = 0.5f; *(s32 *)(hit_config + 0xA8) = 0; hit_config[0x77] = 1;
    *(f32 *)(vars + 0x150) = 1.0f; *(f32 *)(vars + 0x154) = 0.3f; *(f32 *)(vars + 0x160) = 1.5707964f; *(f32 *)(vars + 0x180) = 0.2443461f; *(f32 *)(vars + 0x17C) = 0.00392000005f; *(s32 *)(vars + 0x23C) = 0; *(f32 *)(vars + 0x158) = 0.5f; *(f32 *)(vars + 0x15C) = 0.5f; *(f32 *)(vars + 0x184) = 0.5f; *(s16 *)(vars + 0x4F6) = 0;
    *(u128_t *)(vars + 0x340) = *(u128_t *)(moby + 0x10);
    *(u128_t *)(vars + 0x350) = *(u128_t *)(moby + 0xF0);
    func_L01_0045BD78(moby, 0.002000000095f, 0.100000009f, 0.00502654864f, 0.125663713f);
    func_L07_003BE368((char *)moby);
}
/* localdecomp:end func_L07_003BD9D0 */

/* localdecomp:start func_L07_003BDC08 */
#include "vu0.h"
typedef int Quad_003BDC08 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_003BDC08;
extern u8 D_L07_001D66B0_003BDC08[] __attribute__((section(".sdata")));
extern u8 D_L07_001E1EC0_003BDC08[];
/* Handles the bladed enemy's hits, death, infection, target search and joint scaling each frame. */
void func_L07_003BDC08(u8 *moby)
{
    extern s32 func_L01_00452FB0(void *,void *,s32,s32,s32);
    extern s32 func_L01_003303B8(void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32);
    extern void func_L01_00451FE0(void *,s32,void *,f32,f32,f32,f32,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32);
    extern void func_L01_004443E8(void *,s32,s32);
    extern void func_L07_003BE368(char *);
    extern void func_003A52A0(s32,s32,void *);
    extern void func_L01_00446A70(void *,void *,s32,void *,void *,f32);
    extern s32 func_L01_00452860(void *,void *,s32);
    extern void func_L01_00456BD0(void *,s32);
    extern void func_L01_00456C98(void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32);
    extern void func_L07_004522E8(void *,s32,void *,f32);
    extern f32 func_L01_0040E548(void *,void *);
    extern void func_L01_004472C0(void *);
    u8 *vars = *(u8 **)(moby+0x68);
    Vec_003BDC08 position;
    s32 target_id;
    f32 speed;
    if (func_L01_00452FB0(moby,vars+0x70,0,0,0)) {
        *(s32 *)(vars+0x188) &= ~0x10;
    }
    if (*(f32 *)(vars+0x30) <= 0.0f) {
        position = *(Vec_003BDC08 *)(moby+0x10);
        position.z += *(f32 *)(vars+0x40);
        func_L01_003303B8(&position,0,10,5,4,10,15,0,
            0,0,0,0,0,1,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,
            0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0,
            0.5f,0.0f,0.0f,2.0f);
        func_L01_00451FE0(moby,0x7FFF,D_L07_001D66B0_003BDC08,3.0f,6.0f,3.0f,6.0f,
            0xFF,0xB4,0,0,0x23,0,3,-1.0f,-1.0f,1.0f,1.0f);
        func_L01_004443E8(moby,0,3);
        func_L07_003BE368((char *)moby);
        func_003A52A0(8,0,moby);
        return;
    }
    if (*(s32 *)(vars+0x228)==1 || *(s32 *)(vars+0x228)==11) {
        qzero(&position);
        func_L01_00446A70(moby,moby,0x10000,&position,&position,(f32)*(s16 *)(vars+0x34));
    } else if (vars[0x5E] || vars[0x60] || vars[0x3E]==2) {
        func_L01_004443E8(moby,0,3);
        func_L07_003BE368((char *)moby);
        return;
    }
    func_L01_00452860(moby,vars+0x30,0);
    if (vars[0x5F]) {
        func_L01_00456BD0(moby,5);
        target_id = moby[0x20]>=8 ? *(s32 *)(vars+0x388) : *(s32 *)(vars+0x380);
        speed = moby[0x20]>=8 ? *(f32 *)(vars+0x38C) : *(f32 *)(vars+0x384);
        func_L01_00456C98(moby,target_id,0,0,0,0,3,0,0,0,speed,10.0f,1.0f);
    } else {
        func_L01_00456BD0(moby,3);
        target_id = moby[0x20]>=8 ? *(s32 *)(vars+0x388) : *(s32 *)(vars+0x380);
        speed = moby[0x20]>=8 ? *(f32 *)(vars+0x38C) : *(f32 *)(vars+0x384);
        func_L01_00456C98(moby,target_id,0,0,0,0,1,0,0,0,speed,10.0f,1.0f);
    }
    func_L07_004522E8(moby,5,vars+0x300,2.5f);
    if (moby[0x31] && func_L01_0040E548(D_L07_001E1EC0_003BDC08,moby+0x10) < 576.0f) {
        func_L01_004472C0(moby);
        moby[0x6F]=0x16;
    }
}
/* localdecomp:end func_L07_003BDC08 */

/* localdecomp:start func_L07_003BDFB8 */
#include "vu0.h"
/* Tilts the bladed enemy from how far it moved since old_position, turns it toward its travel or
   target direction and drives the joint layer that looks at the target. */
void func_L07_003BDFB8(u8 *moby, f32 *old_position) {
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038DB48(f32);
    extern void func_0038D750(float *, s32, float);
    extern void func_0038D688(void *, void *, void *);
    extern f32 func_L01_0040E570(void *, void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DBA0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_00448890(f32 *, f32 *, s32, f32, f32, f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern void func_L01_0044E850(void *, void *, s32, f32, f32);
    f32 movement[4] __attribute__((aligned(16)));
    f32 tilt[4] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 angle;
    u8 *position = moby + 0x10;
    vec_sub_ba(movement, moby + 0x10, old_position);
    angle = func_0038DB48(func_0038CE68(movement, moby + 0xC0) / 0.3f);
    func_0038D750(tilt, 1, angle);
    func_0038D688(vars + 0x2D0, vars + 0x2D0, tilt);
    if (*(u32 *)(vars + 0x188) & 0x10) {
        if (moby[0x42] == 7) {
            if (func_L01_0040E570(old_position, position) > 0.0001f) {
                angle = func_0038D160(*(f32 *)(moby + 0x10) - old_position[0], *(f32 *)(moby + 0x14) - old_position[1]);
                if (func_0038DBA0(*(f32 *)(moby + 0xF8), angle) > 1.5707963705062866f) angle = func_0038DAB8(angle, 3.1415927410125732f);
                func_L01_00448890((f32 *)(moby + 0xF8), (f32 *)(vars + 0x204), 0, angle, *(f32 *)(vars + 0x164), *(f32 *)(vars + 0x168), *(f32 *)(vars + 0x16C));
            }
        } else {
            if (func_L01_0040E570(old_position, position) > 0.0001f) {
                angle = func_0038D160(*(f32 *)(moby + 0x10) - old_position[0], *(f32 *)(moby + 0x14) - old_position[1]);
                if (func_0038DBA0(func_0038D160(*(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14)), angle) > 1.5707963705062866f) angle = func_0038DAB8(angle, 3.1415927410125732f);
                func_L01_00448890((f32 *)(moby + 0xF8), (f32 *)(vars + 0x204), 0, angle, *(f32 *)(vars + 0x164), *(f32 *)(vars + 0x168), *(f32 *)(vars + 0x16C));
            }
            *(f32 *)(vars + 0x2A8) = func_0038DB00(func_0038D160(*(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14)), *(f32 *)(moby + 0xF8));
            if (*(f32 *)(vars + 0x2A8) > 1.5707963705062866f) *(f32 *)(vars + 0x2A8) = 1.5707963705062866f;
            else if (*(f32 *)(vars + 0x2A8) < -1.5707963705062866f) *(f32 *)(vars + 0x2A8) = -1.5707963705062866f;
        }
    } else *(s32 *)(vars + 0x2A8) = 0;
    func_L01_0044E850(moby, vars + 0x240, 2, 0.014400000683963299f, 0.4320000410079956f);
}
/* localdecomp:end func_L07_003BDFB8 */

/* localdecomp:start func_L07_003BE2A0 */
typedef int Quad_003BE2A0 __attribute__((mode(TI)));

extern void func_L07_003BB1A8(u8 *);
extern void func_L07_003BE3A8(void *, int);
extern void func_L07_003BE5F8(void *);

/* Brings the bladed enemy into play if it is flagged for this challenge: restores its spawn
   transform, hooks a joint layer, then waits to be emitted by its spawner or appears at once. */
void func_L07_003BE2A0(u8 *moby, s32 challenge) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *joint_layer;

    if ((vars + challenge)[0x370] != 0) {
        func_L07_003BB1A8(moby);
        joint_layer = vars + 0x2C0;
        *(Quad_003BE2A0 *)(moby + 0x10) = *(Quad_003BE2A0 *)(vars + 0x340);
        *(Quad_003BE2A0 *)(moby + 0xF0) = *(Quad_003BE2A0 *)(vars + 0x350);
        func_0038CB78((s32)joint_layer, 0, 0x40);
        func_L01_0043A430(moby, 3, (s32)joint_layer);
        *(s16 *)(vars + 0x4F8) = 0;
        if (*(s32 *)(vars + 0x3AC) != -1) {
            func_L07_003BE3A8(moby, 2);
        } else {
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) & 0xFFBE) | 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            func_L07_003BE5F8(moby);
        }
    }
}
/* localdecomp:end func_L07_003BE2A0 */

/* localdecomp:start func_L07_003BE368 */
extern void func_003C2C98(void *, void *);
extern void func_L07_003BB1F0(void *);
extern void func_L07_003BE3A8(void *, int);

/* Releases the bladed enemy's joint layer, puts it away and returns it to state 1. */
void func_L07_003BE368(char *moby) {
    func_003C2C98(moby, *(char **)(moby + 0x68) + 0x2C0);
    func_L07_003BB1F0(moby);
    func_L07_003BE3A8(moby, 1);
}
/* localdecomp:end func_L07_003BE368 */

/* localdecomp:start func_L07_003BE3A8 */
/* Sets the bladed enemy's state and starts the matching animation. */
void func_L07_003BE3A8(void *moby_arg, s32 state) {
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    u8 *moby = moby_arg;
    switch (state) {
    case 1: case 2: case 3:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 0);
        break;
    case 4:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        break;
    case 5:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        break;
    case 10:
        if (moby[0x43] != 2) func_003C3A10(moby, 2, 0, 7);
        break;
    case 6:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        break;
    case 7:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        break;
    case 9:
        if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 7);
        break;
    case 11:
        if (moby[0x43] != 3) func_003C3A10(moby, 3, 0, 7);
        break;
    case 12:
        if (moby[0x43] != 3) func_003C3A10(moby, 3, 0, 7);
        break;
    case 13:
        if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 7);
        break;
    case 14:
        if (moby[0x43] != 6) func_003C3A10(moby, 6, 0, 7);
        break;
    case 15:
        if (moby[0x43] != 8) func_003C3A10(moby, 8, 0, 7);
        break;
    case 16:
        if (moby[0x43] != 7) func_003C3A10(moby, 7, 0, 7);
        break;
    case 17:
        if (moby[0x43] != 7) func_003C3A10(moby, 7, 0, 7);
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_003BE3A8 */

/* localdecomp:start func_L07_003BE570 */
extern s32 D_001DF41C;
s32 func_L07_003BAC58(s32);
s32 func_L07_003BADA8(s32);

/* Returns whether the bladed enemy may engage: it has a target and the moby and group it waits
   on are done. */
s32 func_L07_003BE570(void *moby) {
    u8 *vars;

    vars = *(u8 **)((u8 *)moby + 0x68);
    if (*(s16 *)(vars + 0x144) != 1) {
        return 0;
    }
    if (*(s32 *)(vars + 0x390) != -1) {
        if (func_L07_003BAC58(D_001DF41C + (*(s32 *)(vars + 0x390) << 8)) == 0) {
            return 0;
        }
    }
    if (*(s32 *)(vars + 0x394) != -1) {
        if (func_L07_003BADA8(*(s32 *)(vars + 0x394)) == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003BE570 */

/* localdecomp:start func_L07_003BE5F8 */
void func_L07_003BE988(void *);
s32 func_L07_003BE570(void *);
void func_L07_003BE678(void *);
void func_L07_003BE708(void *);
void func_L07_003BE3A8(void *, s32);

/* Called once the enemy has appeared: clears the blade trails, then starts its attack run if it
   has one, else engages or patrols. */
void func_L07_003BE5F8(void *moby) {
    u8 *vars;

    vars = *(u8 **)((u8 *)moby + 0x68);
    func_L07_003BE988(moby);
    *(s16 *)(vars + 0x4F6) = 0;
    if (*(long *)(vars + 0x3A0) == -1) {
        if (func_L07_003BE570(moby) != 0) {
            func_L07_003BE708(moby);
        } else {
            func_L07_003BE678(moby);
        }
    } else {
        func_L07_003BE3A8(moby, 7);
    }
}
/* localdecomp:end func_L07_003BE5F8 */

/* localdecomp:start func_L07_003BE678 */
void func_L07_003BE3A8(void *, s32);

/* Follows the patrol path (state 4) if there is one, else stands (state 5). */
void func_L07_003BE678(void *moby) {
    if (*(s32 *)(*(s32 *)((char *)moby + 0x68) + 0x398) != -1) {
        func_L07_003BE3A8(moby, 4);
    } else {
        func_L07_003BE3A8(moby, 5);
    }
}
/* localdecomp:end func_L07_003BE678 */

/* localdecomp:start func_L07_003BE6C0 */
extern void func_L07_003BE3A8(void *, int);
extern void func_L07_003BE678(void *);
/* Follows the path at pvars +0x39C (state 6) if there is one, else patrols. */
void func_L07_003BE6C0(char *moby) {
    if (*(int *)(*(char **)(moby + 0x68) + 0x39C) != -1) {
        func_L07_003BE3A8(moby, 6);
    } else {
        func_L07_003BE678(moby);
    }
}
/* localdecomp:end func_L07_003BE6C0 */

/* localdecomp:start func_L07_003BE708 */
void func_L07_003BE3A8(void *, s32);

/* Starts engaging: state 11 if there is a path at pvars +0x39C, else state 12, which walks to
   the target point. */
void func_L07_003BE708(void *moby) {
    if ((*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x39C)) != -1) {
        func_L07_003BE3A8(moby, 0xB);
        return;
    }
    func_L07_003BE3A8(moby, 0xC);
}
/* localdecomp:end func_L07_003BE708 */

/* localdecomp:start func_L07_003BE750 */
void func_L07_003BE988(void *);
s32 func_00382468(s32);

/* Starts a swing with one blade or the other, chosen at random. */
void func_L07_003BE750(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);

    func_L07_003BE988(moby);
    *(s16 *)(vars + 0x4F6) = 0;
    *(u8 *)(vars + 0x4FA) = 0;
    if (func_00382468(2) != 0) {
        *(u8 *)(vars + 0x4FB) = 1;
        func_L07_003BE3A8(moby, 0xD);
    } else {
        *(u8 *)(vars + 0x4FB) = 2;
        func_L07_003BE3A8(moby, 0xE);
    }
}
/* localdecomp:end func_L07_003BE750 */

/* localdecomp:start func_L07_003BE7C8 */
void func_L07_003BE3A8(void *, s32);

/* After a swing: starts a 50-frame cooldown, then state 15 if the swing hit the hero, else back
   to approaching. */
void func_L07_003BE7C8(void *moby) {
    void *vars;

    vars = *(void **)((u8 *)moby + 0x68);
    *(s16 *)((u8 *)vars + 0x4F8) = 0x32;
    if ((*(u8 *)((u8 *)vars + 0x4FA)) != 0) {
        func_L07_003BE3A8(moby, 0xF);
        return;
    }
    func_L07_003BE3A8(moby, 0xC);
}
/* localdecomp:end func_L07_003BE7C8 */

/* localdecomp:start func_L07_003BE818 */
void func_L07_003BE3A8(void *, s32);

/* Starts an attack with both blades: along its attack path (state 16) if it has one, else to a
   random spot around its cuboid (state 17). */
void func_L07_003BE818(void *moby) {
    u8 *vars;
    s32 path;

    vars = *(u8 **)((u8 *)moby + 0x68);
    path = *(s32 *)(vars + 0x3A0);
    if (path != -1) {
        vars[0x4FB] = 3;
        func_L07_003BE3A8(moby, 0x10);
        return;
    }
    if (*(s32 *)(vars + 0x3A4) != path) {
        vars[0x4FB] = 3;
        func_L07_003BE3A8(moby, 0x11);
    }
}
/* localdecomp:end func_L07_003BE818 */

/* localdecomp:start func_L07_003BE870 */
typedef struct {
    u8 pad[0x25C0];
    s32 hero;
} S_003BE870;

extern S_003BE870 D_001A4BE0;
extern s32 D_L07_001ECC80[];
extern void func_003C2F58(void *, s32, f32 *);
extern s32 func_L01_00446780(void *, f32, f32 *, s32, f32, f32, s32, s32, s32);

/* Applies damage at the point of each active blade and notes in pvars if the hero was hit. */
void func_L07_003BE870(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 n;
    s32 j;
    f32 point[4];

    for (i = 0; i < 2; i++) {
        if ((vars[0x4FB] >> i) & 1) {
            func_003C2F58(moby, i, point);
            n = func_L01_00446780(moby, 0.5625f, point, 0x10001, (f32)vars[0x44], 1.0f, 0, 1, 0);
            for (j = 0; j < n; j++) {
                if (D_L07_001ECC80[j] == D_001A4BE0.hero) {
                    vars[0x4FA] = 1;
                    break;
                }
            }
        }
    }
}
/* localdecomp:end func_L07_003BE870 */

/* localdecomp:start func_L07_003BE988 */
/* Empties both blade trail buffers. */
void func_L07_003BE988(void *moby) {
    u8 *trail_state = *(u8 **)((u8 *)moby + 0x68) + 0x4F0;
    s32 i;
    for (i = 1; i >= 0; i--) {
        trail_state[2] = 0;
        trail_state[0] = 0;
        trail_state++;
    }
}
/* localdecomp:end func_L07_003BE988 */

/* localdecomp:start func_L07_003BE9B8 */
extern void func_003C2F58(void *, s32, f32 *);

/* Adds the current point of each active blade to its trail, a ring buffer of 10 positions. */
void func_L07_003BE9B8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *head = vars + 0x4F2;
    u8 *count = vars + 0x4F0;
    s32 ten = 10;
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((vars[0x4FB] >> i) & 1) {
            u8 *t = count + i;
            u8 *r = vars + 0x4F2;
            if (++head[i - 2] > 10) {
                head[i - 2] = ten;
                head[i] = (head[i] + 1) % ten;
            }
            func_003C2F58(moby, i, (f32 *)(vars + 0x3B0 + i * 0xA0 + ((r[i] + *t - 1) % ten) * 16));
        }
    }
}
/* localdecomp:end func_L07_003BE9B8 */
