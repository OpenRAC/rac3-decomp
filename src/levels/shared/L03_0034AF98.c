#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"

/* localdecomp:start func_L03_0034AF98 */
extern s32 level_change_source_level;
extern s32 level_current;
extern void autosave_request(s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_remove(u8 *);
/* Set-up state: goes on to state 1 when the current level is 24 or 1337, and removes the moby
   otherwise. */
void func_L03_0034AF98(u8 *moby) {
    moby[48] = 255;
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
extern u8 *hero_pad;

/* State 2 of the moby: on entry switches to a scripted camera built from the cuboid at pvars +0,
   then shows message 0x1A5C; Start requests a change to level 3. */
void func_L03_0034B008(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    u16 frames;
    if (moby_state_entered(moby) != 0) {
        *(u16 *)(moby + 0x96) = 0;
        hero_change_state(0x74, 1);
        camera_scripted_set(0, game_camera_position, game_camera_position + 0x10, 1, 0x64, 0);
        camera_scripted_set_angles(0, cuboids + (*pvars << 7) + 0x70);
        camera_scripted_set_position(0, cuboids + (*pvars << 7) + 0x30);
        code_entry_accepted[0] = 0;
        autosave_request(0, 3);
    }
    frames = *(u16 *)(moby + 0x96);
    if (frames < 0x64) {
        *(u16 *)(moby + 0x96) = frames + 1;
    }
    message_slot_show(0, 5, 0x1A5C, 1, 0, 0, 0);
    if (*(s32 *)(hero_pad + 0x1A4) & 0x800) {
        code_entry_accepted[0] = 0;
        request_level_change(3, 1);
    }
}
/* localdecomp:end func_L03_0034B008 */
