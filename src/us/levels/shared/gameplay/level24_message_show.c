#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern s32 moby_state_entered(void *);
extern void hero_change_state_us(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern void autosave_request_us(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void request_level_change_us(s32, s32);

/* localdecomp:start func_L03_0034A448 */
extern ForceFieldCuboid *cuboids_starship_phoenix_us;
extern u8 game_camera_position_us[];
extern u8 code_entry_accepted_us[];
extern struct Pad *hero_pad_us;

/* Moby update: when `moby_state_entered` reports a hit it puts the hero in state 0x74, sets up a
 * scripted camera and clears a flag, then calls `autosave_request_us`; counts a timer up to 100 and starts
 * a level change on a button press. */
void level24_message_show_us(struct Moby *a0) {
    s32 *s1 = a0->pvar;

    if (moby_state_entered(a0) != 0) {
        a0->state_time = 0;
        hero_change_state_us(0x74, 1);
        camera_scripted_set(0, game_camera_position_us, game_camera_position_us + 0x10, 1, 0x78, 0);
        camera_scripted_set_angles(0, cuboids_starship_phoenix_us[*s1].pad0 + 0x70);
        camera_scripted_set_position(0, cuboids_starship_phoenix_us[*s1].pad0 + 0x30);
        code_entry_accepted_us[0] = 0;
        autosave_request_us(0, 3);
    }
    if (a0->state_time < 0x64) {
        a0->state_time += 1;
    }
    message_slot_show(0, 5, 0x1A5C, 1, 0, 0, 0);
    if (0x800 & hero_pad_us->pressed) {
        code_entry_accepted_us[0] = 0;
        request_level_change_us(3, 1);
    }
}
/* localdecomp:end func_L03_0034A448 */
