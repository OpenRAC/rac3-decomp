#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_003FC828 */
typedef struct { char p0[0x20]; u8 *f20; char p24[0xC]; s32 f30; } S_3FC828;
extern S_3FC828 D_L02_002E44A0;
__asm__(".extern D_L02_002E44A0, 16");
extern u8 florana_scene_screen_record[];
__asm__(".extern D_L02_002E44F0, 16");
extern s32 florana_playing_scene[];
__asm__(".extern D_L02_001E5670, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 D_001D6AB0_sda;
__asm__(".extern D_001D6AB0_sda, 4");
extern u8 D_001D6AA5_sda;
__asm__(".extern D_001D6AA5_sda, 4");
extern f32 D_001D6B44_sda;
__asm__(".extern D_001D6B44_sda, 4");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);

/* Resets a set of level globals; on Florana when the playing scene's kind is 3 it also flips the
   value at D_001D6B44 to -1 and passes `florana_scene_screen_record` to `cutscene_screen_setup`. */
void florana_scene_screen_setup(void)
{
    S_3FC828 *record = &D_L02_002E44A0;
    u8 *extra = 0;
    D_001D6B44_sda = 1.0f;
    record->f20 = &D_001D6AB0_sda;
    record->f30 = 1;
    D_001D6AA5_sda = 0;
    if (level_current == 2 && florana_playing_scene[0] == 3) {
        extra = florana_scene_screen_record;
        D_001D6B44_sda = -1.0f;
    }
    if (extra != 0) {
        cutscene_screen_setup(extra, 0, 0, 0, 0, 1, 0);
    }
}
/* localdecomp:end func_L02_003FC828 */
