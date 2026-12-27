#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
/* localdecomp:start func_L03_00323750 */


extern struct Hero hero_us;
extern s32 level_current_us;
extern u8 progress_flags_us[];
extern struct Pad *hero_pad_us;
extern s32 message_slot0_owner_us __attribute__((section(".data")));
extern u8 *moby_array_us;
extern u8 look_ready_us __attribute__((section(".data")));
extern u8 code_entry_accepted_us __attribute__((section(".data")));
extern f32 teleporter_ease_accel_us;
__asm__(".extern D_L03_001DCAA8, 4");
extern f32 teleporter_ease_decel_us;
__asm__(".extern D_L03_001DCAAC, 4");
extern f32 D_L03_001DCAB0_00323750;
__asm__(".extern D_L03_001DCAB0_00323750, 4");
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void teleporter_l03_show_prompt(struct Moby *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void hero_move_to(void *, s32, f32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern s32 hero_move_to_status(void);
extern s32 timer_tick_us(void *);
extern void hero_state_stop_or_run_us(void);
extern void request_level_change_us(s32, s32);
extern void draw_callback2_add(void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern void draw_moby_radius_ring();

/* Updates a teleporter pad. When the hero stands on it and presses Triangle he is walked to its
   center, a ring rises around him, and he is moved to the destination moby's position or sent to
   another level. */
void teleporter_update_us(struct Moby *o) {
    struct TeleporterVars *st = o->pvar;
    struct Moby *t;
    struct Teleporter2Vars *q;
    vu0_v4 v;
    s32 r;

    if (st->unk_38 == 0) {
        if (hero_us.ground_moby != o) {
            return;
        }
        if (hero_us.air_frames != 0) {
            return;
        }
        message_slot_show(0, 0xC, 0x14D6, 1, 0, 0, 0);
        return;
    }
    switch (o->state) {
    case 0:
        o->state = 1;
        break;
    case 1:
        if (st->unlock_flag < 0 || (progress_flags_us[st->unlock_flag + (level_current_us << 4)] & 0x80)) {
            if (st->destination == -1 && st->unk_40 == 0 && st->unk_3C == 0 && st->unk_44 == 0) {
                return;
            }
            if (hero_us.ground_moby != o) {
                return;
            }
            if (hero_us.air_frames != 0) {
                return;
            }
            teleporter_l03_show_prompt(o);
            if ((hero_pad_us->pressed & 0x10) == 0) {
                return;
            }
            if (message_slot0_owner_us != 0xC) {
                return;
            }
            moby_play_sound_us(0, 0, o);
            o->state = 2;
            st->vel_x = 0.0f;
            st->vel2_x = 0.0f;
            hero_move_to(&o->position, 0, o->rotation.z);
            st->walk_timer = 180;
            ball_damage_pushed(o, 1.5f, (s32)(&o->position), 0x10000, 20.0f, 1.0f, 0, 1, 0);
        }
        break;
    case 2:
        r = hero_move_to_status();
        if (r == 2) {
            st->unk_34 = 1.95f;
            o->state = 3;
        } else if (r == 0) {
            o->state = 4;
        } else if (timer_tick_us(&st->walk_timer) != 0) {
            hero_state_stop_or_run_us();
            o->state = 1;
        }
        break;
    case 3:
        if (st->unk_34 == 0.0f) {
            if (st->unk_3C == 0 && st->unk_40 == 0) {
                s32 idx = st->destination;
                t = moby_array_us + (idx << 8);
                if (st->alt_destination != -1 && (progress_flags_us[st->alt_flag + (level_current_us << 4)] & 0x80)) {
                    t = moby_array_us + (st->alt_destination << 8);
                }
                q = t->pvar;
                v = t->position;
                v.z = v.z + 0.2f;
                hero_teleport(&v, &t->rotation, 0, 1);
                look_ready_us = 1;
                t->state = 4;
                q->unk_34 = 0;
                q->unk_28 = 0;
                q->unk_2C = 0;
                q->unk_20 = 1.0f;
                q->unk_24 = 1.0f;
                moby_play_sound_us(1, 0, t);
                o->state = 1;
                st->pos_x = 0.0f;
                st->pos2_x = 0.0f;
                st->vel_x = 0.0f;
                st->vel2_x = 0.0f;
                st->unk_34 = 1.95f;
            } else {
                if (st->unk_40 != 0) {
                    code_entry_accepted_us = 0;
                    request_level_change_us(0x10, 1);
                } else {
                    code_entry_accepted_us = 0;
                    request_level_change_us(0x18, 1);
                }
            }
        } else {
            draw_callback2_add(draw_moby_radius_ring, o);
            approach_float_us(&st->unk_34, 0.0f, 0.0666666701f);
        }
        break;
    case 4:
        if (st->unk_34 < 1.95f) {
            draw_callback2_add(draw_moby_radius_ring, o);
            approach_float_us(&st->unk_34, 1.95f, 0.0666666701f);
        } else if (st->pos2_x > 0.0f) {
            approach_eased_us(&st->pos2_x, &st->vel_x, 0.0f, teleporter_ease_accel_us * 0.000277777785f, teleporter_ease_decel_us * 0.000277777785f, D_L03_001DCAB0_00323750 * 0.0166666675f);
        } else if (st->pos_x > 0.0f) {
            approach_eased_us(&st->pos_x, &st->vel2_x, 0.0f, teleporter_ease_accel_us * 0.000277777785f, teleporter_ease_decel_us * 0.000277777785f, D_L03_001DCAB0_00323750 * 0.0166666675f);
        } else {
            o->state = 1;
        }
        break;
    }
}
/* localdecomp:end func_L03_00323750 */
