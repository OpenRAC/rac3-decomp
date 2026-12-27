#include "common.h"
#include "names/frontbin.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern struct HudAnimDefs *hud_anim_defs[];
extern s32 hud_anim_frame();


/* localdecomp:start func_003963D0 */
extern s32 rand_below(s32, s32);
extern s32 level_frame_counter[4];
/* Picks the current frame of a widget's animation, stores it at +4 and returns it. Mode 0 holds
   the first frame, 1 loops, 2 plays forward and back, and 3 plays forward and back with a random
   pause between runs. */
s32 hud_anim_frame(HudAnimFrameHudIconAnim *anim) {
    HudAnimFrameView *entry = (HudAnimFrameView *)((u8 *)hud_anim_defs[0] + anim->unk_00 * 8);
    s32 frame = 0;
    if (entry->unk_00 != 0xFFFF) {
        switch (anim->state) {
        case 0:
            frame = entry->frame;
            break;
        case 1:
            frame = entry->frame + ((level_frame_counter[0] - anim->unk_0C) / entry->unk_07) % entry->unk_02;
            break;
        case 2: {
            s32 n = entry->unk_02 * 2;
            frame = ((level_frame_counter[0] - anim->unk_0C) / entry->unk_07) % (n - 2);
            if (frame >= entry->unk_02) {
                s32 mirrored = frame + 2;
                frame = n - mirrored;
            }
            goto add;
        }
        case 3: {
            s32 start = anim->unk_0C;
            do {
                if (start < level_frame_counter[0]) {
                    s32 n;
                    frame = (level_frame_counter[0] - start) / entry->unk_07;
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
/* localdecomp:end func_003963D0 */
