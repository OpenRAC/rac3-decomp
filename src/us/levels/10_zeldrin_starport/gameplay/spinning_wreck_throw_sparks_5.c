#include "common.h"
#include "names/us/levels/level_10.h"

/* NTSC-U counterpart of func_L10_003C8698 (src/levels/10_zeldrin_starport/L10_003C7C28.c) */
#include "vu0.h"

/* localdecomp:start func_L10_003C6208 */
typedef struct { u8 pad[0x30]; s32 f30; s32 f34; } CutsceneSceneProgress;
extern s32 D_L10_001D6694_003C6208;
extern CutsceneSceneProgress cutscene_scene_us;
extern f32 func_00389380(f32, f32);

/* Updates a moby: when the global mode is 2 and a state counter lies in a 30-frame window, turns
 * its angle at +0xF8 by 0.105 rad; otherwise copies a flag bit and a value from the parent at
 * +0x24. */
void cutscene_turning_moby_update(u8 *m) {
    s32 v = D_L10_001D6694_003C6208;
    u8 *p;

    if (v == 2) {
        if (cutscene_scene_us.f30 == v && (u32)(cutscene_scene_us.f34 - 0x14B) < 0x1E) {
            *(f32 *)(m + 0xF8) = func_00389380(*(f32 *)(m + 0xF8), 0.104719765f);
        }
    } else {
        p = *(u8 **)(m + 0x24);
        *(u16 *)(m + 0x34) &= 0xFFBE;
        *(u16 *)(m + 0x34) |= *(u16 *)(p + 0x44) & 0x1000;
        *(s32 *)(m + 0x98) = *(s32 *)(p + 0x10);
    }
}
/* localdecomp:end func_L10_003C6208 */
