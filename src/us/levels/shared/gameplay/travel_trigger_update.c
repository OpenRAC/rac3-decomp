#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `travel_trigger_update`. Constants changed from PAL to NTSC-U: 0.04 ->
 * 0.0333333; 71 -> 85; 84 -> 101; 0.06 -> 0.05; 108 -> 130.
 */
/* localdecomp:start func_L02_003A32D0 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
} TravelTriggerVars;


extern void camera_flythrough_reset(s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void camera_flythrough_start(s32);
extern void hero_move_to(void *, s32, f32);
extern void request_level_change_us(s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void checkpoint_save(u8 *, u8 *);
extern void message_show(s32, s32, s32);
extern s32 camera_flythrough_finished(s32);
extern void hero_change_state_florana_us(s32, s32);

extern s32 level_current_us;
extern struct Pad *hero_pad_us;
extern u8 hero_position_us[];
extern u8 story_flags_us[];
extern s32 message_slot0_owner_florana_us[];
extern u8 *cuboids_florana_us;
extern f32 screen_fade_level_florana_us;

/* Update of a travel trigger. While the hero stands in its cuboid it shows a prompt and, on the
   button press, changes level, starts a camera flythrough, walks the hero to a cuboid, or fades
   out, loads a level chunk and teleports him to the destination cuboid. */
void travel_trigger_update_us(struct Moby *a0) {
    struct TravelTriggerVars *p = a0->pvar;
    s32 mode;

    if (p->flythrough != -1 && a0->class_byte == 0) {
        a0->class_byte = 1;
        camera_flythrough_reset(p->flythrough);
    }
    if (a0->state == 0) {
        a0->update_dist = 0xFF;
        if (level_current_us == 4) {
            if (point_in_cuboid_us(hero_position_us, p->trigger_cuboid, 0)) {
                message_slot_show(0, 9, 0xA48, 1, 0, 0, 0);
                if (hero_pad_us->pressed == 0x10 && message_slot0_owner_florana_us[0] == 9) {
                    moby_set_state(a0, 1, -1);
                }
            }
        } else if (level_current_us == 8 || level_current_us == 0x1B || level_current_us == 0x1C) {
            if (level_current_us == 8 && p->destination == 0x1B && story_flags_us[0x17] == 1) {
            } else if (point_in_cuboid_us(hero_position_us, p->trigger_cuboid, 0)) {
                switch (p->prompt_kind) {
                case 1:
                    break;
                case 0:
                    message_slot_show(0, 9, 0xC53, 1, 0, 0, 0);
                    break;
                case 2:
                    message_slot_show(0, 9, 0x850, 1, 0, 0, 0);
                    break;
                case 3:
                    message_slot_show(0, 9, 0xC54, 1, 0, 0, 0);
                    break;
                default:
                    message_slot_show(0, 9, 0x850, 1, 0, 0, 0);
                    break;
                }
                mode = level_current_us;
                if ((mode == 0x1B && p->prompt_kind == 1)
                    || (hero_pad_us->pressed == 0x10 && message_slot0_owner_florana_us[0] == 9)) {
                    if (p->dest_cuboid == -1) {
                        if (mode == 0x1C && p->destination == 8) {
                            story_flags_us[0x17] = 1;
                        }
                        if (p->destination == 0x1B) {
                            story_flags_us[0x17] = 1;
                        }
                        if (p->flythrough != -1) {
                            moby_set_state(a0, 3, -1);
                            camera_flythrough_start(p->flythrough);
                        } else if (p->walk_cuboid != -1) {
                            TravelCuboid *r;
                            moby_set_state(a0, 4, -1);
                            r = (TravelCuboid *)(cuboids_florana_us + (p->walk_cuboid << 7));
                            hero_move_to(r->position, 0, r->yaw);
                        } else {
                            request_level_change_us(p->destination, 1);
                        }
                    } else {
                        moby_set_state(a0, 1, -1);
                    }
                }
            }
        } else {
            if (point_in_cuboid_us(hero_position_us, p->trigger_cuboid, 0)) {
                moby_set_state(a0, 1, -1);
            }
        }
    }
    if (a0->state == 1) {
        f32 one = 1.0f;
        approach_float_us(&screen_fade_level_florana_us, one, 0.0333333351f);
        if (screen_fade_level_florana_us == one) {
            screen_fade_level_florana_us = 1.5f;
        }
        if (one <= screen_fade_level_florana_us) {
            TravelCuboid *r;
            level_chunk_load(p->destination, 0);
            r = (TravelCuboid *)(cuboids_florana_us + (p->dest_cuboid << 7));
            hero_teleport(r->position, r->unk_70, 0, 1);
            checkpoint_save(r->position, r->unk_70);
            if (level_current_us == 2 && r->unk_38 < 50.0f) {
                message_show(0xC7A, -1, 0);
            }
            moby_set_state(a0, 2, -1);
        }
    }
    if (a0->state == 2) {
        f32 zero = 0.0f;
        approach_float_us(&screen_fade_level_florana_us, zero, 0.0333333351f);
        if (screen_fade_level_florana_us <= zero) {
            screen_fade_level_florana_us = zero;
            moby_set_state(a0, 0, -1);
        }
    }
    if (a0->state == 3) {
        if (camera_flythrough_finished(p->flythrough)) {
            request_level_change_us(p->destination, 1);
        }
    }
    if (a0->state == 4) {
        a0->state_time += 1;
        if (a0->state_time == 0x55) {
            hero_change_state_florana_us(0x69, 1);
        }
        if (a0->state_time >= 0x65) {
            approach_float_us(&screen_fade_level_florana_us, 1.0f, 0.0500000045f);
        }
        if (a0->state_time == 0x82) {
            request_level_change_us(p->destination, 1);
        }
    }
}
/* localdecomp:end func_L02_003A32D0 */
