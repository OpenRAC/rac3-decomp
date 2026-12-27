#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "structs/ui_types.h"
#include "structs/hero.h"

/* NTSC-U version of `level_frame_count_update`: (boot_elf): 750 -> 900. */

extern void level_frame_count_update(void);

/* localdecomp:start func_U_003E5828 */
__asm__(".extern D_U_001D9608_003E5970, 4");
__asm__(".extern D_001D4C38_gp_003E0068, 4");
__asm__(".extern D_001D545C_003E5970, 4");
extern u8 *D_001D52FC_003E5970;
extern s32 D_U_001D9608_003E5970;
extern s32 D_001D4C38_gp_003E0068;
extern s32 D_001D4C38_003E5970;
extern s32 D_001D545C_003E5970;
extern s32 D_U_001D9D80_003E5970;
extern s32 D_U_001D5BC4_003E5970;
extern s32 D_U_001DA600_003E5970;
extern s32 D_U_001D9140_003E5970;
extern s32 D_001A91E8_003E5970[];
/* Per-frame counters: counts how long the sticks and buttons have been idle, advances the frame
   count, adds a frame to this level's bolt-rate total while the rate is on and the player was
   active in the last 900 frames, and resets D_001D9110 when a frame was skipped. */
void level_frame_count_update(void) {
    struct LevelFrameCountRecord *o = D_001D52FC_003E5970;
    s32 *c;
    if (o->unk_1A0 != 0) {
        D_U_001D9608_003E5970 = 0;
    } else if (o->unk_108 != 0.0f) {
        D_U_001D9608_003E5970 = 0;
    } else if (o->unk_10C != 0.0f) {
        D_U_001D9608_003E5970 = 0;
    } else if (o->unk_100 != 0.0f) {
        D_U_001D9608_003E5970 = 0;
    } else if (o->unk_104 != 0.0f) {
        D_U_001D9608_003E5970 = 0;
    } else {
        D_U_001D9608_003E5970 = D_U_001D9608_003E5970 + 1;
    }
    D_U_001D9D80_003E5970 += 1;
    D_001D4C38_gp_003E0068 = D_001D4C38_003E5970 + 1;
    if (D_U_001D5BC4_003E5970 != 0 && D_U_001D9608_003E5970 < 0x384) {
        c = &D_001A91E8_003E5970[D_001D545C_003E5970];
        *c += 1;
    }
    if (D_U_001DA600_003E5970 != D_001D4C38_003E5970 - 1) {
        D_U_001D9140_003E5970 = -1;
    }
}
/* localdecomp:end func_U_003E5828 */
TEXT_PADDING(2);
