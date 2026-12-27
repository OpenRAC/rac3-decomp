#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "pvars/levels.h"
#include "structs/moby.h"
#include "structs/pad.h"

/* localdecomp:start func_L03_0034AF98 */
extern s32 level_change_source_level;
extern s32 level_current;
extern void autosave_request(s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_remove(struct Moby *);
/* Set-up state: goes on to state 1 when the current level is 24 or 1337, and removes the moby
   otherwise. */
void level24_message_setup(struct Moby *moby) {
    moby->update_dist = 255;
    autosave_request(0, level_change_source_level);
    if (level_current == 1337 || level_current == 24) {
        moby_set_state(moby, 1, -1);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L03_0034AF98 */

/* localdecomp:start func_L03_0034B008 */
extern s32 moby_state_entered(void *);
extern void hero_change_state(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void request_level_change(s32, s32);
extern u8 game_camera_position[];
extern u8 *cuboids;
extern u8 code_entry_accepted[];
extern struct Pad *hero_pad;

/* State 2 of the moby: on entry switches to a scripted camera built from the cuboid at pvars +0,
   then shows message 0x1A5C; Start requests a change to level 3. */
void level24_message_show(struct Moby *moby) {
    struct ClassL03_0034ac40Vars *pvars = moby->pvar;
    u16 frames;
    if (moby_state_entered(moby) != 0) {
        moby->state_time = 0;
        hero_change_state(0x74, 1);
        camera_scripted_set(0, game_camera_position, game_camera_position + 0x10, 1, 0x64, 0);
        camera_scripted_set_angles(0, cuboids + (pvars->cuboid_index << 7) + 0x70);
        camera_scripted_set_position(0, cuboids + (pvars->cuboid_index << 7) + 0x30);
        code_entry_accepted[0] = 0;
        autosave_request(0, 3);
    }
    frames = moby->state_time;
    if (frames < 0x64) {
        moby->state_time = frames + 1;
    }
    message_slot_show(0, 5, 0x1A5C, 1, 0, 0, 0);
    if (hero_pad->pressed & 0x800) {
        code_entry_accepted[0] = 0;
        request_level_change(3, 1);
    }
}
/* localdecomp:end func_L03_0034B008 */
