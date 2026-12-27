#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_anim_frame.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 hud_anim_frame();
/* --- end of declarations from other files --- */

extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
s32 hud_anim_find(s32);


/* localdecomp:start func_003967B0 */
extern u8 *hud_anim_defs;
extern s32 level_frame_counter;
extern s32 rand_below(s32, s32);
/* Picks the current frame of a HUD icon animation and stores it at +4. Mode 0 holds the first
   frame, 1 loops, 2 plays forwards and back, and 3 plays forwards and back with a random pause
   between runs. */
s32 hud_anim_frame(HudAnimFrameHudIconAnim *anim) {
    HudAnimDef *entry = (HudAnimDef *)(hud_anim_defs + anim->unk_00 * 8);
    s32 frame = 0;
    if (entry->unk_00 != 0xFFFF) {
        switch (anim->state) {
        case 0:
            frame = entry->frame;
            break;
        case 1:
            frame = entry->frame + ((level_frame_counter - anim->unk_0C) / entry->unk_07) % entry->unk_02;
            break;
        case 2: {
            s32 n = entry->unk_02 * 2;
            frame = ((level_frame_counter - anim->unk_0C) / entry->unk_07) % (n - 2);
            if (frame >= entry->unk_02) {
                s32 mirrored = frame + 2;
                frame = n - mirrored;
            }
            goto add;
        }
        case 3: {
            s32 start = anim->unk_0C;
            do {
                if (start < level_frame_counter) {
                    s32 n;
                    frame = (level_frame_counter - start) / entry->unk_07;
                    n = entry->unk_02 * 2;
                    if (frame < n - 2) {
                        if (frame >= entry->unk_02) {
                            s32 mirrored = frame + 2;
                            frame = n - mirrored;
                        }
                    add:
                        frame += entry->frame;
                    } else {
                        s32 pause_end;
                        frame = entry->frame;
                        pause_end = rand_below(0x19, start) + 8;
                        anim->unk_0C = entry->unk_02 * 2 + pause_end;
                    }
                } else {
                    frame = anim->frame;
                }
            } while (0);
        }
        }
    }
    anim->frame = frame;
    return frame;
}
/* localdecomp:end func_003967B0 */
