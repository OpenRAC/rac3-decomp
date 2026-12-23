#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of func_003BDFB0 (boot_elf): 80 -> 96 */
/* localdecomp:start func_U_003BDEC0 */
extern void front_scene_load_set(s32);
extern void screen_sound_play(s32);
extern s32 scene_apply_camera_key(void);
extern void scene_update_mobys(void);
extern s32 scene_finished_count_us;
extern s32 scene_current_index_us[];
typedef struct { u8 pad0[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; } SceneFrameState;
extern SceneFrameState cutscene_player_state_us[];
s32 scene_advance_frame_us(void) {
    SceneFrameState *p = cutscene_player_state_us;
    s32 temp_3;
    s32 temp_4;
    s32 var_17;

    var_17 = 0;
        p->f38 = p->f38 + 1;
        temp_3 = p->f34 + 1;
        p->f34 = temp_3;
    if (temp_3 == 1) {
        screen_sound_play(scene_current_index_us[0]);
    }
    if (p->f40 >= p->f34) {
        if (p->f38 >= 0x60) {
            temp_4 = p->f3C + 1;
            p->f3C = temp_4;
            front_scene_load_set(temp_4);
        }
        scene_apply_camera_key();
        scene_update_mobys();
    } else {
        var_17 = 1;
        scene_finished_count_us = scene_finished_count_us + 1;
    }
    return var_17;
}
/* localdecomp:end func_U_003BDEC0 */
