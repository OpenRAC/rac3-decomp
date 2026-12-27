#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/gameplay/obani_cutscene_screen_register.h"

/* localdecomp:start func_L21_003FCAA8 */
typedef struct {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ u8 *unk_20;
    /* 0x24 */ char unk_24[0xC];
    /* 0x30 */ s32 unk_30;
} ObaniScreenRecord;
extern ObaniScreenRecord obani_screen_record;
__asm__(".extern D_L21_002EF460, 16");
extern u8 obani_cutscene_screen_data[];
__asm__(".extern D_L21_002EF4B0, 16");
extern s32 D_L21_001E5A70[];
__asm__(".extern D_L21_001E5A70, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 cutscene_screen_quad_buffer_final_boss;
__asm__(".extern D_001D6B00_sda, 4");
extern u8 cutscene_screen_noise_full_final_boss;
__asm__(".extern D_001D6AF5_sda, 4");
extern f32 tyhrranosis_puff_size_second;
__asm__(".extern D_001D6B94_sda, 4");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);

/* Sets up a screen effect record, and on level 21 during scene 2 registers its draw through
   `cutscene_screen_setup`. */
void obani_cutscene_screen_register(void)
{
    ObaniScreenRecord *effect = &obani_screen_record;
    u8 *record = 0;
    tyhrranosis_puff_size_second = 1.0f;
    effect->unk_20 = &cutscene_screen_quad_buffer_final_boss;
    effect->unk_30 = 1;
    cutscene_screen_noise_full_final_boss = 0;
    if (level_current == 0x15 && D_L21_001E5A70[0] == 2) {
        record = obani_cutscene_screen_data;
    }
    if (record != 0) {
        cutscene_screen_setup(record, 0, 0, 0, 0, 1, 0);
    }
}
/* localdecomp:end func_L21_003FCAA8 */
