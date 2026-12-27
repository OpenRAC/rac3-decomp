#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/final_boss_records.h"

/* localdecomp:start func_L20_00442428 */
extern s32 level_current;
extern s32 cutscene_screen_quad_buffer_final_boss;
extern u8 cutscene_screen_noise_full_final_boss;
extern f32 tyhrranosis_puff_size_second;
extern u8 D_L20_002F05E0[];
extern u8 final_boss_scene_number[];
extern u8 D_L20_002F0630[];
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
__asm__(".extern D_001D6B00, 4");
__asm__(".extern D_001D6AF5, 4");
__asm__(".extern D_001D6B94, 4");

/* Sets up the record at D_L20_002F05E0 (pointing it at the value `cutscene_screen_quad_buffer_final_boss`) and, in level 20
   when the word at `final_boss_scene_number` is 0, opens the entry at D_L20_002F0630. */
void final_boss_screen_picture_start(void) {
    struct FinalBossScreenPictureStartRecord *record = D_L20_002F05E0;
    u8 *entry = 0;
    tyhrranosis_puff_size_second = 1.0f;
    record->unk_20 = (s32)&cutscene_screen_quad_buffer_final_boss;
    record->unk_30 = 1;
    cutscene_screen_noise_full_final_boss = 0;
    if (level_current == 20) {
        if (*(s32 *)final_boss_scene_number == 0) {
            entry = D_L20_002F0630;
        }
    }
    if (entry != 0) {
        cutscene_screen_setup(entry, 0, 0, 0, 0, 1, 0);
    }
}
/* localdecomp:end func_L20_00442428 */
