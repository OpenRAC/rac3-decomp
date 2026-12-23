#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_00321DD0 (src/levels/03_starship_phoenix/L03_00321DD0.c): 60 Hz timer (3600 for 3000) */
/* localdecomp:start func_L03_003218F0 */
typedef struct StoryTargetMoby {
    u8 pad0[0x30];
    u8 f30;
    u8 pad31[0x33];
    void (*f64)(struct StoryTargetMoby *);
    u8 pad68[0x98];
} StoryTargetMoby;

typedef struct { s32 f0; s32 f4; u8 pad8[4]; s32 fC; u8 pad10[0x14]; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; u8 pad44[0x26]; s16 f6A; u8 f6C; } PhoenixStoryVars;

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
extern void phoenix_story_start_moby(u8 *, s32);
extern void skin_unlock_earned(void);
extern s32 game_mode_in_cutscene(void);
extern void help_show(s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_set_triggered(u8 *, s32);
extern void func_00399F90(void);
extern s32 func_003883C8(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern StoryTargetMoby *moby_array_us;

void phoenix_story_update(u8 *a) {
    PhoenixStoryVars *s = *(PhoenixStoryVars **)(a + 0x68);
    s32 v;

    phoenix_music_update(a);
    phoenix_area_help_update_us(a);
    switch (a[0x20]) {
    case 0:
        skin_unlock_earned();
        if (item_owned_us[0x22] != 0) {
            v = s->f40;
        } else if (story_flags_us[0x28] != 0) {
            v = s->f3C;
        } else if (story_flags_us[0x20] != 0) {
            v = s->f38;
        } else if (story_flags_us[0x3D] != 0) {
            v = s->f34;
        } else if (story_flags_us[0x74] != 0) {
            v = s->f30;
        } else if (item_owned_us[0x1E] == 0) {
            goto L24;
        } else {
            if (story_flags_us[0xC] == 0) {
                story_flags_us[0xC] = 1;
                func_00399F90();
                story_flags_us[0x16] = 1;
                func_00399F90();
            }
            v = s->f28;
        }
        phoenix_story_start_moby(a, v);
        break;
    L24:
        phoenix_story_start_moby(a, s->f24);
        s->f6C = 0xFF;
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
        if (s->f6C == 0xFF) {
            if (func_0037E0F0(hero_position_us, s->fC, 0) != 0) {
                s->f6C = 0;
                s->f6A = 3600;
                help_show(0xA1C, 9);
            }
        } else if (func_003883C8(&s->f6A) != 0) {
            s->f6A = 3600;
            if (func_0037E0F0(hero_position_us, s->f0, 0) != 0) {
                s->f6C = (s->f6C + 1) % 3;
                help_show(0xA1C + s->f6C, 9 + s->f6C);
            }
        }
        break;
    case 2:
        if (story_flags_us[9] != 0) {
            moby_set_state(a, 4, -1);
        } else if (func_0037E0F0(hero_position_us, s->f4, 0) != 0) {
            story_flags_us[9] = 1;
            func_00399F90();
            moby_set_triggered((u8 *)(moby_array_us + s->f2C), 1);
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
