#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/aquatos_records.h"
#include "structs/pad.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)

/* localdecomp:start func_L01_00501678 */
/*
 * `equipped_gun_us` is a two-word pair: [1] is read through the symbol+4 macro load (lui form).
 * The D_001A4BE0_00501678.234 test's empty-looking else (k = 0, dead) is what keeps cse's path
 * from running past it into the switch, so the hero base is rebuilt before `old` as in retail.
 */
extern struct Hero D_001A4BE0_00501678;
extern u8 *D_001D52FC_00501678;
extern s32 equipped_gun_us[2];
extern s32 D_L01_001DBD3C_00501678;
__asm__(".extern D_L01_001DBD3C_00501678, 4");
extern u8 item_owned_1d_us[];
extern u8 camera_setting_us[];
extern u8 D_L01_002F6310_00501678[];

s32 pad_button_for_us(s32 a0, s32 a1);
s32 moby_is_wrench(u8 *object);
void wrench_throw_us(void);
void whip_throw_us(void);
s32 hero_can_enable_item_30(void);


extern void hero_fire_anim_us(s32);

/*
 * Hero button checks for the aquatos levels (08, 27). Checks the attack button against the held
 * item and starts the matching attack state or throw: the wrench (9), the Plasma Whip (0x7F),
 * items 0xB and 0x1E. Returns 1 when the state timer dropped, which means a new state began.
 */
