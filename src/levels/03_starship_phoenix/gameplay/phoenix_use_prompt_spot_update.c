#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_003CF3E8 */
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0xF]; u8 f30; } PhoenixUsePromptSpotMoby;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } HeroPadPressedView;
extern u8 story_flag_20[];
extern u8 hero_position[];
extern HeroPadPressedView *hero_pad;
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 points_within_radius(f32, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 text_get(s32);
extern void overlay_screen_set_texts(s32, s32, s32, s32);
extern void func_L01_00415C98(s32, s32);
extern void game_mode_push(s32, s32, s32, s32, s32);
/* Update of a usable spot: removes itself unless the flag at `story_flag_20` is set. It shows prompt
   0x18CE when the hero is within 2.5 units, on the side the moby's +0xC0 axis points to, not
   facing the same way as it, with hero+0x360 set; pressing triangle then opens a confirmation
   and pushes game mode 4. */
void phoenix_use_prompt_spot_update(PhoenixUsePromptSpotMoby *moby) {
    f32 offset[4];
    u8 *ratchet;
    s32 message, option_text;
    switch (moby->f20) {
    case 0:
        if (story_flag_20[0] == 0) {
            moby_remove(moby);
        } else {
            moby->f30 = 0x10;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (points_within_radius(2.5f, (u8 *)moby + 0x10, hero_position) != 0) {
            ratchet = hero_position - 0x80;
            if (*(s32 *)(ratchet + 0x360) != 0) {
                vec_sub_ab(offset, (u8 *)moby + 0x10, hero_position);
                if (vec3_dot(offset, (u8 *)moby + 0xC0) < 0.1f) {
                    if (vec3_dot((u8 *)moby + 0xC0, *(u8 **)(ratchet + 0x25C0) + 0xC0) < 0.1f) {
                        message_slot_show(0, 4, 0x18CE, 1, 0, 0, 0);
                        if (hero_pad->f1A4 & 0x10) {
                            message = text_get(0x8DE);
                            option_text = text_get(0x18CB);
                            overlay_screen_set_texts(message, 0, option_text, 1);
                            func_L01_00415C98(0x40, 0);
                            game_mode_push(4, 1, 10, 0, 0);
                        }
                    }
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L03_003CF3E8 */
