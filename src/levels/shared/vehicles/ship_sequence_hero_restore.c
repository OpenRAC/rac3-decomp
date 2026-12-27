#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/vehicles/ship_sequence_hero_restore.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L01_004ACDB0 */

extern struct Hero hero;
extern ShipSequenceState D_0016C580;
extern s32 level_custom_gravity;
extern s32 level_custom_gravity_004ACDB0;
__asm__(".extern D_L01_001D673C_004ACDB0, 4");
extern u8 camera_setting[];

extern void stream_resume(void);
extern void hero_update_item_visibility(void);
extern void hero_change_to_idle(s32);
extern void hero_walk_in_from_behind(void);
extern void screen_fade_in_start(s32, f32);
extern void pad_history_clear(s32);
extern f32 angle_add(f32, f32);
extern void hero_teleport(void *, void *, s32, s32);

/*
 * Puts the hero back after the departure sequence: at the saved spot (two facings are tried,
 * chosen by the camera setting), or idle when the sequence's halfword is set; then resets the
 * camera and pad history.
 */
void ship_sequence_hero_restore(void) {
    vu0_v4 facing;
    u8 *spot;
    ShipSequenceState *sequence;
    u8 view_setting;

    stream_resume();
    hero.look_cam_ready = 0;
    hero_update_item_visibility();
    sequence = &D_0016C580;
    if (sequence->unk_2A != 0) {
        hero_change_to_idle(1);
        hero.look_cam_ready = 0;
        hero_update_item_visibility();
        if (level_custom_gravity == 0) {
            hero_walk_in_from_behind();
        }
        screen_fade_in_start(0, 7.0f);
        pad_history_clear(0);
        return;
    }
    if (level_custom_gravity_004ACDB0 == 0) {
        facing = sequence->angles;
        view_setting = camera_setting[0];
        if (view_setting == 0) {
            spot = sequence->position;
            facing.z = angle_add(sequence->angles.z, -1.08f);
            hero_teleport(spot, &facing, 0, 1);
            facing.z = angle_add(sequence->angles.z, 1.22f);
            hero_teleport(spot, &facing, 0, 0);
        } else {
            if (view_setting == 2) {
                facing.z = angle_add(sequence->angles.z, -0.15f);
                hero_teleport(sequence->position, &facing, 0, 1);
            } else {
                facing.z = angle_add(sequence->angles.z, -0.95f);
                hero_teleport(sequence->position, &facing, 0, 1);
            }
        }
    } else {
        hero_teleport(sequence->position, &sequence->angles, 0, 1);
    }
    screen_fade_in_start(0, 7.0f);
    pad_history_clear(0);
}
/* localdecomp:end func_L01_004ACDB0 */
