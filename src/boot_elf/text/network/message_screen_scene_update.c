#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/message_screen_scene_update.h"
#include "structs/boot_elf_records.h"
#include "structs/network_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
u8 scene_update(void);
extern void message_screen_moby_update();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C1318 */
extern CutscenePlayback cutscene_playback_003C1318[];
extern u8 scene_caption_state_003C1318[];
extern u32 moby_table_start;
extern u32 moby_dynamic_start;
extern f32 particle_alpha_scale;
extern MessageScreenSceneUpdateView *D_001DA008;
extern MessageScreenSceneUpdateView *ship_part_mobys[];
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
    MessageScreenSceneUpdateView **pp;
    MessageScreenSceneUpdateView *q;
    s32 i;
    MessageScreenSceneUpdateView *g;
    done = 0;
    for (moby = moby_table_start; moby < moby_dynamic_start; moby += 0x100) {
        refresh_moby_spatial_bounds_from_basis(moby);
    }
    scene_caption_state_003C1318[0x50] = scene_update();
    cutscene_playback_003C1318->ship->behavior = 0xE8;
    cutscene_playback_003C1318->ship->lod_dist = 0xFF;
    if (scene_caption_state_003C1318[0x51] != 0) {
        if (cutscene_playback_003C1318->length - 0x50 < cutscene_playback_003C1318->frame) {
            remaining = (f32)(cutscene_playback_003C1318->length - cutscene_playback_003C1318->frame - 4) * 0.013157895f;
            if (remaining < 0.0f) remaining = 0.0f;
            cutscene_playback_003C1318->ship->scale = cutscene_playback_003C1318->ship->pclass->scale * remaining;
            particle_alpha_scale = remaining;
            g = *(MessageScreenSceneUpdateView * volatile *)&D_001DA008;
            if (g != 0) {
                g->unk_2C = g->unk_24->f24 * remaining;
            }
            cutscene_playback_003C1318->ship->behavior = (s32)(remaining * 232.0f);
            if (cutscene_playback_003C1318->ship->oclass == 0xD54 && D_001DA008 == 0 && ship_part_mobys[0] != 0) {
                i = 0;
                do {
                    ship_part_mobys[i]->unk_2C = ship_part_mobys[i]->unk_24->f24 * remaining;
                    i++;
                } while (ship_part_mobys[i] != 0);
            }
        }
    }
    if (scene_caption_state_003C1318[0x50] != 0) {
        if (leave_requested != 0) done = scene_caption_state_003C1318[0x51] != 0;
    }
    update_ship_moby(cutscene_playback_003C1318->ship, 1);
    return done;
}
/* localdecomp:end func_003C1318 */


/* localdecomp:start func_003C1510 */
extern s32 message_screen_exit_scene;
extern u8 scene_caption_state_003C1510[];
extern CutscenePlayback cutscene_playback_003C1510[];
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern void play_queued_cutscene();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void level_load_words_reset();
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
    struct MessageScreenSceneAdvanceScene *scene;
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
            level_load_words_reset();
            message_screen_particle_pool_init();
        }
    }
    scene = cutscene_playback_003C1510;
    length = scene->length;
    if (scene_caption_state_003C1510[0x51] != 0) {
        if (scene->frame >= 0x1F) length += 0x1E;
    }
    screen_fade_update(scene->frame, length, 6, 6);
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
