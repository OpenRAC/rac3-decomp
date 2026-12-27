#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L09_00439F90 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0xC];
    /* 0x30 */ s32 unk_30;
} S_L09_002E7160;
extern f32 D_001D6B44_sda_00439F90;
__asm__(".extern D_001D6B44_sda_00439F90, 4");
extern u8 D_001D6AB0_sda_00439F90;
__asm__(".extern D_001D6AB0_sda_00439F90, 1");
extern u8 D_001D6AA5_sda_00439F90;
__asm__(".extern D_001D6AA5_sda_00439F90, 1");
extern S_L09_002E7160 D_L09_002E7160;
extern CutscenePlayback playing_scene_record_us;
extern u8 D_L09_002E71B0[];
extern u8 D_L09_002E7210[];
extern u8 D_L09_002E7270[];
extern u32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern void cutscene_screen_setup_us(void *, s32, s32, s32, s32, s32, s32);

/* Resets a few scene globals, then when global `level_current_us` is 9 picks one of three tables from a
 * progress state (`playing_scene_record_us` fields) and passes it to `cutscene_screen_setup_us`. */
void tyhrranosis_scene_table_select_us(void) {
    u8 *q;
    D_001D6B44_sda_00439F90 = 1.0f;
    D_L09_002E7160.unk_20 = &D_001D6AB0_sda_00439F90;
    D_L09_002E7160.unk_30 = 1;
    q = 0;
    D_001D6AA5_sda_00439F90 = 0;
    if (level_current_us == 9) {
        switch (playing_scene_record_us.slot) {
        case 0:
            if (playing_scene_record_us.frame < 0xF5) q = D_L09_002E71B0;
            else q = D_L09_002E7210;
            break;
        case 1:
            q = D_L09_002E7270;
            break;
        }
    }
    if (q != 0) cutscene_screen_setup_us(q, 0, 0, 0, 0, 1, 0);
}
/* localdecomp:end func_L09_00439F90 */
