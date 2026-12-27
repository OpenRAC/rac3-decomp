#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"

/* localdecomp:start func_L03_003D0878 */
extern struct HelpState help_state;
extern u16 D_00143954[];
extern u8 story_flags[];
extern u8 hero_position[];
extern struct Pad *hero_pad;
extern s32 level_frame_count_phoenix;
extern s32 point_in_cuboid(void *, s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void game_mode_push(s32, s32, s32, s32, s32);
/* Shows prompt 0xF06 while the hero is in the moby's cuboid, any of the bytes
   `story_flags`[0xB0..0xBE] is 1 and no message is busy; pressing triangle pushes game mode 3. On
   frame 10 it sets byte 0xBF once all of 0xB0..0xBD are set. */
void phoenix_message_prompt_update(struct Moby *moby) {
    struct PhoenixMessagePromptVars *pvars = moby->pvar;
    s32 has_any = 0;
    s32 i;
    for (i = 0xB0; i < 0xBF; i++) {
        if (story_flags[i] == 1) has_any = 1;
    }
    if ((help_state.state == 0 && help_state.request == -1) || D_00143954[0] == 0) {
        if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0 && has_any != 0) {
            message_slot_show(0, 9, 0xF06, 1, 0, 0, 0);
            if (hero_pad->pressed & 0x10) {
                game_mode_push(3, 1, 0x13, 0, 0);
            }
        }
    }
    if (level_frame_count_phoenix == 10) {
        s32 has_all = 1;
        for (i = 0xB0; i < 0xBE; i++) {
            if (story_flags[i] == 0) has_all = 0;
        }
        if (has_all) story_flags[0xBF] = 1;
    }
}
/* localdecomp:end func_L03_003D0878 */

/* localdecomp:start func_L03_003D09C0 */
extern s32 damage_queue_get(s32, s32, s32);
extern void moby_break_with_effects(f32, s32, s32, f32, s32, s32, s32, s32, s32, s32, u32);

/* If the moby has a pending hit, breaks it apart with `moby_break_with_effects`, leaving class 7837. */
void phoenix_breakable_wreck_1e9d_update(s32 moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_break_with_effects(0.0f, moby, 31, 0.0f, 0, 7837, 1, 1, 1, 1, 0xC050C020);
    }
}
/* localdecomp:end func_L03_003D09C0 */
