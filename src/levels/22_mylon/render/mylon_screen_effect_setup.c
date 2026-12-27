#include "common.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "names/variants/levels/22_mylon/render/mylon_screen_effect_setup.h"

/* localdecomp:start func_L22_004291C8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0xC];
    /* 0x30 */ s32 unk_30;
} S_L22_002E83A0;
extern f32 D_L22_001D6B44;
extern u8 D_L22_001D6AB0;
extern u8 D_L22_001D6AA5;
extern S_L22_002E83A0 D_L22_002E83A0;
extern u8 D_L22_002E83F0[];
extern s32 D_L22_001E6E70_004291C8[];
extern u32 level_current;
__asm__(".extern D_001D545C_004291C8, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
/* Sets up the record at D_L22_002E83A0 and, on level 22 while D_L22_001E6E70 is still 0, starts
   the screen effect described at D_L22_002E83F0. */
void mylon_screen_effect_setup(void) {
    u8 *screen;
    D_L22_001D6B44 = 1.0f;
    D_L22_002E83A0.unk_20 = &D_L22_001D6AB0;
    D_L22_002E83A0.unk_30 = 1;
    screen = 0;
    D_L22_001D6AA5 = 0;
    if (level_current == 0x16 && D_L22_001E6E70_004291C8[0] == 0) {
        screen = D_L22_002E83F0;
    }
    if (screen != 0) cutscene_screen_setup(screen, 0, 0, 0, 0, 1, 0);
}
/* localdecomp:end func_L22_004291C8 */
