#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_003A6BA8 */
typedef int u128_003A6BA8 __attribute__((mode(TI)));

__asm__(".extern D_001DE300, 4");
extern s32 exhibit_fighter_pad_index;
extern u8 D_001CD0C0[];
extern s32 frame_counter;
extern s32 D_L24_002CF5B0[];
extern s32 side_fighter_round_reset_ticks;

extern void exhibit_animation_viewer_update(u8 *);
extern void exhibit_fighter_init(u8 *, u8 *);
extern s32 exhibit_fighter_take_hit(u8 *);
extern void exhibit_fighter_emit_particles(u8 *, u8 *);
extern void read_control_dpad(s32 *, s32 *);
extern void exhibit_fighter_rings_draw(void);
extern void exhibit_fighter_burst(u8 *);
extern void exhibit_fighter_beam_draw(void);
extern void exhibit_fighter_beam_damage(u8 *, u8 *);
extern void exhibit_fighter_adjust_aim(u8 *, u8 *, s32, s32);
extern void exhibit_fighter_launch_shot(u8 *, u8 *);
extern void exhibit_fighter_melee_damage(u8 *, u8 *);
extern void exhibit_fighter_fire_shot(u8 *, u8 *);
extern void exhibit_fighter_tick_timers(u8 *);
extern void exhibit_fighter_track_target(u8 *, u8 *, s32);
extern void func_L01_003D4C00(void);
extern void font_string_width_unscaled(void);
extern void hud_l01_gauge_show(s32 a0, s32 idx, u8 flag, f32 f);
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern void fill_words(void *, s32, s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 moby_anim_frame_number(void *);

/* Per-frame update of a museum character that the player of another controller can drive: finds
   a connected pad, walks and spins it, and turns button presses into its attacks and animations,
   with a health bar. When pvars+0x950 is 1 it runs as a static display instead. */
void pad_controlled_exhibit_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 dpad_x;
    s32 dpad_y;
    s32 normal_aim;
    s32 hit_flags;
    s32 i;
    u32 pressed;

    if (*(s32 *)(pvars + 0x950) == 1) {
        exhibit_animation_viewer_update(moby);
        return;
    }
    if (frame_counter < 10) {
        exhibit_fighter_init(moby, pvars);
    }
    if (D_L24_002CF5B0[0] != 5) {
        return;
    }
    hud_l01_gauge_show(0, 1, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
    if (side_fighter_round_reset_ticks > 80) {
        side_fighter_round_reset_ticks = 0;
    }
    if (side_fighter_round_reset_ticks != 0) {
        side_fighter_round_reset_ticks = side_fighter_round_reset_ticks + 1;
        ((void (*)(u8 *))func_L01_003D4C00)(moby);
        *(u128_003A6BA8 *)(moby + 0x10) = *(u128_003A6BA8 *)(pvars + 0x910);
        moby_set_state(moby, 0, 1);
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 3);
        }
        *(f32 *)(pvars + 0x30) = *(s16 *)(pvars + 0x34);
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(s16 *)(pvars + 0x198) = 0;
        return;
    }
    dpad_x = 0;
    normal_aim = 1;
    dpad_y = 0;
    if (exhibit_fighter_take_hit(moby)) {
        moby_remove(moby);
        return;
    }
    exhibit_fighter_emit_particles(moby, pvars);
    if (*(f32 *)(moby + 0x10) < 273.0f) {
        *(f32 *)(moby + 0x10) = 273.0f;
    }
    if (284.0f < *(f32 *)(moby + 0x10)) {
        *(f32 *)(moby + 0x10) = 284.0f;
    }
    switch (moby[0x95]) {
    case 0:
        *(u128_003A6BA8 *)(pvars + 0x910) = *(u128_003A6BA8 *)(moby + 0x10);
        for (i = 1; i < 8; i++) {
            if (D_001CD0C0[i * 0x5C0 + 0x558] != 0) {
                exhibit_fighter_pad_index = i;
                break;
            }
        }
        if (exhibit_fighter_pad_index == 0) {
            return;
        }
        moby_set_state(moby, 0, 1);
        fill_words(pvars + 0x990, 0, 0x80);
        break;
    case 1:
        read_control_dpad(&dpad_x, &dpad_y);
        if (dpad_x > 0) {
            *(f32 *)(pvars + 0x948) = 0.0f;
        } else {
            *(f32 *)(pvars + 0x948) = 3.1415927f;
        }
        angle_approach(moby + 0xF8, *(f32 *)(pvars + 0x948), pvars + 0x944, 0.31415927f, 0.31415927f, 0.34906587f, 0);
        break;
    case 4:
        if (dpad_x > 0) {
            *(f32 *)(pvars + 0x948) = 1.5707964f;
        } else {
            *(f32 *)(pvars + 0x948) = 4.712389f;
        }
        angle_approach(moby + 0xF8, *(f32 *)(pvars + 0x948), pvars + 0x944, 0.31415927f, 0.31415927f, 0.34906587f, 0);
        break;
    case 3:
        if (dpad_x > 0) {
            *(f32 *)(pvars + 0x948) = 0.0f;
        } else {
            *(f32 *)(pvars + 0x948) = 3.1415927f;
        }
        angle_approach(moby + 0xF8, *(f32 *)(pvars + 0x948), pvars + 0x944, 0.31415927f, 0.31415927f, 0.34906587f, 0);
        break;
    case 5:
        hit_flags = enemy_knockback_update(moby, pvars + 0x160);
        if (hit_flags & 1) {
            side_fighter_round_reset_ticks++;
            ((void (*)(u8 *))func_L01_003D4C00)(moby);
            *(u128_003A6BA8 *)(moby + 0x10) = *(u128_003A6BA8 *)(pvars + 0x910);
            moby_set_state(moby, 0, 1);
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
            *(f32 *)(pvars + 0x30) = *(s16 *)(pvars + 0x34);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(s16 *)(pvars + 0x198) = 0;
            return;
        }
        if (hit_flags & 2) {
            moby_set_state(moby, 0, 1);
        }
        break;
    }

    switch (moby[0x20]) {
    case 11:
        *(u16 *)(moby + 0x96) += 7;
        draw_callback2_add(exhibit_fighter_rings_draw, moby);
        if ((f32)*(u16 *)(moby + 0x96) >= 180.0f) {
            exhibit_fighter_burst(moby);
            if ((f32)*(u16 *)(moby + 0x96) >= 220.0f) {
                moby_set_state(moby, 12, -1);
            }
        }
        break;
    case 10:
        {
            u8 *p = D_001CD0C0 + exhibit_fighter_pad_index * 0x5C0;
            if (*(u32 *)(p + 0x1A4) & 0x20) {
                moby_set_state(moby, 11, -1);
                break;
            }
        }
    case 0:
    case 12:
        if (dpad_y == 1) {
            *(u16 *)(moby + 0x96) += 5;
            if (*(u16 *)(moby + 0x96) >= 360) {
                *(u16 *)(moby + 0x96) = 0;
            }
            normal_aim = 0;
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 5);
            }
            if (moby[0x20] == 10) {
                draw_callback2_add(font_string_width_unscaled, moby);
            } else if (moby[0x20] != 12) {
                moby_set_state(moby, 10, -1);
            }
        } else {
            if (moby[0x20] != 0) {
                moby_set_state(moby, 0, -1);
                *(u16 *)(moby + 0x96) = 0;
            }
            if (dpad_x != 0) {
                if (moby[0x43] != 5) {
                    moby_anim_blend(moby, 5, 0, 5);
                }
                *(f32 *)(moby + 0x10) += (f32)dpad_x * 0.080000006f;
            } else if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 5);
            }
        }
        {
            u8 *p = D_001CD0C0 + exhibit_fighter_pad_index * 0x5C0;
            pressed = *(u32 *)(p + 0x1A4);
        }
        if (pressed & 0x40) {
            *(s32 *)(pvars + 0x930) = dpad_x;
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 2);
            }
            moby_set_state(moby, 9, 3);
        } else if (pressed & 0x80) {
            *(s32 *)(pvars + 0x930) = dpad_x;
            if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 2);
            }
            moby_set_state(moby, 5, 3);
            *(f32 *)(pvars + 0x98C) = 0.75f;
        } else if (pressed & 0x20) {
            *(s32 *)(pvars + 0x930) = dpad_x;
            if (moby[0x43] != 7) {
                moby_anim_blend(moby, 7, 0, 2);
            }
            moby_set_state(moby, 3, 3);
        } else if (pressed & 0x10) {
            *(s32 *)(pvars + 0x930) = dpad_x;
            if (moby[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, 0);
            }
            moby_set_state(moby, 6, 4);
        }
        break;
    case 6:
        moby_point_position(moby, 0, pvars + 0x970);
        if (moby[0x60] & 2) {
            *(s16 *)(pvars + 0x94E) = 0;
            *(s32 *)(pvars + 0x95C) = 1;
            *(s16 *)(pvars + 0x94C) = 0;
            if (moby[0x43] != 9) {
                moby_anim_blend(moby, 9, 0, 0);
            }
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        read_control_dpad(&dpad_x, &dpad_y);
        if ((*(s16 *)(pvars + 0x94E) == 0 && dpad_x < 0) || (*(s16 *)(pvars + 0x94E) == 1 && dpad_y < 0) ||
            (*(s16 *)(pvars + 0x94E) == 2 && dpad_x > 0) || (*(s16 *)(pvars + 0x94E) == 3 && dpad_y > 0)) {
            if (++*(s16 *)(pvars + 0x94E) == 4) {
                *(s16 *)(pvars + 0x94E) = 0;
            }
            if (*(s16 *)(pvars + 0x94E) & 1) {
                (*(s32 *)(pvars + 0x95C))++;
            }
            *(s16 *)(pvars + 0x94C) = 10;
        }
        draw_callback2_add(exhibit_fighter_beam_draw, moby);
        exhibit_fighter_beam_damage(moby, pvars);
        if (moby[0x60] & 2) {
            if (moby[0x43] != 10) {
                moby_anim_blend(moby, 10, 0, 0);
            }
            moby_set_state(moby, 8, -1);
        }
        break;
    case 9:
        if (anim_frame_reached(moby, 43.0f)) {
            if (*(s32 *)(pvars + 0x980) < 4) {
                (*(s32 *)(pvars + 0x980))++;
            }
            *(s32 *)(pvars + 0x984) = 0;
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 0, 1);
        }
        break;
    case 5: {
        f32 d;
        read_control_dpad(&dpad_x, &dpad_y);
        exhibit_fighter_adjust_aim(moby, pvars, dpad_x, dpad_y);
        d = moby_anim_frame_number(moby);
        if (d >= 20.0f && d <= 60.0f) {
            if (*(u16 *)(moby + 0x96) == 0) {
                exhibit_fighter_launch_shot(moby, pvars);
                *(u16 *)(moby + 0x96) = 30;
            }
            (*(u16 *)(moby + 0x96))--;
        }
    }
    case 8:
        if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 0, 1);
        }
        break;
    case 3: {
        f32 d = moby_anim_frame_number(moby);
        if (d == 17.0f || d == 40.0f) {
            exhibit_fighter_melee_damage(moby, pvars);
        }
        if (*(s32 *)(pvars + 0x980) != 0) {
            if (anim_frame_reached(moby, 17.0f)) {
                exhibit_fighter_fire_shot(moby, pvars);
            } else if (anim_frame_reached(moby, 38.0f)) {
                exhibit_fighter_fire_shot(moby, pvars);
            }
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 0, 1);
        }
        break;
    }
    }
    exhibit_fighter_tick_timers(moby);
    exhibit_fighter_track_target(moby, pvars, normal_aim);
}
/* localdecomp:end func_L24_003A6BA8 */
