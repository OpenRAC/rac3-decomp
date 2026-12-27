#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_003A51F0 */
typedef struct {
    s32 trigger_cuboid;
    s32 dest_cuboid;
    s32 destination;
    s32 prompt_kind;
    s32 flythrough;
    s32 walk_cuboid;
} TravelTriggerVars;


extern void camera_flythrough_reset(s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void camera_flythrough_start(s32);
extern void hero_move_to(void *, s32, f32);
extern void request_level_change(s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void checkpoint_save(u8 *, u8 *);
extern void message_show(s32, s32, s32);
extern s32 camera_flythrough_finished(s32);
extern void hero_change_state_florana(s32, s32);

extern s32 level_current;
extern struct Pad *hero_pad;
extern u8 hero_position[];
extern u8 story_flags[];
extern s32 message_slot0_owner[];
extern u8 *cuboids;
extern f32 screen_fade_level;

/* Update of a travel trigger. While the hero stands in its cuboid it shows a prompt and, on the
   button press, changes level, starts a camera flythrough, walks the hero to a cuboid, or fades
   out, loads a level chunk and teleports him to the destination cuboid. */
void travel_trigger_update(struct Moby *moby) {
    struct TravelTriggerVars *vars = moby->pvar;
    s32 level;

    if (vars->flythrough != -1 && moby->class_byte == 0) {
        moby->class_byte = 1;
        camera_flythrough_reset(vars->flythrough);
    }
    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        if (level_current == 4) {
            if (point_in_cuboid(hero_position, vars->trigger_cuboid, 0)) {
                message_slot_show(0, 9, 0xA48, 1, 0, 0, 0);
                if (hero_pad->pressed == 0x10 && message_slot0_owner[0] == 9) {
                    moby_set_state(moby, 1, -1);
                }
            }
        } else if (level_current == 8 || level_current == 0x1B || level_current == 0x1C) {
            if (level_current == 8 && vars->destination == 0x1B && story_flags[0x17] == 1) {
            } else if (point_in_cuboid(hero_position, vars->trigger_cuboid, 0)) {
                switch (vars->prompt_kind) {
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
                level = level_current;
                if ((level == 0x1B && vars->prompt_kind == 1)
                    || (hero_pad->pressed == 0x10 && message_slot0_owner[0] == 9)) {
                    if (vars->dest_cuboid == -1) {
                        if (level == 0x1C && vars->destination == 8) {
                            story_flags[0x17] = 1;
                        }
                        if (vars->destination == 0x1B) {
                            story_flags[0x17] = 1;
                        }
                        if (vars->flythrough != -1) {
                            moby_set_state(moby, 3, -1);
                            camera_flythrough_start(vars->flythrough);
                        } else if (vars->walk_cuboid != -1) {
                            TravelCuboid *cuboid;
                            moby_set_state(moby, 4, -1);
                            cuboid = (TravelCuboid *)(cuboids + (vars->walk_cuboid << 7));
                            hero_move_to(cuboid->position, 0, cuboid->yaw);
                        } else {
                            request_level_change(vars->destination, 1);
                        }
                    } else {
                        moby_set_state(moby, 1, -1);
                    }
                }
            }
        } else {
            if (point_in_cuboid(hero_position, vars->trigger_cuboid, 0)) {
                moby_set_state(moby, 1, -1);
            }
        }
    }
    /* State 1 fades out, then moves the hero; state 2 fades back in. */
    if (moby->state == 1) {
        f32 one = 1.0f;
        approach_float(&screen_fade_level, one, 0.040000003f);
        if (screen_fade_level == one) {
            screen_fade_level = 1.5f;
        }
        if (one <= screen_fade_level) {
            TravelCuboid *cuboid;
            level_chunk_load(vars->destination, 0);
            cuboid = (TravelCuboid *)(cuboids + (vars->dest_cuboid << 7));
            hero_teleport(cuboid->position, cuboid->unk_70, 0, 1);
            checkpoint_save(cuboid->position, cuboid->unk_70);
            if (level_current == 2 && cuboid->unk_38 < 50.0f) {
                message_show(0xC7A, -1, 0);
            }
            moby_set_state(moby, 2, -1);
        }
    }
    if (moby->state == 2) {
        f32 zero = 0.0f;
        approach_float(&screen_fade_level, zero, 0.040000003f);
        if (screen_fade_level <= zero) {
            screen_fade_level = zero;
            moby_set_state(moby, 0, -1);
        }
    }
    /* State 3 waits for the flythrough, state 4 for a timed fade, then both change level. */
    if (moby->state == 3) {
        if (camera_flythrough_finished(vars->flythrough)) {
            request_level_change(vars->destination, 1);
        }
    }
    if (moby->state == 4) {
        moby->state_time += 1;
        if (moby->state_time == 0x47) {
            hero_change_state_florana(0x69, 1);
        }
        if (moby->state_time >= 0x54) {
            approach_float(&screen_fade_level, 1.0f, 0.060000002f);
        }
        if (moby->state_time == 0x6C) {
            request_level_change(vars->destination, 1);
        }
    }
}
/* localdecomp:end func_L02_003A51F0 */
