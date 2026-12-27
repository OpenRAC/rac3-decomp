#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U version of `hud_anim_frame`: (frontbin): 25 -> 30; 8 -> 10. */
#include "common.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


extern u8 D_1D07B0[], D_1D0900[];
extern struct HudAnimDefs *hud_anim_defs_us[];
s32 hud_anim_find(s32);
extern s32 hud_anim_frame();
/* localdecomp:start func_U_00391B70 */
extern s32 rand_below(s32, s32);
extern s32 level_frame_counter_us[4];
/* Picks the current frame of a widget's animation, stores it at +4 and returns it. Mode 0 holds
   the first frame, 1 loops, 2 plays forward and back, and 3 plays forward and back with a random
   pause between runs. */
s32 hud_anim_frame(HudAnimFrameHudIconAnim *o) {
    HudAnimFrameView *e = (HudAnimFrameView *)((u8 *)hud_anim_defs_us[0] + o->unk_00 * 8);
    s32 r = 0;
    if (e->unk_00 != 0xFFFF) {
        switch (o->state) {
        case 0:
            r = e->frame;
            break;
        case 1:
            r = e->frame + ((level_frame_counter_us[0] - o->unk_0C) / e->unk_07) % e->unk_02;
            break;
        case 2: {
            s32 n = e->unk_02 * 2;
            r = ((level_frame_counter_us[0] - o->unk_0C) / e->unk_07) % (n - 2);
            if (r >= e->unk_02) {
                s32 u = r + 2;
                r = n - u;
            }
            goto add;
        }
        case 3: {
            s32 t = o->unk_0C;
            do {
                if (t < level_frame_counter_us[0]) {
                    s32 n;
                    r = (level_frame_counter_us[0] - t) / e->unk_07;
                    n = e->unk_02 * 2;
                    if (r < n - 2) {
                        if (r >= e->unk_02) {
                            s32 u = r + 2;
                            r = n - u;
                        }
                    add:
                        r += e->frame;
                    } else {
                        s32 k;
                        r = e->frame;
                        k = rand_below(0x1E, t) + 10;
                        o->unk_0C = e->unk_02 * 2 + k;
                    }
                } else {
                    r = o->frame;
                }
            } while (0);
        }
        }
    }
    o->frame = r;
    return r;
}
/* localdecomp:end func_U_00391B70 */
