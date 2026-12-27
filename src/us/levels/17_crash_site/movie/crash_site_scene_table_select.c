#include "common.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L17_003FC5C8 */
typedef struct {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ u8 *unk_20;
    /* 0x24 */ char unk_24[0xC];
    /* 0x30 */ s32 unk_30;
} S_L17_002EE220;
typedef struct {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ s32 unk_38;
} S_L17_002EE2D0;
extern S_L17_002EE220 D_L17_002EE220;
__asm__(".extern D_L17_002EE220, 16");
extern S_L17_002EE2D0 D_L17_002EE2D0;
__asm__(".extern D_L17_002EE2D0, 16");
extern u8 D_L17_002EE270[];
__asm__(".extern D_L17_002EE270, 16");
extern s32 D_L17_001E5CC0_003FC5C8[];
__asm__(".extern D_L17_001E5CC0_003FC5C8, 16");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 D_001D6AB0_sda_003FC5C8;
__asm__(".extern D_001D6AB0_sda_003FC5C8, 4");
extern u8 D_001D6AA5_sda_003FC5C8;
__asm__(".extern D_001D6AA5_sda_003FC5C8, 4");
extern f32 D_001D6B44_sda_003FC5C8;
__asm__(".extern D_001D6B44_sda_003FC5C8, 4");
extern void cutscene_screen_setup_us(void *, s32, s32, s32, s32, s32, s32);

/* Resets a small-data global and sets a record's pointer and flag, then on level 0x11 with a
 * progress value of 2 picks one of two table entries by a counter and passes it to
 * `cutscene_screen_setup_us`. */
void crash_site_scene_table_select_us(void)
{
    S_L17_002EE220 *a = &D_L17_002EE220;
    u8 *b = 0;
    D_001D6B44_sda_003FC5C8 = 1.0f;
    a->unk_20 = &D_001D6AB0_sda_003FC5C8;
    a->unk_30 = 1;
    D_001D6AA5_sda_003FC5C8 = 0;
    if (level_current_us == 0x11 && D_L17_001E5CC0_003FC5C8[12] == 2) {
        if (D_L17_001E5CC0_003FC5C8[13] < D_L17_002EE2D0.unk_38) {
            b = D_L17_002EE270;
        } else {
            b = (u8 *)&D_L17_002EE2D0;
        }
    }
    if (b != 0) {
        cutscene_screen_setup_us(b, 0, 0, 0, 0, 1, 0);
    }
}
/* localdecomp:end func_L17_003FC5C8 */
