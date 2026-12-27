#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/travel_screen_init.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003BE800 */
__asm__(".extern D_001D8D28_003BE800, 4");
__asm__(".extern D_001D8D40_003BE800, 4");

extern TravelScreenState travel_screen_exit_choice __attribute__((section(".sdata")));
extern s32 travel_screen_exit_scene_first;
extern s32 travel_screen_exit_scene_second;
extern u8 D_001D8D2C_003BE800[8];
extern u8 D_001D8D44_003BE800[8];
extern s32 exhaust_particle_update_slot[];
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
extern s32 scene_pool_pick_random();
extern void scene_start();
extern void scene_for_each_moby();
extern void scene_moby_setup();
extern void exhaust_particle_update();
/* Init callback of a travel scene screen, with two variants selected by the argument. Loads four
   scenes' sounds, puts the last three in the random list, starts one of them, sets up the scene
   mobys and registers the update for exhaust particles. Returns 1. */
s32 travel_screen_init(s32 variant) {
    travel_screen_exit_choice.mode = variant;
    travel_screen_exit_choice.unk_04 = 0;
    travel_screen_exit_choice.unk_08 = 0;
    travel_screen_exit_choice.unk_0C = 0;
    travel_screen_exit_choice.unk_30 = 0;
    screen_chunk_load(0, 0);
    switch (travel_screen_exit_choice.mode) {
    case 0:
        screen_sound_banks_load(4, &travel_screen_exit_scene_first);
        scene_pool_set(3, (s32 *)D_001D8D2C_003BE800, travel_screen_exit_scene_first);
        break;
    case 1:
        screen_sound_banks_load(4, &travel_screen_exit_scene_second);
        scene_pool_set(3, (s32 *)D_001D8D44_003BE800, travel_screen_exit_scene_second);
        break;
    }
    scene_start(scene_pool_pick_random());
    scene_for_each_moby(scene_moby_setup);
    exhaust_particle_update_slot[0] = (s32)exhaust_particle_update;
    return 1;
}
/* localdecomp:end func_003BE800 */
