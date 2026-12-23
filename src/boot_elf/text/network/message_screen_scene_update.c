#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/message_screen_scene_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
u8 scene_update(void);
extern void message_screen_moby_update();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C1318 */
typedef struct { u8 p0[0x24]; struct { u8 p[0x24]; f32 f24; } *w24; u8 p28[4]; f32 f2C; u8 p30[0x32]; u8 b62; u8 p63[0x32]; u8 b95; u8 p96[0x14]; s16 hAA; } Q_3BBA50;
typedef struct { u8 p0[0x34]; s32 w34; u8 p38[8]; s16 h40; u8 p42[0x12]; Q_3BBA50 *w54; } SceneFrameState;
extern SceneFrameState moby_display_holder_003C1318[];
extern u8 scene_caption_state_003C1318[];
extern u32 moby_table_start;
extern u32 moby_dynamic_start;
extern f32 particle_alpha_scale;
extern Q_3BBA50 *D_001DA008;
extern Q_3BBA50 *ship_part_mobys[];
extern void refresh_moby_spatial_bounds_from_basis();
extern void update_ship_moby();
__asm__(".extern D_001DA49C, 16");
__asm__(".extern D_001DA4A0, 16");
__asm__(".extern D_001DA008, 16");
/* Per-frame update of the message screen: updates the mobys and advances the scene, and near the
   end of the closing scene shrinks and fades the screen's mobys. Returns 1 once a leave request
   has been taken and the scene has ended. */
s32 message_screen_scene_update(s32 leave_requested) {
    u32 moby;
    s32 done;
    f32 remaining;
    Q_3BBA50 **pp;
    Q_3BBA50 *q;
    s32 i;
    Q_3BBA50 *g;
    done = 0;
    for (moby = moby_table_start; moby < moby_dynamic_start; moby += 0x100) {
        refresh_moby_spatial_bounds_from_basis(moby);
    }
    scene_caption_state_003C1318[0x50] = scene_update();
    moby_display_holder_003C1318->w54->b95 = 0xE8;
    moby_display_holder_003C1318->w54->b62 = 0xFF;
    if (scene_caption_state_003C1318[0x51] != 0) {
        if (moby_display_holder_003C1318->h40 - 0x50 < moby_display_holder_003C1318->w34) {
            remaining = (f32)(moby_display_holder_003C1318->h40 - moby_display_holder_003C1318->w34 - 4) * 0.013157895f;
            if (remaining < 0.0f) remaining = 0.0f;
            moby_display_holder_003C1318->w54->f2C = moby_display_holder_003C1318->w54->w24->f24 * remaining;
            particle_alpha_scale = remaining;
            g = *(Q_3BBA50 * volatile *)&D_001DA008;
            if (g != 0) {
                g->f2C = g->w24->f24 * remaining;
            }
            moby_display_holder_003C1318->w54->b95 = (s32)(remaining * 232.0f);
            if (moby_display_holder_003C1318->w54->hAA == 0xD54 && D_001DA008 == 0 && ship_part_mobys[0] != 0) {
                i = 0;
                do {
                    ship_part_mobys[i]->f2C = ship_part_mobys[i]->w24->f24 * remaining;
                    i++;
                } while (ship_part_mobys[i] != 0);
            }
        }
    }
    if (scene_caption_state_003C1318[0x50] != 0) {
        if (leave_requested != 0) done = scene_caption_state_003C1318[0x51] != 0;
    }
    update_ship_moby(moby_display_holder_003C1318->w54, 1);
    return done;
}
/* localdecomp:end func_003C1318 */

/* US draft of `message_screen_scene_advance` (rac3-uya-decomp func_003C1408, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003C1510 */
extern s32 message_screen_exit_scene;
extern u8 scene_caption_state_003C1510[];
extern u8 moby_display_holder_003C1510[];
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern void play_queued_cutscene();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_003BE2F8();
extern void message_screen_particle_pool_init();
extern void screen_fade_update();
extern void message_screen_moby_setup();
__asm__(".extern D_001D9030_003C1510, 4");
/* Handles the end of a scene on the message screen: removes the mobys and starts a random next
   scene, or the closing one if asked to leave. Then sets the fade, 6 frames at each end; while
   leaving, the scene does not fade out early. */
void message_screen_scene_advance(s32 leave_requested) {
    s32 next_scene;
    s32 length;
    u8 *scene;
    if (scene_caption_state_003C1510[0x50] != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        if (scene_caption_state_003C1510[0x51] == 0) {
            if (scene_get_finished_count() > 0 && leave_requested != 0) {
                next_scene = message_screen_exit_scene;
                scene_caption_state_003C1510[0x51] = 1;
            } else {
                next_scene = scene_pool_pick_random();
            }
            scene_switch(next_scene);
            scene_for_each_moby(message_screen_moby_setup);
            func_003BE2F8();
            message_screen_particle_pool_init();
        }
    }
    scene = moby_display_holder_003C1510;
    length = *(s16 *)(scene + 0x40);
    if (scene_caption_state_003C1510[0x51] != 0) {
        if (*(s32 *)(scene + 0x34) >= 0x1F) length += 0x1E;
    }
    screen_fade_update(*(s32 *)(scene + 0x34), length, 6, 6);
}
/* localdecomp:end func_003C1510 */

extern void front_draw_callback_add(void (*)(), s32);
/* localdecomp:start func_003C1638 */
void message_screen_moby_draw();

/* from rac2-decomp's func_0034F780, renamed */
void message_screen_moby_update(int moby) {
    /* Queues the draw callback for this moby. */
    front_draw_callback_add(message_screen_moby_draw, moby);
}
/* localdecomp:end func_003C1638 */
