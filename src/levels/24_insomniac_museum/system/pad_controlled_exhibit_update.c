#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/system_types.h"

/* localdecomp:start func_L24_003A6BA8 */

__asm__(".extern D_001DE300, 4");
extern s32 exhibit_fighter_pad_index;
extern u8 D_001CD0C0[];
extern s32 frame_counter;
extern s32 D_L24_002CF5B0[];
extern s32 side_fighter_round_reset_ticks;

extern void exhibit_animation_viewer_update(u8 *);
extern void exhibit_fighter_init(u8 *, struct ExhibitFighterVars *);
extern s32 exhibit_fighter_take_hit(u8 *);
extern void exhibit_fighter_emit_particles(u8 *, struct ExhibitFighterVars *);
extern void read_control_dpad(s32 *, s32 *);
extern void exhibit_fighter_rings_draw(void);
extern void exhibit_fighter_burst(u8 *);
extern void exhibit_fighter_beam_draw(void);
extern void exhibit_fighter_beam_damage(u8 *, struct ExhibitFighterVars *);
extern void exhibit_fighter_adjust_aim(u8 *, struct ExhibitFighterVars *, s32, s32);
extern void exhibit_fighter_launch_shot(u8 *, struct ExhibitFighterVars *);
extern void exhibit_fighter_melee_damage(u8 *, struct ExhibitFighterVars *);
extern void exhibit_fighter_fire_shot(u8 *, struct ExhibitFighterVars *);
extern void exhibit_fighter_tick_timers(u8 *);
extern void exhibit_fighter_track_target(u8 *, struct ExhibitFighterVars *, s32);
extern void moby_empty_update_13(void);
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
void pad_controlled_exhibit_update(struct Moby *moby) {
    struct ExhibitFighterVars *pvars = moby->pvar;
    s32 dpad_x;
    s32 dpad_y;
    s32 normal_aim;
    s32 hit_flags;
    s32 i;
    u32 pressed;

    if (pvars->unk_950 == 1) {
        exhibit_animation_viewer_update(moby);
        return;
    }
    if (frame_counter < 10) {
        exhibit_fighter_init(moby, pvars);
    }
    if (D_L24_002CF5B0[0] != 5) {
        return;
    }
    hud_l01_gauge_show(0, 1, 0, pvars->damage.health / (f32)pvars->damage.max_health);
    if (side_fighter_round_reset_ticks > 80) {
        side_fighter_round_reset_ticks = 0;
    }
    if (side_fighter_round_reset_ticks != 0) {
        side_fighter_round_reset_ticks = side_fighter_round_reset_ticks + 1;
        ((void (*)(u8 *))moby_empty_update_13)(moby);
        moby->position = pvars->unk_910;
        moby_set_state(moby, 0, 1);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 3);
        }
        pvars->damage.health = pvars->damage.max_health;
        moby->collision = moby->pclass->collision;
        pvars->reaction.flags = 0;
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
    if (moby->position.x < 273.0f) {
        moby->position.x = 273.0f;
    }
    if (284.0f < moby->position.x) {
        moby->position.x = 284.0f;
    }
    switch (moby->behavior) {
    case 0:
        pvars->unk_910 = moby->position;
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
        fill_words(&pvars->layer, 0, 0x80);
        break;
    case 1:
        read_control_dpad(&dpad_x, &dpad_y);
        if (dpad_x > 0) {
            pvars->rate = 0.0f;
        } else {
            pvars->rate = 3.1415927f;
        }
        angle_approach(&moby->rotation.z, pvars->rate, pvars->goal, 0.31415927f, 0.31415927f, 0.34906587f, 0);
        break;
    case 4:
        if (dpad_x > 0) {
            pvars->rate = 1.5707964f;
        } else {
            pvars->rate = 4.712389f;
        }
        angle_approach(&moby->rotation.z, pvars->rate, pvars->goal, 0.31415927f, 0.31415927f, 0.34906587f, 0);
        break;
    case 3:
        if (dpad_x > 0) {
            pvars->rate = 0.0f;
        } else {
            pvars->rate = 3.1415927f;
        }
        angle_approach(&moby->rotation.z, pvars->rate, pvars->goal, 0.31415927f, 0.31415927f, 0.34906587f, 0);
        break;
    case 5:
        hit_flags = enemy_knockback_update(moby, &pvars->reaction);
        if (hit_flags & 1) {
            side_fighter_round_reset_ticks++;
            ((void (*)(u8 *))moby_empty_update_13)(moby);
            moby->position = pvars->unk_910;
            moby_set_state(moby, 0, 1);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
            pvars->damage.health = pvars->damage.max_health;
            moby->collision = moby->pclass->collision;
            pvars->reaction.flags = 0;
            return;
        }
        if (hit_flags & 2) {
            moby_set_state(moby, 0, 1);
        }
        break;
    }

    switch (moby->state) {
    case 11:
        moby->state_time += 7;
        draw_callback2_add(exhibit_fighter_rings_draw, moby);
        if ((f32)moby->state_time >= 180.0f) {
            exhibit_fighter_burst(moby);
            if ((f32)moby->state_time >= 220.0f) {
                moby_set_state(moby, 12, -1);
            }
        }
        break;
    case 10:
        {
            u8 *p = D_001CD0C0 + exhibit_fighter_pad_index * 0x5C0;
            if (((PadControlledExhibitUpdateData *)p)->unk_1A4 & 0x20) {
                moby_set_state(moby, 11, -1);
                break;
            }
        }
    case 0:
    case 12:
        if (dpad_y == 1) {
            moby->state_time += 5;
            if (moby->state_time >= 360) {
                moby->state_time = 0;
            }
            normal_aim = 0;
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 5);
            }
            if (moby->state == 10) {
                draw_callback2_add(font_string_width_unscaled, moby);
            } else if (moby->state != 12) {
                moby_set_state(moby, 10, -1);
            }
        } else {
            if (moby->state != 0) {
                moby_set_state(moby, 0, -1);
                moby->state_time = 0;
            }
            if (dpad_x != 0) {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 5);
                }
                moby->position.x += (f32)dpad_x * 0.080000006f;
            } else if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 5);
            }
        }
        {
            u8 *p = D_001CD0C0 + exhibit_fighter_pad_index * 0x5C0;
            pressed = ((PadControlledExhibitUpdateData *)p)->unk_1A4;
        }
        if (pressed & 0x40) {
            pvars->dpad_x = dpad_x;
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 2);
            }
            moby_set_state(moby, 9, 3);
        } else if (pressed & 0x80) {
            pvars->dpad_x = dpad_x;
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 2);
            }
            moby_set_state(moby, 5, 3);
            pvars->unk_98C = 0.75f;
        } else if (pressed & 0x20) {
            pvars->dpad_x = dpad_x;
            if (moby->cur_seq != 7) {
                moby_anim_blend(moby, 7, 0, 2);
            }
            moby_set_state(moby, 3, 3);
        } else if (pressed & 0x10) {
            pvars->dpad_x = dpad_x;
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 0);
            }
            moby_set_state(moby, 6, 4);
        }
        break;
    case 6:
        moby_point_position(moby, 0, &pvars->unk_970);
        if (moby->anim_flags & 2) {
            pvars->unk_94E = 0;
            pvars->charge = 1;
            pvars->charge_timer = 0;
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 0);
            }
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        read_control_dpad(&dpad_x, &dpad_y);
        if ((pvars->unk_94E == 0 && dpad_x < 0) || (pvars->unk_94E == 1 && dpad_y < 0) ||
            (pvars->unk_94E == 2 && dpad_x > 0) || (pvars->unk_94E == 3 && dpad_y > 0)) {
            if (++pvars->unk_94E == 4) {
                pvars->unk_94E = 0;
            }
            if (pvars->unk_94E & 1) {
                (pvars->charge)++;
            }
            pvars->charge_timer = 10;
        }
        draw_callback2_add(exhibit_fighter_beam_draw, moby);
        exhibit_fighter_beam_damage(moby, pvars);
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 10) {
                moby_anim_blend(moby, 10, 0, 0);
            }
            moby_set_state(moby, 8, -1);
        }
        break;
    case 9:
        if (anim_frame_reached(moby, 43.0f)) {
            if (pvars->power_level < 4) {
                (pvars->power_level)++;
            }
            pvars->power_frames = 0;
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) {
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
            if (moby->state_time == 0) {
                exhibit_fighter_launch_shot(moby, pvars);
                moby->state_time = 30;
            }
            (moby->state_time)--;
        }
    }
    case 8:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) {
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
        if (pvars->power_level != 0) {
            if (anim_frame_reached(moby, 17.0f)) {
                exhibit_fighter_fire_shot(moby, pvars);
            } else if (anim_frame_reached(moby, 38.0f)) {
                exhibit_fighter_fire_shot(moby, pvars);
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) {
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
