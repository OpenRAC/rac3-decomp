#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/movie_types.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"

/* localdecomp:start func_L39_005F9EF0 */
#include "vu0.h"




extern struct ScenePlayerMp scene_player_mp_us;
extern u8 movie_queue_mp_us[];
extern f32 screen_fade_mp_us;
extern s32 D_L39_002405E8_005F91C8;
extern struct Pad *mp_active_pad_us;
extern s32 mp_player_settings_us[];
extern s16 D_L39_002257E4[];

extern void fonts_init_us(s32 *);
extern s32 game_mode_pop_mp(s32, s32);
extern void draw_requests_clear_mp(void);
extern void marcadia_effect_record_setup(void);
extern void moby_update_all_us(void);
extern void sound_update_emitters_mp(void);
extern void particle_update_all_us(void);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 mp_pending_entry_take_us(void);
extern s32 popup_queue_show_next_mp(void *);
extern s16 stream_pump_mp_us(s32);
extern void scene_chunk_start_actors_mp(void);
extern s32 scene_chunk_read_mp(s32);
extern s32 cutscene_camera_update_mp(void);
extern void moby_anim_keys_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_update_bounds_us(void *);
extern f32 vec_distance_us(void *, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void moby_ground_probe(void *);
extern void moby_glows_update_mp_us(void);
extern s32 sound_update_mp_us(void);
extern void lights_update_us(void);
extern void shadow_direction_update_mp(void);
extern void mp_frame_counters_update_us(void);


/* One frame of an in-engine cutscene: handles fading and button skipping, streams the next chunk,
   moves the camera and poses every scene moby between two animation frames, and leaves the mode
   when the scene ends or is skipped. */
void mp_cutscene_update_us(void) {
    s32 k;
    s32 lim;
    s32 done;
    s32 end;
    s32 r;
    s32 i;
    vu0_v4 a, b;

    if (scene_player_mp_us.finished != 0) {
        return;
    }
    if (scene_player_mp_us.total_frames == 0) {
        fonts_init_us((s32 *)movie_queue_mp_us);
        scene_player_mp_us.finished = 1;
        game_mode_pop_mp(0, 0);
        return;
    }
    if (scene_player_mp_us.total_frames < scene_player_mp_us.elapsed_frames + 15) {
        k = scene_player_mp_us.total_frames - 15;
        screen_fade_mp_us = (f32)(scene_player_mp_us.elapsed_frames - k) * 0.06666667f;
    }
    draw_requests_clear_mp();
    marcadia_effect_record_setup();
    moby_update_all_us();
    sound_update_emitters_mp();
    particle_update_all_us();
    scene_player_mp_us.chunk_frame++;
    scene_player_mp_us.elapsed_frames++;
    if (scene_player_mp_us.elapsed_frames < 30) {
        approach_float_us(&screen_fade_mp_us, 0.0f, 0.040000003f);
        if (screen_fade_mp_us > 1.0f) {
            screen_fade_mp_us = 1.0f;
        }
    }
    if (scene_player_mp_us.elapsed_frames >= scene_player_mp_us.unk_48) {
        mp_pending_entry_take_us();
    }
    done = 0;
    end = scene_player_mp_us.elapsed_frames >= scene_player_mp_us.total_frames;
    if (scene_player_mp_us.elapsed_frames >= 18 && screen_fade_mp_us == 0.0f) {
        if (!(D_L39_002405E8_005F91C8 & 0x80)) {
            s32 f = D_L39_002405E8_005F91C8 & ~0xC0;
            if (f != 2) {
                if (f == 0 && (mp_active_pad_us->pressed & 0x9FF)) {
                    done = 1;
                } else {
                    s32 m = mp_active_pad_us->pressed & 0x800;
                    done = m != 0;
                }
            }
        }
    }
    if (done) {
        D_L39_002405E8_005F91C8 &= ~0x80;
        movie_queue_mp_us[0x64] = 1;
        fonts_init_us((s32 *)movie_queue_mp_us);
        scene_player_mp_us.finished = 1;
        game_mode_pop_mp(0, 0);
    } else if (end) {
        D_L39_002405E8_005F91C8 &= ~0x80;
        scene_player_mp_us.finished = 1;
        if (popup_queue_show_next_mp(movie_queue_mp_us) == 0) {
            game_mode_pop_mp(0, 0);
        }
    } else {
        lim = 0x60;
        if (mp_player_settings_us[0]) {
            lim = 0x50;
        }
        if (scene_player_mp_us.chunk_frame >= lim) {
            scene_player_mp_us.chunk++;
            if (D_L39_002257E4[0] != 0) {
                stream_pump_mp_us(1);
            }
            scene_chunk_start_actors_mp();
            scene_chunk_read_mp(scene_player_mp_us.chunk + 1);
        }
        r = cutscene_camera_update_mp();
        for (i = 0; i < scene_player_mp_us.count; i++) {
            struct Moby *o = scene_player_mp_us.arr_1A0[i];
            u8 *base;
            s32 h = scene_player_mp_us.chunk_frame >> 1;
            o->cur_key = h + 1;
            o->prev_key = h;
            moby_anim_keys_us(o);
            o->anim_time = (f32)(scene_player_mp_us.chunk_frame & 1) * 0.5f;
            if (r != 0 && (scene_player_mp_us.chunk_frame & 1) && o->bolts == 0) {
                o->anim_time = 1.0f;
            }
            base = o->pvar;
            vec_scale_us(&a, base + o->prev_key * 16, 1.0f - o->anim_time);
            vec_scale_us(&b, base + o->cur_key * 16, o->anim_time);
            vec_add_ab(&o->position, &a, &b);
            o->bounds_seq = 0xFF;
            moby_update_bounds_us(o);
            if (o->metal_dist) {
                if (scene_player_mp_us.chunk != 0 && scene_player_mp_us.chunk_frame < 16) {
                    f32 d = vec_distance_us(o, &o->rotation);
                    if (d < 20.0f) {
                        f32 s = (f32)scene_player_mp_us.chunk_frame * 0.0625f;
                        vec3_lerp_us(o, &o->rotation, o, s);
                        o->bsphere.w += d * (1.0f - s);
                    }
                } else {
                    *(vu0_q *)&((struct Moby *)o)->rotation.x = *(vu0_q *)o;
                    o->mode_flags |= 0x100;
                }
            }
            if (o->shadow_range) {
                moby_ground_probe(o);
            }
        }
    }
    moby_glows_update_mp_us();
    sound_update_mp_us();
    lights_update_us();
    shadow_direction_update_mp();
    mp_frame_counters_update_us();
}
/* localdecomp:end func_L39_005F9EF0 */
