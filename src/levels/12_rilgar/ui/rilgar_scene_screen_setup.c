#include "common.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "names/variants/levels/12_rilgar/ui/rilgar_scene_screen_setup.h"

/* localdecomp:start func_L12_004254A8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0xC];
    /* 0x30 */ s32 unk_30;
} S_L12_002E6920;
extern f32 D_L12_001D6B94;
extern u8 D_L12_001D6B00;
extern u8 D_L12_001D6AF5;
extern S_L12_002E6920 D_L12_002E6920;
extern u8 D_L12_002E6970[];
extern s32 D_L12_001E6AF0_004254A8[];
extern u32 level_current;
__asm__(".extern D_001D545C_004254A8, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
/* Resets the screen effect settings and, on level 12 in scene mode 1, sets up that mode's screen
   effect. */
void rilgar_scene_screen_setup(void) {
    u8 *screen;
    D_L12_001D6B94 = 1.0f;
    D_L12_002E6920.unk_20 = &D_L12_001D6B00;
    D_L12_002E6920.unk_30 = 1;
    screen = 0;
    D_L12_001D6AF5 = 0;
    if (level_current == 12 && D_L12_001E6AF0_004254A8[0] == 1) {
        D_L12_001D6B94 = -1.0f;
        screen = D_L12_002E6970;
    }
    if (screen != 0) cutscene_screen_setup(screen, 0, 0, 0, 0, 1, 0);
}
/* localdecomp:end func_L12_004254A8 */
