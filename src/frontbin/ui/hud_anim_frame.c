#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_anim_frame.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } HudAnimDef;
extern HudAnimDef *hud_anim_defs[];
extern s32 hud_anim_frame();


/* PAL candidate for `hud_anim_frame` (US draft: rac3-uya-decomp func_00391B70).

   PAL differences from the US draft:
   - the retail reads `hud_anim_defs` and `level_frame_counter` with lui/lw, not through $gp,
     so both globals are declared as arrays (size > 8 / unknown) here;
   - the constant passed to `rand_below` is 0x19, not 0x1E;
   - the value added to its result is 8, not 10. */

/* localdecomp:start func_003963D0 */
extern s32 rand_below(s32, s32);
typedef struct { s16 f0; u8 b2; u8 p3[9]; s32 fC; } HudIconAnim;
typedef struct { u16 h0; u16 h2; u16 h4; u8 b6; u8 b7; } E_391B70;
extern s32 level_frame_counter[4];
/* Picks the current frame of a widget's animation, stores it at +4 and returns it. Mode 0 holds
   the first frame, 1 loops, 2 plays forward and back, and 3 plays forward and back with a random
   pause between runs. */
s32 hud_anim_frame(HudIconAnim *anim) {
    E_391B70 *entry = (E_391B70 *)((u8 *)hud_anim_defs[0] + anim->f0 * 8);
    s32 frame = 0;
    if (entry->h0 != 0xFFFF) {
        switch (anim->b2) {
        case 0:
            frame = entry->h4;
            break;
        case 1:
            frame = entry->h4 + ((level_frame_counter[0] - anim->fC) / entry->b7) % entry->h2;
            break;
        case 2: {
            s32 n = entry->h2 * 2;
            frame = ((level_frame_counter[0] - anim->fC) / entry->b7) % (n - 2);
            if (frame >= entry->h2) {
                s32 mirrored = frame + 2;
                frame = n - mirrored;
            }
            goto add;
        }
        case 3: {
            s32 start = anim->fC;
            do {
                if (start < level_frame_counter[0]) {
                    s32 n;
                    frame = (level_frame_counter[0] - start) / entry->b7;
                    n = entry->h2 * 2;
                    if (frame < n - 2) {
                        if (frame >= entry->h2) {
                            s32 mirrored = frame + 2;
                            frame = n - mirrored;
                        }
                    add:
                        frame += entry->h4;
                    } else {
                        s32 pause_end;
                        frame = entry->h4;
                        pause_end = rand_below(0x19, start) + 8;
                        anim->fC = entry->h2 * 2 + pause_end;
                    }
                } else {
                    frame = *(s32 *)((u8 *)anim + 4);
                }
            } while (0);
        }
        }
    }
    *(s32 *)((u8 *)anim + 4) = frame;
    return frame;
}
/* localdecomp:end func_003963D0 */
