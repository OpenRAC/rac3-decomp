#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_005055A0 (src/levels/shared/L01_004FE668.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00501678 */
/* Hero button checks for the aquatos levels (08, 27). `equipped_gun_us` is a two-word pair: [1] is read through the
 * symbol+4 macro load (lui form). The D_001A4BE0_00501678.234 test's empty-looking else (k = 0, dead) is what keeps cse's path from
 * running past it into the switch, so the hero base is rebuilt before `old` as in retail. */
extern char D_001A4BE0_00501678[];
extern u8 *D_001D52FC_00501678;
extern s32 equipped_gun_us[2];
extern s32 D_L01_001DBD3C_00501678;
__asm__(".extern D_L01_001DBD3C_00501678, 4");
extern u8 item_owned_1d_us[];
extern u8 camera_setting_us[];
extern u8 D_L01_002F6310_00501678[];

s32 func_0039E928(s32 a0, s32 a1);
s32 moby_is_wrench(u8 *object);
void wrench_throw_us(void);
void whip_throw_us(void);
s32 func_L01_004E87C8(void);


extern void hero_fire_anim_us(s32);

s32 hero_attack_start_us(void) {
    s32 sp0;
    s32 sp4;
    s32 st;
    s32 mask;
    s32 old;
    u8 *o;
    u8 *e;
    u8 *e2;
    s32 n2;
    s32 c2;
    s32 n;
    s32 b;
    s32 c;
    s32 z;
    s32 z2;
    s32 k;
    f32 lim;

    if ((((struct { u8 pad[0x25ED]; u8 v; } *)(D_001A4BE0_00501678))->v) != 0) {
        if ((((struct { u8 pad[0x1228]; s32 v; } *)(D_001A4BE0_00501678))->v) != 9) {
            return 0;
        }
        if ((((struct { u8 pad[0x368]; s16 v; } *)(D_001A4BE0_00501678))->v) != 1) {
            return 0;
        }
    }
    if ((((struct { u8 pad[0x25E4]; u8 v; } *)(D_001A4BE0_00501678))->v) != 0) {
        return 0;
    }
    if ((((struct { u8 pad[0x1200]; u8 * v; } *)(D_001A4BE0_00501678))->v) == 0) {
        return 0;
    }
    if ((((struct { u8 pad[0x121A]; u8 v; } *)(D_001A4BE0_00501678))->v) != 0) {
        return 0;
    }
    if ((((struct { u8 pad[0x1224]; s32 v; } *)(D_001A4BE0_00501678))->v) != 2) {
        return 0;
    }
    st = (((struct { u8 pad[0x1228]; s32 v; } *)(D_001A4BE0_00501678))->v);
    mask = (((struct { u8 pad[0x1210]; s32 v; } *)(D_001A4BE0_00501678))->v);
    if (camera_setting_us[0] != 0 && (mask & 0x20)) {
        mask |= 8;
    }
    if ((((struct { u8 pad[0x234]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0) {
        if (mask & 0x80) {
            mask |= 0x20;
        }
    } else {
        k = 0;
    }
    old = (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v);
    switch (st) {
    case 9:
        if ((((struct { u8 pad[0x147C]; u8 v; } *)(D_001A4BE0_00501678))->v) != 0) {
            break;
        }
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)(D_001A4BE0_00501678))->v) != 0) {
            break;
        }
        if ((u32)(((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) < 2 || ((((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) == 4 && (((struct { u8 pad[0x46C]; u8 v; } *)(D_001A4BE0_00501678))->v) != 0)) {
            if (pad_pressed_within(mask, 10, (s32)&sp0, 0) == 0) {
                break;
            }
            o = (((struct { u8 pad[0x1200]; u8 * v; } *)(D_001A4BE0_00501678))->v);
            if (o == 0) {
                break;
            }
            if (moby_is_wrench(o) == 0) {
                break;
            }
            if (o[0x20] != 0) {
                break;
            }
            if ((b = (((struct { u8 pad[0x1A0]; s32 v; } *)(D_001D52FC_00501678))->v), (((struct { u8 pad[0x16B0]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0 ? b & func_0039E928(8, 0) : b & 0xA) == 0) {
                if (((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 1 && (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0x1D) || (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) < 21) {
                    func_L01_004FC518_00501678(0x13, 1);
                    break;
                }
            }
            if (((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 1 && (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0x1D) || (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) < 21) {
                func_L01_004FC518_00501678(0x15, 1);
                break;
            }
            wrench_throw_us();
            break;
        }
        if (((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 7 || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 9 || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xF || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xA
             || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xD || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 8 || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 6
             || ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xE && 32.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v))
             || ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xB && (((((struct { u8 pad[0x4A4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 3 && 18.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v))
                                             || (*(s32 *)(D_001A4BE0_00501678 + 0x4A4) == 3 && 20.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v))))
             || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0x2C || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0x11)
            && (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) >= 11) {
            k = 14;
            if ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xB || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xE) {
                k = 18;
            }
            if (pad_pressed_within(mask, k, 0, 0) == 0) {
                break;
            }
            if (((((struct { u8 pad[0x46E]; u8 v; } *)(D_001A4BE0_00501678))->v) == 0 ? 0.1f < (((struct { u8 pad[0x33C]; f32 v; } *)(D_001A4BE0_00501678))->v) : 0.57f < (((struct { u8 pad[0x33C]; f32 v; } *)(D_001A4BE0_00501678))->v))
                || ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 8 && 0.57f < (((struct { u8 pad[0x33C]; f32 v; } *)(D_001A4BE0_00501678))->v))) {
                if ((((struct { u8 pad[0x69C]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0) {
                    func_L01_004FC518_00501678(0x14, 1);
                }
            } else {
                func_L01_004FC518_00501678(0x13, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) != 6) {
            break;
        }
        e = D_L01_002F6310_00501678 + (((struct { u8 pad[0xBDC]; s16 v; } *)(D_001A4BE0_00501678))->v) * 0x2C;
        if ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0x15 && (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) >= 31 && (((struct { u8 pad[0x121A]; u8 v; } *)(D_001A4BE0_00501678))->v) == 0) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0) {
                break;
            }
            if ((f32)(((struct { u8 pad[0x10]; s32 v; } *)(e))->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v)
                && (b = (((struct { u8 pad[0x1A0]; s32 v; } *)(D_001D52FC_00501678))->v), (((struct { u8 pad[0x16B0]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0 ? b & func_0039E928(8, 0) : b & 0xA)
                && pad_pressed_within(mask, 15, 0, 0) != 0) {
                func_L01_004FC518_00501678(0x15, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0) {
            break;
        }
        if ((z = (((struct { u8 pad[0x121A]; u8 v; } *)(D_001A4BE0_00501678))->v)) != 0) {
            break;
        }
        if (!((f32)(((struct { u8 pad[0x10]; s32 v; } *)(e))->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v))) {
            break;
        }
        n = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v) - (((struct { u8 pad[0xC]; s32 v; } *)(e))->v)) * 2;
        c = 1;
        if (n > z) {
            c = n;
        }
        if (c > 15) {
            c = 15;
        }
        if (pad_pressed_within(mask, c, 0, 0) == 0) {
            break;
        }
        func_L01_004FC518_00501678((b = (((struct { u8 pad[0x1A0]; s32 v; } *)(D_001D52FC_00501678))->v), (((struct { u8 pad[0x16B0]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0 ? b & func_0039E928(8, 0) : b & 0xA) ? 0x15 : 0x13, 1);
        break;
    case 0x7F:
        if ((((struct { u8 pad[0x147C]; u8 v; } *)(D_001A4BE0_00501678))->v) != 0) {
            break;
        }
        if ((u32)(((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) < 2 || ((((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) == 4 && (((struct { u8 pad[0x46C]; u8 v; } *)(D_001A4BE0_00501678))->v) != 0)) {
            if (pad_pressed_within(mask, 10, (s32)&sp4, 0) == 0) {
                break;
            }
            o = (((struct { u8 pad[0x1200]; u8 * v; } *)(D_001A4BE0_00501678))->v);
            if (o == 0) {
                break;
            }
            if (moby_is_wrench(o) == 0) {
                break;
            }
            if (o[0x20] != 0) {
                break;
            }
            if (((((struct { u8 pad[0x1A0]; s32 v; } *)(D_001D52FC_00501678))->v) & func_0039E928(8, 0)) == 0) {
                if (((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 1 && (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0x1D) || (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) < 21) {
                    func_L01_004FC518_00501678(0x13, 1);
                    break;
                }
            }
            if (((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 1 && (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0x1D) || (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) < 21) {
                func_L01_004FC518_00501678(0x15, 1);
                break;
            }
            whip_throw_us();
            break;
        }
        if (((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 7 || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 9 || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 8 || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 6
             || ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xE && 32.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v))
             || ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xB && (((((struct { u8 pad[0x4A4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 3 && 18.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v))
                                             || (*(s32 *)(D_001A4BE0_00501678 + 0x4A4) == 3 && 20.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v))))
             || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0x2C || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0x11)
            && (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) >= 11) {
            k = 14;
            if ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xB || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xE) {
                k = 18;
            }
            if (pad_pressed_within(mask, k, 0, 0) == 0) {
                break;
            }
            if (((((struct { u8 pad[0x46E]; u8 v; } *)(D_001A4BE0_00501678))->v) == 0 ? 0.1f < (((struct { u8 pad[0x33C]; f32 v; } *)(D_001A4BE0_00501678))->v) : 0.57f < (((struct { u8 pad[0x33C]; f32 v; } *)(D_001A4BE0_00501678))->v))
                || ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 8 && 0.57f < (((struct { u8 pad[0x33C]; f32 v; } *)(D_001A4BE0_00501678))->v))) {
                if ((((struct { u8 pad[0x69C]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0) {
                    func_L01_004FC518_00501678(0x14, 1);
                }
            } else {
                func_L01_004FC518_00501678(0x13, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) != 6) {
            break;
        }
        e2 = D_L01_002F6310_00501678 + (((struct { u8 pad[0xBDC]; s16 v; } *)(D_001A4BE0_00501678))->v) * 0x2C;
        if ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0x15 && (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) >= 31 && (((struct { u8 pad[0x121A]; u8 v; } *)(D_001A4BE0_00501678))->v) == 0) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0) {
                break;
            }
            if ((f32)(((struct { u8 pad[0x10]; s32 v; } *)(e2))->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v)
                && ((((struct { u8 pad[0x1A0]; s32 v; } *)(D_001D52FC_00501678))->v) & func_0039E928(8, 0))
                && pad_pressed_within(mask, 15, 0, 0) != 0) {
                func_L01_004FC518_00501678(0x15, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0) {
            break;
        }
        if ((z2 = (((struct { u8 pad[0x121A]; u8 v; } *)(D_001A4BE0_00501678))->v)) != 0) {
            break;
        }
        if (!((f32)(((struct { u8 pad[0x10]; s32 v; } *)(e2))->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v))) {
            break;
        }
        n2 = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)(D_001A4BE0_00501678))->v) - (((struct { u8 pad[0xC]; s32 v; } *)(e2))->v)) * 2;
        c2 = 1;
        if (n2 > z2) {
            c2 = n2;
        }
        if (c2 > 15) {
            c2 = 15;
        }
        if (pad_pressed_within(mask, c2, 0, 0) == 0) {
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)(D_001D52FC_00501678))->v) & func_0039E928(8, 0)) {
            func_L01_004FC518_00501678(0x15, 1);
        } else {
            func_L01_004FC518_00501678(0x13, 1);
        }
        break;
    case 0xB: {
        s32 cc;
        s32 btn;
        if (mask != 0) {
            btn = 17;
        } else {
            btn = 17;
        }
        if ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0x27 && ((((struct { u8 pad[0xA5E]; s16 v; } *)(D_001A4BE0_00501678))->v) != 0 || (((struct { u8 pad[0xA28]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0)) {
            if (pad_pressed_within(mask, btn, 0, 0) != 0 || (((((struct { u8 pad[0x1A0]; s32 v; } *)(D_001D52FC_00501678))->v) & mask) && (((struct { u8 pad[0x1220]; s32 v; } *)(D_001A4BE0_00501678))->v) >= 16)) {
                func_L01_004FC518_00501678(0x28, 1);
                break;
            }
        }
        cc = (((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v);
        if ((u32)cc < 2 || cc == 0xC || cc == 4 || cc == 2 || cc == 0x1E || cc == 5
            || ((((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0x28 && (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) >= 6) || (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0x1D) {
            if (pad_pressed_within(mask, btn, 0, 0) == 0 && (((((struct { u8 pad[0x1A4]; s32 v; } *)(D_001D52FC_00501678))->v) & mask) == 0 || (((struct { u8 pad[0x1220]; s32 v; } *)(D_001A4BE0_00501678))->v) < 16)) {
                break;
            }
            if ((((struct { u8 pad[0xA5E]; s16 v; } *)(D_001A4BE0_00501678))->v) != 0) {
                if ((((struct { u8 pad[0xA28]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0) {
                    if ((((struct { u8 pad[0xA58]; f32 v; } *)(D_001A4BE0_00501678))->v) < (((struct { u8 pad[0xA44]; f32 v; } *)(D_001A4BE0_00501678))->v)) {
                        (((struct { u8 pad[0xA28]; s32 v; } *)(D_001A4BE0_00501678))->v) = 0;
                    } else {
                        (((struct { u8 pad[0xA5E]; s16 v; } *)(D_001A4BE0_00501678))->v) = 0;
                    }
                }
                if ((((struct { u8 pad[0xA5E]; s16 v; } *)(D_001A4BE0_00501678))->v) != 0 && (((struct { u8 pad[0x206]; s16 v; } *)(D_001A4BE0_00501678))->v) == 0 && (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0x2B) {
                    func_L01_004FC518_00501678(0x2B, 1);
                    break;
                }
            }
            if ((((struct { u8 pad[0xA28]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0 && (((struct { u8 pad[0x206]; s16 v; } *)(D_001A4BE0_00501678))->v) == 0) {
                func_L01_004FC518_00501678(0x23, 1);
                break;
            }
            if ((((struct { u8 pad[0xA94]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0) {
                func_L01_004FC518_00501678(0x8F, 1);
                break;
            }
            if ((((struct { u8 pad[0xAC4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0) {
                (((struct { u8 pad[0xACC]; s32 v; } *)(D_001A4BE0_00501678))->v) = 1;
                hero_fire_anim_us(0x12);
            }
        }
        break;
    }
    case 0x1E:
        if ((((struct { u8 pad[0x25E4]; u8 v; } *)(D_001A4BE0_00501678))->v) != 0) {
            break;
        }
        if (func_L01_004E87C8() == 0) {
            break;
        }
        if (pad_pressed_within(mask, 7, 0, 0) == 0) {
            break;
        }
        if (equipped_gun_us[0] != 0x1E) {
            break;
        }
        if ((((struct { u8 pad[0xAA]; s16 v; } *)((((struct { u8 pad[0x1200]; u8 * v; } *)(D_001A4BE0_00501678))->v)))->v) != 0x1D7E) {
            break;
        }
        if ((((struct { u8 pad[0x288C]; s16 v; } *)(D_001A4BE0_00501678))->v) != 0) {
            break;
        }
        (((struct { u8 pad[0x2888]; s16 v; } *)(D_001A4BE0_00501678))->v) = 1;
        (((struct { u8 pad[0x288C]; s16 v; } *)(D_001A4BE0_00501678))->v) = 0x12;
        (((struct { u8 pad[0x288A]; s16 v; } *)(D_001A4BE0_00501678))->v) = 1;
        break;
    }
    if ((((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) == old && item_owned_1d_us[0] != 0 && equipped_gun_us[1] == 0x1D
        && (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0x1D && (((struct { u8 pad[0x25C4]; s32 v; } *)(D_001A4BE0_00501678))->v) != 1
        && ((((struct { u8 pad[0x210]; unsigned long v; } *)(D_001A4BE0_00501678))->v) & 0xFFFFFFFF00000000UL) == 0) {
        func_00388398(&D_L01_001DBD3C_00501678);
        if (D_L01_001DBD3C_00501678 != 0) {
            if ((u32)(((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) < 2 || (((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) == 0xC
                || (((((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) == 2 || (((struct { u8 pad[0x25CC]; s32 v; } *)(D_001A4BE0_00501678))->v) == 4) && (((struct { u8 pad[0x360]; s32 v; } *)(D_001A4BE0_00501678))->v) != 0)) {
                if (((((struct { u8 pad[0x1A0]; s32 v; } *)(D_001D52FC_00501678))->v) & func_0039E928(8, 0)) && ((((struct { u8 pad[0x1A4]; s32 v; } *)(D_001D52FC_00501678))->v) & func_0039E928(8, 0))) {
                    func_L01_004FC518_00501678(0x80, 1);
                }
            }
        }
        if ((((struct { u8 pad[0x1A4]; s32 v; } *)(D_001D52FC_00501678))->v) & func_0039E928(8, 0)) {
            D_L01_001DBD3C_00501678 = 15;
        }
    }
    return (((struct { u8 pad[0x1B8]; s32 v; } *)(D_001A4BE0_00501678))->v) < old;
}
/* localdecomp:end func_L01_00501678 */
