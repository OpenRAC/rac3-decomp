#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

/* NTSC-U version of `phoenix_story_update`: 60 Hz timer (3600 for 3000). */
/* localdecomp:start func_L03_003218F0 */


extern s32 help_slot_63_levels_us[];
extern s32 help_slot_106_levels_us[];
extern s32 D_00142C10[];
__asm__(".extern D_001D545C, 16");
extern s32 level_current_us;
extern u8 item_owned_us[];
extern u8 story_flags_us[];
extern u8 hero_position_us[];
extern void phoenix_music_update(void *);
extern void phoenix_area_help_update_us(void *);
extern void phoenix_story_start_moby(struct Moby *, s32);
extern void skin_unlock_earned(void);
extern s32 game_mode_in_cutscene(void);
extern void help_show(s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_set_triggered(u8 *, s32);
extern void objectives_refresh_all_us(void);
extern s32 timer_tick_short_us(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern struct Moby *moby_array_us;

/* Update of a Starship Phoenix controller, probably its story director. In state 0 it picks one
   of the mobys named in its pvars by story progress and starts it; in states 1 to 3 it plays help
   messages and triggers a moby as the hero enters cuboids. */
void phoenix_story_update_us(struct Moby *a) {
    struct PhoenixVars *s = a->pvar;
    s32 v;

    phoenix_music_update(a);
    phoenix_area_help_update_us(a);
    switch (a->state) {
    case 0:
        skin_unlock_earned();
        if (item_owned_us[0x22] != 0) {
            v = s->chosen_index_40;
        } else if (story_flags_us[0x28] != 0) {
            v = s->chosen_index_3C;
        } else if (story_flags_us[0x20] != 0) {
            v = s->chosen_index_38;
        } else if (story_flags_us[0x3D] != 0) {
            v = s->chosen_index_34;
        } else if (story_flags_us[0x74] != 0) {
            v = s->chosen_index_30;
        } else if (item_owned_us[0x1E] == 0) {
            goto L24;
        } else {
            if (story_flags_us[0xC] == 0) {
                story_flags_us[0xC] = 1;
                objectives_refresh_all_us();
                story_flags_us[0x16] = 1;
                objectives_refresh_all_us();
            }
            v = s->chosen_index_28;
        }
        phoenix_story_start_moby(a, v);
        break;
    L24:
        phoenix_story_start_moby(a, s->moby_index);
        s->unk_6C = 0xFF;
        moby_set_state(a, 1, -1);
        break;
    case 1:
        if (story_flags_us[8] != 0) {
            moby_set_state(a, 2, -1);
            break;
        }
        if (game_mode_in_cutscene() == 0) {
            s32 m = help_slot_63_levels_us[0];
            s32 bit = 1 << level_current_us;
            if (!(m & bit)) {
                help_show(0xB9C, 0x3F);
            }
        }
        if (s->unk_6C == 0xFF) {
            if (point_in_cuboid_us(hero_position_us, s->cuboid_index3, 0) != 0) {
                s->unk_6C = 0;
                s->timer = 3600;
                help_show(0xA1C, 9);
            }
        } else if (timer_tick_short_us(&s->timer) != 0) {
            s->timer = 3600;
            if (point_in_cuboid_us(hero_position_us, s->cuboid_index, 0) != 0) {
                s->unk_6C = (s->unk_6C + 1) % 3;
                help_show(0xA1C + s->unk_6C, 9 + s->unk_6C);
            }
        }
        break;
    case 2:
        if (story_flags_us[9] != 0) {
            moby_set_state(a, 4, -1);
        } else if (point_in_cuboid_us(hero_position_us, s->cuboid_index2, 0) != 0) {
            story_flags_us[9] = 1;
            objectives_refresh_all_us();
            moby_set_triggered((u8 *)(moby_array_us + s->unk_2C), 1);
            moby_set_state(a, 3, -1);
        }
        break;
    case 3:
        if (game_mode_in_cutscene() == 0) {
            if ((D_00142C10[0] & 0x20000) != 0) {
                s32 m = help_slot_106_levels_us[0];
                s32 bit = 1 << level_current_us;
                if (!(m & bit)) {
                    help_show(0xCB8, 0x6A);
                }
                moby_set_state(a, 4, -1);
            }
        }
        break;
    case 4:
    default:
        break;
    }
}
/* localdecomp:end func_L03_003218F0 */
