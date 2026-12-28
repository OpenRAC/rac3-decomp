#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/starship_phoenix_records.h"
#include "structs/pad.h"

/* localdecomp:start func_L03_003CF3E8 */
extern u8 story_flag_20[];
extern u8 hero_position[];
extern struct Pad *hero_pad;
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 points_within_radius(f32, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 text_get(s32);
extern void overlay_screen_set_texts(s32, s32, s32, s32);
extern void overlay_screen_set_size(s32, s32);
extern void game_mode_push(s32, s32, s32, s32, s32);
/* Update of a usable spot: removes itself unless the flag at `story_flag_20` is set. It shows prompt
   0x18CE when the hero is within 2.5 units, on the side the moby's +0xC0 axis points to, not
   facing the same way as it, with hero+0x360 set; pressing triangle then opens a confirmation
   and pushes game mode 4. */
void phoenix_use_prompt_spot_update(struct Moby *moby) {
    f32 offset[4];
    struct PhoenixUsePromptSpotRatchet *ratchet;
    s32 message, option_text;
    switch (moby->state) {
    case 0:
        if (story_flag_20[0] == 0) {
            moby_remove(moby);
        } else {
            moby->update_dist = 0x10;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (points_within_radius(2.5f, &moby->position, hero_position) != 0) {
            ratchet = hero_position - 0x80;
            if (ratchet->ground_frames != 0) {
                vec_sub_ab(offset, &moby->position, hero_position);
                if (vec3_dot(offset, moby->matrix) < 0.1f) {
                    if (vec3_dot(moby->matrix, ((u8 *)ratchet->body_moby) + 0xC0) < 0.1f) {
                        message_slot_show(0, 4, 0x18CE, 1, 0, 0, 0);
                        if (hero_pad->pressed & 0x10) {
                            message = text_get(0x8DE);
                            option_text = text_get(0x18CB);
                            overlay_screen_set_texts(message, 0, option_text, 1);
                            overlay_screen_set_size(ASIA_OR(0x60, 0x40), 0);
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
