#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/system_types.h"

/* localdecomp:start func_L24_003A4FD0 */

__asm__(".extern D_L24_001DE340, 4");
extern s32 exhibit_fighter_pad_index_us;
extern u8 pad_records_us[];
extern s32 D_L24_001DF0C0_003A4FD0;
extern s32 D_L24_002CF570[];
extern s32 D_L24_001DD5B4_003A4FD0;

extern void exhibit_animation_viewer_update(u8 *);
extern void exhibit_fighter_init(u8 *, struct ExhibitFighterVars *);
extern s32 exhibit_fighter_take_hit(u8 *);
extern void exhibit_fighter_emit_particles_us(u8 *, struct ExhibitFighterVars *);
extern void read_control_dpad(s32 *, s32 *);
extern void exhibit_fighter_rings_draw(void);
extern void exhibit_fighter_burst_us(u8 *);
extern void exhibit_fighter_beam_draw_us(void);
extern void exhibit_fighter_beam_damage_us(u8 *, struct ExhibitFighterVars *);
extern void exhibit_fighter_adjust_aim(u8 *, struct ExhibitFighterVars *, s32, s32);
extern void exhibit_fighter_launch_shot_us(u8 *, struct ExhibitFighterVars *);
extern void exhibit_fighter_melee_damage(u8 *, struct ExhibitFighterVars *);
extern void exhibit_fighter_fire_shot(u8 *, struct ExhibitFighterVars *);
extern void exhibit_fighter_tick_timers(u8 *);
extern void exhibit_fighter_track_target_us(u8 *, struct ExhibitFighterVars *, s32);
extern void moby_empty_update_13(void);
extern void font_string_width_unscaled(void);
extern void hud_l01_gauge_show(s32 a0, s32 idx, u8 flag, f32 f);
extern void moby_remove_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void fill_words_us(void *, s32, s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void moby_point_position_us(void *, s32, void *);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 moby_anim_frame_number(void *);


/* Per-frame update of a museum character that the player of another controller can drive: finds a
   connected pad, walks and spins it, and turns button presses into its attacks and animations,
   with a health bar. When pvars+0x950 is 1 it runs as a static display instead. */
void pad_controlled_exhibit_update_us(struct Moby *o) {
    struct ExhibitFighterVars *v = o->pvar;
    s32 x;
    s32 y;
    s32 r;
    s32 res;
    s32 i;
    u32 btn;

    if (v->unk_950 == 1) {
        exhibit_animation_viewer_update(o);
        return;
    }
    if (D_L24_001DF0C0_003A4FD0 < 10) {
        exhibit_fighter_init(o, v);
    }
    if (D_L24_002CF570[0] != 5) {
        return;
    }
    hud_l01_gauge_show(0, 1, 0, v->damage.health / (f32)v->damage.max_health);
    if (D_L24_001DD5B4_003A4FD0 > 80) {
        D_L24_001DD5B4_003A4FD0 = 0;
    }
    if (D_L24_001DD5B4_003A4FD0 != 0) {
        D_L24_001DD5B4_003A4FD0 = D_L24_001DD5B4_003A4FD0 + 1;
        ((void (*)(u8 *))moby_empty_update_13)(o);
        o->position = v->unk_910;
        moby_set_state(o, 0, 1);
        if (o->cur_seq != 0) {
            moby_anim_blend_us(o, 0, 0, 4);
        }
        v->damage.health = v->damage.max_health;
        o->collision = o->pclass->collision;
        v->reaction.flags = 0;
        return;
    }
    x = 0;
    r = 1;
    y = 0;
    if (exhibit_fighter_take_hit(o)) {
        moby_remove_us(o);
        return;
    }
    exhibit_fighter_emit_particles_us(o, v);
    if (o->position.x < 273.0f) {
        o->position.x = 273.0f;
    }
    if (284.0f < o->position.x) {
        o->position.x = 284.0f;
    }
    switch (o->behavior) {
    case 0:
        v->unk_910 = o->position;
        for (i = 1; i < 8; i++) {
            if (pad_records_us[i * 0x5C0 + 0x558] != 0) {
                exhibit_fighter_pad_index_us = i;
                break;
            }
        }
        if (exhibit_fighter_pad_index_us == 0) {
            return;
        }
        moby_set_state(o, 0, 1);
        fill_words_us(&v->layer, 0, 0x80);
        break;
    case 1:
        read_control_dpad(&x, &y);
        if (x > 0) {
            v->rate = 0.0f;
        } else {
            v->rate = DEG_TO_RAD(180.0f);
        }
        angle_approach(&o->rotation.z, v->rate, v->goal, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, 0);
        break;
    case 4:
        if (x > 0) {
            v->rate = DEG_TO_RAD(90.0f);
        } else {
            v->rate = DEG_TO_RAD(270.0f);
        }
        angle_approach(&o->rotation.z, v->rate, v->goal, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, 0);
        break;
    case 3:
        if (x > 0) {
            v->rate = 0.0f;
        } else {
            v->rate = DEG_TO_RAD(180.0f);
        }
        angle_approach(&o->rotation.z, v->rate, v->goal, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, 0);
        break;
    case 5:
        res = enemy_knockback_update(o, &v->reaction);
        if (res & 1) {
            D_L24_001DD5B4_003A4FD0++;
            ((void (*)(u8 *))moby_empty_update_13)(o);
            o->position = v->unk_910;
            moby_set_state(o, 0, 1);
            if (o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 4);
            }
            v->damage.health = v->damage.max_health;
            o->collision = o->pclass->collision;
            v->reaction.flags = 0;
            return;
        }
        if (res & 2) {
            moby_set_state(o, 0, 1);
        }
        break;
    }

    switch (o->state) {
    case 11:
        o->state_time += 7;
        draw_callback2_add(exhibit_fighter_rings_draw, o);
        if ((f32)o->state_time >= 180.0f) {
            exhibit_fighter_burst_us(o);
            if ((f32)o->state_time >= 220.0f) {
                moby_set_state(o, 12, -1);
            }
        }
        break;
    case 10:
        {
            u8 *p = pad_records_us + exhibit_fighter_pad_index_us * 0x5C0;
            if (((PadControlledExhibitUpdateData *)p)->unk_1A4 & 0x20) {
                moby_set_state(o, 11, -1);
                break;
            }
        }
    case 0:
    case 12:
        if (y == 1) {
            o->state_time += 5;
            if (o->state_time >= 360) {
                o->state_time = 0;
            }
            r = 0;
            if (o->cur_seq != 1) {
                moby_anim_blend_us(o, 1, 0, 6);
            }
            if (o->state == 10) {
                draw_callback2_add(font_string_width_unscaled, o);
            } else if (o->state != 12) {
                moby_set_state(o, 10, -1);
            }
        } else {
            if (o->state != 0) {
                moby_set_state(o, 0, -1);
                o->state_time = 0;
            }
            if (x != 0) {
                if (o->cur_seq != 5) {
                    moby_anim_blend_us(o, 5, 0, 6);
                }
                o->position.x += (f32)x * 0.06666667f;
            } else if (o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 6);
            }
        }
        {
            u8 *p = pad_records_us + exhibit_fighter_pad_index_us * 0x5C0;
            btn = ((PadControlledExhibitUpdateData *)p)->unk_1A4;
        }
        if (btn & 0x40) {
            v->dpad_x = x;
            if (o->cur_seq != 3) {
                moby_anim_blend_us(o, 3, 0, 3);
            }
            moby_set_state(o, 9, 3);
        } else if (btn & 0x80) {
            v->dpad_x = x;
            if (o->cur_seq != 4) {
                moby_anim_blend_us(o, 4, 0, 3);
            }
            moby_set_state(o, 5, 3);
            v->unk_98C = 0.75f;
        } else if (btn & 0x20) {
            v->dpad_x = x;
            if (o->cur_seq != 7) {
                moby_anim_blend_us(o, 7, 0, 3);
            }
            moby_set_state(o, 3, 3);
        } else if (btn & 0x10) {
            v->dpad_x = x;
            if (o->cur_seq != 8) {
                moby_anim_blend_us(o, 8, 0, 0);
            }
            moby_set_state(o, 6, 4);
        }
        break;
    case 6:
        moby_point_position_us(o, 0, &v->unk_970);
        if (o->anim_flags & 2) {
            v->unk_94E = 0;
            v->charge = 1;
            v->charge_timer = 0;
            if (o->cur_seq != 9) {
                moby_anim_blend_us(o, 9, 0, 0);
            }
            moby_set_state(o, 7, -1);
        }
        break;
    case 7:
        read_control_dpad(&x, &y);
        if ((v->unk_94E == 0 && x < 0) || (v->unk_94E == 1 && y < 0) ||
            (v->unk_94E == 2 && x > 0) || (v->unk_94E == 3 && y > 0)) {
            if (++v->unk_94E == 4) {
                v->unk_94E = 0;
            }
            if (v->unk_94E & 1) {
                (v->charge)++;
            }
            v->charge_timer = 10;
        }
        draw_callback2_add(exhibit_fighter_beam_draw_us, o);
        exhibit_fighter_beam_damage_us(o, v);
        if (o->anim_flags & 2) {
            if (o->cur_seq != 10) {
                moby_anim_blend_us(o, 10, 0, 0);
            }
            moby_set_state(o, 8, -1);
        }
        break;
    case 9:
        if (anim_frame_reached_us(o, 43.0f)) {
            if (v->power_level < 4) {
                (v->power_level)++;
            }
            v->power_frames = 0;
        }
        if (o->anim_flags & 2) {
            if (o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 10);
            }
            moby_set_state(o, 0, 1);
        }
        break;
    case 5: {
        f32 d;
        read_control_dpad(&x, &y);
        exhibit_fighter_adjust_aim(o, v, x, y);
        d = moby_anim_frame_number(o);
        if (d >= 20.0f && d <= 60.0f) {
            if (o->state_time == 0) {
                exhibit_fighter_launch_shot_us(o, v);
                o->state_time = 30;
            }
            (o->state_time)--;
        }
    }
    case 8:
        if (o->anim_flags & 2) {
            if (o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 10);
            }
            moby_set_state(o, 0, 1);
        }
        break;
    case 3: {
        f32 d = moby_anim_frame_number(o);
        if (d == 17.0f || d == 40.0f) {
            exhibit_fighter_melee_damage(o, v);
        }
        if (v->power_level != 0) {
            if (anim_frame_reached_us(o, 17.0f)) {
                exhibit_fighter_fire_shot(o, v);
            } else if (anim_frame_reached_us(o, 38.0f)) {
                exhibit_fighter_fire_shot(o, v);
            }
        }
        if (o->anim_flags & 2) {
            if (o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 10);
            }
            moby_set_state(o, 0, 1);
        }
        break;
    }
    }
    exhibit_fighter_tick_timers(o);
    exhibit_fighter_track_target_us(o, v, r);
}
/* localdecomp:end func_L24_003A4FD0 */
