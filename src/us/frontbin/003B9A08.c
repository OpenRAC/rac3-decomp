#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U version of func_003BEF00 (frontbin): 12 -> 15; 12 -> 15 */
#include "common.h"





extern u8 D_U_001DA354_003BEF00;
extern s32 D_U_001DA350;
extern s32 D_U_001D8D58;
extern s32 D_U_001D8D70;
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 h40; } SceneFrameState;
extern SceneFrameState D_U_00225780_003BEF00;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_U_003B8A48();
extern void reset_draw_queues();
extern void screen_fade_update();
/* localdecomp:start func_U_003B9A08 */
__asm__(".extern D_U_001D8D70, 4");
extern void scene_moby_setup();
void travel_screen_update(s32 a0) {
    s32 v;
    if (D_U_001DA354_003BEF00 != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        if ((&D_U_001DA354_003BEF00)[0x2C] == 0) {
            v = 0;
            if (scene_get_finished_count() > 0 && a0 != 0) {
                switch (D_U_001DA350) {
                case 0:
                    v = D_U_001D8D58;
                    break;
                case 1:
                    v = D_U_001D8D70;
                    break;
                }
                (&D_U_001DA354_003BEF00)[0x2C] = 1;
            } else {
                v = scene_pool_pick_random();
            }
            scene_switch(v);
            scene_for_each_moby(scene_moby_setup);
            func_U_003B8A48();
            reset_draw_queues();
        }
    }
    screen_fade_update(D_U_00225780_003BEF00.f34, D_U_00225780_003BEF00.h40, 0xF, 0xF);
}
/* localdecomp:end func_U_003B9A08 */
