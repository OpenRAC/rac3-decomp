#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/cutscene.h"
/* localdecomp:start func_L01_004B66E0 */
#include "vu0.h"

extern CutscenePlayback playing_scene_us;
extern u8 popup_queue_us[];
extern f32 screen_fade_level_us;
extern s32 D_001D4D40;
extern struct Pad *hero_pad_us;
extern s32 display_is_50hz_us[];
extern s16 D_001CCFD4[];

extern void fonts_init_us(void *);
extern s32 game_mode_pop_us(s32, s32);
extern void veldin_cutscene_screens_update(void);
extern void front_reset_frame_draw_counts_us(void);
extern void moby_update_all_us(void);
extern void sound_emitters_update(void);
extern void hero_model_setup(void *, s32);
extern void hero_tick_us(void);
extern void particle_update_all_us(void);
extern f32 approach_float_us(f32 *, f32, f32);
extern void stream_voice_play_preloaded_us(void);
extern s32 popup_queue_show_next_us(void *);
extern void disc_read_update_us(s32);
extern void front_scene_load_us(void);
extern s32 cutscene_chunk_read(s32);
extern s32 camera_track_apply_us(void);
extern void moby_anim_keys_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_update_bounds_us(void *);
extern f32 vec_distance_us(void *, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void moby_ground_probe(void *);
extern void hero_moby_effects_us(void *);
extern void veldin_scene_update_us(void);
extern void func_0039EE68(void);
extern void lights_update_us(void);
extern void gfx_compute_light_direction(void);
extern void level_frame_count_update_us(void);

/* Per-frame update of an in-engine scene: handles fading, skipping and the end, loads the next
   chunk, and poses every scene object from its keyframes. */
void scripted_scene_update_us(void) {
    s32 k;
    s32 lim;
    s32 done;
    s32 end;
    s32 r;
    s32 i;
    vu0_v4 a, b;

    if (playing_scene_us.finished != 0) {
        return;
    }
    if (playing_scene_us.length == 0) {
        fonts_init_us(popup_queue_us);
        playing_scene_us.finished = 1;
        game_mode_pop_us(0, 0);
        return;
    }
    if (playing_scene_us.length < playing_scene_us.frame + 15) {
        k = playing_scene_us.length - 15;
        screen_fade_level_us = (f32)(playing_scene_us.frame - k) * 0.06666667f;
    }
    front_reset_frame_draw_counts_us();
    veldin_cutscene_screens_update();
    moby_update_all_us();
    sound_emitters_update();
    hero_tick_us();
    particle_update_all_us();
    playing_scene_us.chunk_frame++;
    playing_scene_us.frame++;
    if (playing_scene_us.frame < 30) {
        approach_float_us(&screen_fade_level_us, 0.0f, 0.0400000028f);
        if (screen_fade_level_us > 1.0f) {
            screen_fade_level_us = 1.0f;
        }
    }
    if (playing_scene_us.frame >= playing_scene_us.voice_frame) {
        stream_voice_play_preloaded_us();
    }
    done = 0;
    end = playing_scene_us.frame >= playing_scene_us.length;
    if (playing_scene_us.frame >= 18 && screen_fade_level_us == 0.0f) {
        if (!(D_001D4D40 & 0x80)) {
            s32 f = D_001D4D40 & ~0xC0;
            if (f != 2) {
                if (f == 0 && (hero_pad_us->pressed & 0x9FF)) {
                    done = 1;
                } else {
                    s32 m = hero_pad_us->pressed & 0x800;
                    done = m != 0;
                }
            }
        }
    }
    if (done) {
        D_001D4D40 &= ~0x80;
        popup_queue_us[0x64] = 1;
        fonts_init_us(popup_queue_us);
        playing_scene_us.finished = 1;
        game_mode_pop_us(0, 0);
    } else if (end) {
        D_001D4D40 &= ~0x80;
        playing_scene_us.finished = 1;
        if (popup_queue_show_next_us(popup_queue_us) == 0) {
            game_mode_pop_us(0, 0);
        }
    } else {
        lim = 0x60;
        if (display_is_50hz_us[0]) {
            lim = 0x50;
        }
        if (playing_scene_us.chunk_frame >= lim) {
            playing_scene_us.chunk++;
            if (D_001CCFD4[0] != 0) {
                disc_read_update_us(1);
            }
            front_scene_load_us();
            cutscene_chunk_read(playing_scene_us.chunk + 1);
        }
        r = camera_track_apply_us();
        for (i = 0; i < playing_scene_us.actor_count; i++) {
            struct Moby *o = playing_scene_us.actors[i];
            u8 *base;
            s32 h = playing_scene_us.chunk_frame >> 1;
            o->cur_key = h + 1;
            o->prev_key = h;
            moby_anim_keys_us(o);
            o->anim_time = (f32)(playing_scene_us.chunk_frame & 1) * 0.5f;
            if (r != 0 && (playing_scene_us.chunk_frame & 1) && o->bolts == 0) {
                o->anim_time = 1.0f;
            }
            base = o->pvar;
            vec_scale_us(&a, base + o->prev_key * 16, 1.0f - o->anim_time);
            vec_scale_us(&b, base + o->cur_key * 16, o->anim_time);
            vec_add_ab(&o->position, &a, &b);
            o->bounds_frame = 0xFF;
            moby_update_bounds_us(o);
            if (o->metal_dist) {
                if (playing_scene_us.chunk != 0 && playing_scene_us.chunk_frame < 16) {
                    f32 d = vec_distance_us(o, &o->rotation);
                    if (d < 20.0f) {
                        f32 s = (f32)playing_scene_us.chunk_frame * 0.0625f;
                        vec3_lerp_us(o, &o->rotation, o, s);
                        o->bsphere.w += d * (1.0f - s);
                    }
                } else {
                    *(vu0_q *)&o->rotation = *(vu0_q *)o;
                    o->mode_flags |= 0x100;
                }
            }
            if (o->shadow_range) {
                moby_ground_probe(o);
            }
            if (o->oclass == 0 || o->oclass == 0xF6B) {
                hero_model_setup(o, 0);
            }
            if (o->oclass == 0xA || o->oclass == 0x19C9 || o->oclass == 0x1159 || o->oclass == 0x1F6B || o->oclass == 0x57 || o->oclass == 0x259 || o->oclass == 0x1F6B) {
                hero_moby_effects_us(o);
            }
        }
    }
    veldin_scene_update_us();
    func_0039EE68();
    lights_update_us();
    gfx_compute_light_direction();
    level_frame_count_update_us();
}
/* localdecomp:end func_L01_004B66E0 */