s32 hero_attack_start_us(void) {
    s32 sp0;
    s32 sp4;
    s32 st;
    s32 mask;
    s32 old;
    u8 *o;
    struct HeroTransitionsAquatosRec *e;
    struct HeroTransitionsAquatosRec *e2;
    s32 n2;
    s32 c2;
    s32 n;
    s32 b;
    s32 c;
    s32 z;
    s32 z2;
    s32 k;
    f32 lim;

    if (D_001A4BE0_00501678.no_firing != 0) {
        if (D_001A4BE0_00501678.item_slots[0].item != 9) {
            return 0;
        }
        if (D_001A4BE0_00501678.gravity_boots_on != 1) {
            return 0;
        }
    }
    if (D_001A4BE0_00501678.body_kind != 0) {
        return 0;
    }
    if (D_001A4BE0_00501678.item_slots[0].moby == 0) {
        return 0;
    }
    if (D_001A4BE0_00501678.item_slots[0].thrown != 0) {
        return 0;
    }
    if (D_001A4BE0_00501678.item_slots[0].state != 2) {
        return 0;
    }
    st = D_001A4BE0_00501678.item_slots[0].item;
    mask = D_001A4BE0_00501678.item_slots[0].fire_button;
    if (camera_setting_us[0] != 0 && (mask & 0x20)) {
        mask |= 8;
    }
    if (D_001A4BE0_00501678.giant_clank != 0) {
        if (mask & 0x80) {
            mask |= 0x20;
        }
    } else {
        k = 0;
    }
    old = D_001A4BE0_00501678.state_timer;
    switch (st) {
    case 9:
        if (D_001A4BE0_00501678.on_no_jump_ground != 0) {
            break;
        }
        if (D_001A4BE0_00501678.land_lockout != 0) {
            break;
        }
        if ((u32)D_001A4BE0_00501678.state_type < 2 || (D_001A4BE0_00501678.state_type == 4 && D_001A4BE0_00501678.landed_frames != 0)) {
            if (pad_pressed_within(mask, 10, (s32)&sp0, 0) == 0) {
                break;
            }
            o = D_001A4BE0_00501678.item_slots[0].moby;
            if (o == 0) {
                break;
            }
            if (moby_is_wrench(o) == 0) {
                break;
            }
            if (o[0x20] != 0) {
                break;
            }
            if ((b = ((struct Pad *)D_001D52FC_00501678)->held, D_001A4BE0_00501678.look_cam_mode == 0 ? b & pad_button_for_us(8, 0) : b & 0xA) == 0) {
                if ((D_001A4BE0_00501678.state != 1 && D_001A4BE0_00501678.state != 0x1D) || D_001A4BE0_00501678.state_timer < 21) {
                    func_L01_004FC518_00501678(0x13, 1);
                    break;
                }
            }
            if ((D_001A4BE0_00501678.state != 1 && D_001A4BE0_00501678.state != 0x1D) || D_001A4BE0_00501678.state_timer < 21) {
                func_L01_004FC518_00501678(0x15, 1);
                break;
            }
            wrench_throw_us();
            break;
        }
        if ((D_001A4BE0_00501678.state == 7 || D_001A4BE0_00501678.state == 9 || D_001A4BE0_00501678.state == 0xF || D_001A4BE0_00501678.state == 0xA
             || D_001A4BE0_00501678.state == 0xD || D_001A4BE0_00501678.state == 8 || D_001A4BE0_00501678.state == 6
             || (D_001A4BE0_00501678.state == 0xE && 32.0f < D_001A4BE0_00501678.anim_frame)
             || (D_001A4BE0_00501678.state == 0xB && ((D_001A4BE0_00501678.flip_direction != 3 && 18.0f < D_001A4BE0_00501678.anim_frame)
                                             || (*(s32 *)&D_001A4BE0_00501678.flip_direction == 3 && 20.0f < D_001A4BE0_00501678.anim_frame)))
             || D_001A4BE0_00501678.state == 0x2C || D_001A4BE0_00501678.state == 0x11)
            && D_001A4BE0_00501678.state_timer >= 11) {
            k = 14;
            if (D_001A4BE0_00501678.state == 0xB || D_001A4BE0_00501678.state == 0xE) {
                k = 18;
            }
            if (pad_pressed_within(mask, k, 0, 0) == 0) {
                break;
            }
            if ((D_001A4BE0_00501678.past_jump_apex == 0 ? 0.1f < D_001A4BE0_00501678.ground_clearance : 0.57f < D_001A4BE0_00501678.ground_clearance)
                || (D_001A4BE0_00501678.state == 8 && 0.57f < D_001A4BE0_00501678.ground_clearance)) {
                if (D_001A4BE0_00501678.zipline_found == 0) {
                    func_L01_004FC518_00501678(0x14, 1);
                }
            } else {
                func_L01_004FC518_00501678(0x13, 1);
            }
            break;
        }
        if (D_001A4BE0_00501678.state_type != 6) {
            break;
        }
        e = (struct HeroTransitionsAquatosRec *)(D_L01_002F6310_00501678 + D_001A4BE0_00501678.attack_record * 0x2C);
        if (D_001A4BE0_00501678.state == 0x15 && D_001A4BE0_00501678.state_timer >= 31 && D_001A4BE0_00501678.item_slots[0].thrown == 0) {
            if (D_001A4BE0_00501678.anim_changing != 0) {
                break;
            }
            if ((f32)e->unk_10 <= D_001A4BE0_00501678.anim_frame
                && (b = ((struct Pad *)D_001D52FC_00501678)->held, D_001A4BE0_00501678.look_cam_mode == 0 ? b & pad_button_for_us(8, 0) : b & 0xA)
                && pad_pressed_within(mask, 15, 0, 0) != 0) {
                func_L01_004FC518_00501678(0x15, 1);
                break;
            }
        }
        if (D_001A4BE0_00501678.anim_changing != 0) {
            break;
        }
        if ((z = D_001A4BE0_00501678.item_slots[0].thrown) != 0) {
            break;
        }
        if (!((f32)e->unk_10 <= D_001A4BE0_00501678.anim_frame)) {
            break;
        }
        n = ((s32)D_001A4BE0_00501678.anim_frame - e->unk_0C) * 2;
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
        func_L01_004FC518_00501678((b = ((struct Pad *)D_001D52FC_00501678)->held, D_001A4BE0_00501678.look_cam_mode == 0 ? b & pad_button_for_us(8, 0) : b & 0xA) ? 0x15 : 0x13, 1);
        break;
    case 0x7F:
        if (D_001A4BE0_00501678.on_no_jump_ground != 0) {
            break;
        }
        if ((u32)D_001A4BE0_00501678.state_type < 2 || (D_001A4BE0_00501678.state_type == 4 && D_001A4BE0_00501678.landed_frames != 0)) {
            if (pad_pressed_within(mask, 10, (s32)&sp4, 0) == 0) {
                break;
            }
            o = D_001A4BE0_00501678.item_slots[0].moby;
            if (o == 0) {
                break;
            }
            if (moby_is_wrench(o) == 0) {
                break;
            }
            if (o[0x20] != 0) {
                break;
            }
            if ((((struct Pad *)D_001D52FC_00501678)->held & pad_button_for_us(8, 0)) == 0) {
                if ((D_001A4BE0_00501678.state != 1 && D_001A4BE0_00501678.state != 0x1D) || D_001A4BE0_00501678.state_timer < 21) {
                    func_L01_004FC518_00501678(0x13, 1);
                    break;
                }
            }
            if ((D_001A4BE0_00501678.state != 1 && D_001A4BE0_00501678.state != 0x1D) || D_001A4BE0_00501678.state_timer < 21) {
                func_L01_004FC518_00501678(0x15, 1);
                break;
            }
            whip_throw_us();
            break;
        }
        if ((D_001A4BE0_00501678.state == 7 || D_001A4BE0_00501678.state == 9 || D_001A4BE0_00501678.state == 8 || D_001A4BE0_00501678.state == 6
             || (D_001A4BE0_00501678.state == 0xE && 32.0f < D_001A4BE0_00501678.anim_frame)
             || (D_001A4BE0_00501678.state == 0xB && ((D_001A4BE0_00501678.flip_direction != 3 && 18.0f < D_001A4BE0_00501678.anim_frame)
                                             || (*(s32 *)&D_001A4BE0_00501678.flip_direction == 3 && 20.0f < D_001A4BE0_00501678.anim_frame)))
             || D_001A4BE0_00501678.state == 0x2C || D_001A4BE0_00501678.state == 0x11)
            && D_001A4BE0_00501678.state_timer >= 11) {
            k = 14;
            if (D_001A4BE0_00501678.state == 0xB || D_001A4BE0_00501678.state == 0xE) {
                k = 18;
            }
            if (pad_pressed_within(mask, k, 0, 0) == 0) {
                break;
            }
            if ((D_001A4BE0_00501678.past_jump_apex == 0 ? 0.1f < D_001A4BE0_00501678.ground_clearance : 0.57f < D_001A4BE0_00501678.ground_clearance)
                || (D_001A4BE0_00501678.state == 8 && 0.57f < D_001A4BE0_00501678.ground_clearance)) {
                if (D_001A4BE0_00501678.zipline_found == 0) {
                    func_L01_004FC518_00501678(0x14, 1);
                }
            } else {
                func_L01_004FC518_00501678(0x13, 1);
            }
            break;
        }
        if (D_001A4BE0_00501678.state_type != 6) {
            break;
        }
        e2 = (struct HeroTransitionsAquatosRec *)(D_L01_002F6310_00501678 + D_001A4BE0_00501678.attack_record * 0x2C);
        if (D_001A4BE0_00501678.state == 0x15 && D_001A4BE0_00501678.state_timer >= 31 && D_001A4BE0_00501678.item_slots[0].thrown == 0) {
            if (D_001A4BE0_00501678.anim_changing != 0) {
                break;
            }
            if ((f32)e2->unk_10 <= D_001A4BE0_00501678.anim_frame
                && (((struct Pad *)D_001D52FC_00501678)->held & pad_button_for_us(8, 0))
                && pad_pressed_within(mask, 15, 0, 0) != 0) {
                func_L01_004FC518_00501678(0x15, 1);
                break;
            }
        }
        if (D_001A4BE0_00501678.anim_changing != 0) {
            break;
        }
        if ((z2 = D_001A4BE0_00501678.item_slots[0].thrown) != 0) {
            break;
        }
        if (!((f32)e2->unk_10 <= D_001A4BE0_00501678.anim_frame)) {
            break;
        }
        n2 = ((s32)D_001A4BE0_00501678.anim_frame - e2->unk_0C) * 2;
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
        if (((struct Pad *)D_001D52FC_00501678)->held & pad_button_for_us(8, 0)) {
            func_L01_004FC518_00501678(0x15, 1);
        } else {
            func_L01_004FC518_00501678(0x13, 1);
        }
        break;
    case 0xB: {
        s32 cc;
        s32 btn;
        /* BUG: both branches do the same. */
        if (mask != 0) {
            btn = 17;
        } else {
            btn = 17;
        }
        if (D_001A4BE0_00501678.state == 0x27 && (D_001A4BE0_00501678.swing_target_in_sight != 0 || D_001A4BE0_00501678.grapple_target_in_sight != 0)) {
            if (pad_pressed_within(mask, btn, 0, 0) != 0 || ((((struct Pad *)D_001D52FC_00501678)->held & mask) && D_001A4BE0_00501678.item_slots[0].ticks >= 16)) {
                func_L01_004FC518_00501678(0x28, 1);
                break;
            }
        }
        cc = D_001A4BE0_00501678.state_type;
        if ((u32)cc < 2 || cc == 0xC || cc == 4 || cc == 2 || cc == 0x1E || cc == 5
            || (D_001A4BE0_00501678.state == 0x28 && D_001A4BE0_00501678.state_timer >= 6) || D_001A4BE0_00501678.state == 0x1D) {
            if (pad_pressed_within(mask, btn, 0, 0) == 0 && ((((struct Pad *)D_001D52FC_00501678)->pressed & mask) == 0 || D_001A4BE0_00501678.item_slots[0].ticks < 16)) {
                break;
            }
            if (D_001A4BE0_00501678.swing_target_in_sight != 0) {
                if (D_001A4BE0_00501678.grapple_target_in_sight != 0) {
                    if (D_001A4BE0_00501678.swing_target_dist < D_001A4BE0_00501678.grapple_target_dist) {
                        D_001A4BE0_00501678.grapple_target_in_sight = 0;
                    } else {
                        D_001A4BE0_00501678.swing_target_in_sight = 0;
                    }
                }
                if (D_001A4BE0_00501678.swing_target_in_sight != 0 && D_001A4BE0_00501678.grapple_lockout_timer == 0 && D_001A4BE0_00501678.state != 0x2B) {
                    func_L01_004FC518_00501678(0x2B, 1);
                    break;
                }
            }
            if (D_001A4BE0_00501678.grapple_target_in_sight != 0 && D_001A4BE0_00501678.grapple_lockout_timer == 0) {
                func_L01_004FC518_00501678(0x23, 1);
                break;
            }
            if (D_001A4BE0_00501678.unk_A94 != 0) {
                func_L01_004FC518_00501678(0x8F, 1);
                break;
            }
            if (D_001A4BE0_00501678.unk_AC4 != 0) {
                D_001A4BE0_00501678.unk_ACC = 1;
                hero_fire_anim_us(0x12);
            }
        }
        break;
    }
    case 0x1E:
        if (D_001A4BE0_00501678.body_kind != 0) {
            break;
        }
        if (hero_can_enable_item_30() == 0) {
            break;
        }
        if (pad_pressed_within(mask, 7, 0, 0) == 0) {
            break;
        }
        if (equipped_gun_us[0] != 0x1E) {
            break;
        }
        if (FLD(D_001A4BE0_00501678.item_slots[0].moby, s16, 0xAA) != 0x1D7E) {
            break;
        }
        if (D_001A4BE0_00501678.guise_timer != 0) {
            break;
        }
        D_001A4BE0_00501678.unk_2888 = 1;
        D_001A4BE0_00501678.guise_timer = 0x12;
        D_001A4BE0_00501678.scale_step = 1;
        break;
    }
    if (D_001A4BE0_00501678.state_timer == old && item_owned_1d_us[0] != 0 && equipped_gun_us[1] == 0x1D
        && D_001A4BE0_00501678.state != 0x1D && D_001A4BE0_00501678.state != 1
        && (*(unsigned long *)&D_001A4BE0_00501678.unk_210 & 0xFFFFFFFF00000000UL) == 0) {
        timer_tick_us(&D_L01_001DBD3C_00501678);
        if (D_L01_001DBD3C_00501678 != 0) {
            if ((u32)D_001A4BE0_00501678.state_type < 2 || D_001A4BE0_00501678.state_type == 0xC
                || ((D_001A4BE0_00501678.state_type == 2 || D_001A4BE0_00501678.state_type == 4) && D_001A4BE0_00501678.ground_frames != 0)) {
                if ((((struct Pad *)D_001D52FC_00501678)->held & pad_button_for_us(8, 0)) && (((struct Pad *)D_001D52FC_00501678)->pressed & pad_button_for_us(8, 0))) {
                    func_L01_004FC518_00501678(0x80, 1);
                }
            }
        }
        if (((struct Pad *)D_001D52FC_00501678)->pressed & pad_button_for_us(8, 0)) {
            D_L01_001DBD3C_00501678 = 15;
        }
    }
    return D_001A4BE0_00501678.state_timer < old;
}
/* localdecomp:end func_L01_00501678 */
