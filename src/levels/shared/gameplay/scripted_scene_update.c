#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/scripted_scene_update.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/cutscene.h"


/* localdecomp:start func_L01_004BA278 */
#include "vu0.h"

extern CutscenePlayback playing_scene;
extern u8 popup_queue[];
extern f32 screen_fade_level;
extern s32 D_L01_001D4D40;
extern struct Pad *hero_pad_l01;
extern s32 display_is_50hz[];
extern s16 disc_read_state[];

extern void popup_queue_flush(void *);
extern s32 game_mode_pop(s32, s32);
extern void veldin_cutscene_screens_update(void);
extern void front_reset_frame_draw_counts(void);
extern void moby_update_all(void);
extern void sound_emitters_update(void);
extern void hero_model_setup(void *, s32);
extern void hero_tick(void);
extern void particle_update_all(void);
extern f32 approach_float(f32 *, f32, f32);
extern void stream_voice_play_preloaded(void);
extern s32 popup_queue_show_next(void *);
extern void disc_read_update(s32);
extern void front_scene_load(void);
extern s32 cutscene_chunk_read(s32);
extern s32 camera_track_apply(void);
extern void moby_anim_keys(void *);
extern void vec_scale(void *, void *, f32);
extern void moby_update_bounds(void *);
extern f32 vec_distance(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void moby_ground_probe(void *);
extern void hero_moby_effects(void *);
extern void veldin_scene_update(void);
extern void front_sound_update(void);
extern void lights_update(void);
extern void gfx_compute_light_direction(void);
extern void level_frame_count_update(void);

/* Per-frame update of an in-engine scene: handles fading, skipping and the end, loads the next
   chunk, and poses every scene object from its keyframes. */
void scripted_scene_update(void) {
    s32 k;
    s32 chunk_length;
    s32 skipped;
    s32 finished;
    s32 r;
    s32 i;
    vu0_v4 key_from, key_to;

    if (playing_scene.finished != 0) {
        return;
    }
    if (playing_scene.length == 0) {
        popup_queue_flush(popup_queue);
        playing_scene.finished = 1;
        game_mode_pop(0, 0);
        return;
    }
    if (playing_scene.length < playing_scene.frame + 15) {
        k = playing_scene.length - 15;
        screen_fade_level = (f32)(playing_scene.frame - k) * 0.06666667f;
    }
    front_reset_frame_draw_counts();
    veldin_cutscene_screens_update();
    moby_update_all();
    sound_emitters_update();
    hero_tick();
    particle_update_all();
    playing_scene.chunk_frame++;
    playing_scene.frame++;
    if (playing_scene.frame < 25) {
        approach_float(&screen_fade_level, 0.0f, 0.048000004f);
        if (screen_fade_level > 1.0f) {
            screen_fade_level = 1.0f;
        }
    }
    if (playing_scene.frame >= playing_scene.voice_frame) {
        stream_voice_play_preloaded();
    }
    skipped = 0;
    finished = playing_scene.frame >= playing_scene.length;
    if (playing_scene.frame >= 15 && screen_fade_level == 0.0f) {
        if (!(D_L01_001D4D40 & 0x80)) {
            s32 f = D_L01_001D4D40 & ~0xC0;
            if (f != 2) {
                if (f == 0 && (hero_pad_l01->pressed & 0x9FF)) {
                    skipped = 1;
                } else {
                    s32 m = hero_pad_l01->pressed & 0x800;
                    skipped = m != 0;
                }
            }
        }
    }
    if (skipped) {
        D_L01_001D4D40 &= ~0x80;
        popup_queue[0x64] = 1;
        popup_queue_flush(popup_queue);
        playing_scene.finished = 1;
        game_mode_pop(0, 0);
    } else if (finished) {
        D_L01_001D4D40 &= ~0x80;
        playing_scene.finished = 1;
        if (popup_queue_show_next(popup_queue) == 0) {
            game_mode_pop(0, 0);
        }
    } else {
        chunk_length = 0x60;
        if (display_is_50hz[0]) {
            chunk_length = 0x50;
        }
        if (playing_scene.chunk_frame >= chunk_length) {
            playing_scene.chunk++;
            if (disc_read_state[0] != 0) {
                disc_read_update(1);
            }
            front_scene_load();
            cutscene_chunk_read(playing_scene.chunk + 1);
        }
        r = camera_track_apply();
        for (i = 0; i < playing_scene.actor_count; i++) {
            struct Moby *object = playing_scene.actors[i];
            u8 *keys;
            s32 half_frame = playing_scene.chunk_frame >> 1;
            object->cur_key = half_frame + 1;
            object->prev_key = half_frame;
            moby_anim_keys(object);
            object->anim_time = (f32)(playing_scene.chunk_frame & 1) * 0.5f;
            if (r != 0 && (playing_scene.chunk_frame & 1) && object->bolts == 0) {
                object->anim_time = 1.0f;
            }
            keys = object->pvar;
            vec_scale(&key_from, keys + object->prev_key * 16, 1.0f - object->anim_time);
            vec_scale(&key_to, keys + object->cur_key * 16, object->anim_time);
            vec_add_ab(&object->position, &key_from, &key_to);
            object->bounds_frame = 0xFF;
            moby_update_bounds(object);
            if (object->metal_dist) {
                if (playing_scene.chunk != 0 && playing_scene.chunk_frame < 16) {
                    f32 distance = vec_distance(object, &object->rotation);
                    if (distance < 20.0f) {
                        f32 blend = (f32)playing_scene.chunk_frame * 0.0625f;
                        vec3_lerp(object, &object->rotation, object, blend);
                        object->bsphere.w += distance * (1.0f - blend);
                    }
                } else {
                    *(vu0_q *)&object->rotation = *(vu0_q *)object;
                    object->mode_flags |= 0x100;
                }
            }
            if (object->shadow_range) {
                moby_ground_probe(object);
            }
            if (object->oclass == 0 || object->oclass == 0xF6B) {
                hero_model_setup(object, 0);
            }
            if (object->oclass == 0xA || object->oclass == 0x19C9 || object->oclass == 0x1159 || object->oclass == 0x1F6B || object->oclass == 0x57 || object->oclass == 0x259 || object->oclass == 0x1F6B) {
                hero_moby_effects(object);
            }
        }
    }
    veldin_scene_update();
    front_sound_update();
    lights_update();
    gfx_compute_light_direction();
    level_frame_count_update();
}
/* localdecomp:end func_L01_004BA278 */

/* localdecomp:start func_L01_004BA7B8 */
__asm__(".extern D_L01_001DF950, 16");
extern f32 scene_start_fade_level;
extern void fade_to_black(s32);

/* Sets `scene_start_fade_level` (the fade level before a scene starts) to 1.2, past its target, and starts
   a 5-frame fade to black unless the screen is already black. */
void scene_start_fade_begin(void) {
    scene_start_fade_level = 1.2f;
    if (screen_fade_level < 1.0f) {
        fade_to_black(5);
    }
}
/* localdecomp:end func_L01_004BA7B8 */
