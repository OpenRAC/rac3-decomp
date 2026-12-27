#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} HudAnimRewindAnimView;


LINKER_REMNANT("asm/levels", func_L01_004CF388);

/* localdecomp:start func_L01_004CF390 */
/* Stores a value of a HUD animation: what the animation drives (0 for nothing). */
void hud_anim_set_property(HudAnimRewindAnimView *anim, s32 value) {
    anim->unk_2C = value;
}
/* localdecomp:end func_L01_004CF390 */

LINKER_REMNANT("asm/levels", func_L01_004CF398);

/* localdecomp:start func_L01_004CF3A0 */
/* Returns a HUD animation's time, then rewinds it to 0 and marks it as playing. */
f32 hud_anim_rewind(struct HudAnimRewindAnim *anim) {
    f32 old_time = anim->time;
    *(s32 *)&anim->time = 0;
    anim->unk_28 = 1;
    return old_time;
}
/* localdecomp:end func_L01_004CF3A0 */
