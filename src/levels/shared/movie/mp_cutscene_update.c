#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005FC688 */
#include "vu0.h"

typedef struct { u8 p0[0xC]; f32 fC; u8 p10[0x24]; u16 h34; u8 p36[0xA]; u8 b40; u8 b41; u8 p42[2]; f32 f44; u8 p48[0x19]; u8 b61; u8 p62; u8 b63; u8 p64[4]; u8 *w68; u8 p6C[3]; u8 b6F; u8 p70[0x44]; s16 hB4; } CutsceneActor;
typedef struct { u8 p0[0x34]; s32 elapsed_frames; s32 chunk_frame; s32 chunk; s16 total_frames; u8 p42[2]; s16 moby_count; u8 p46[2]; s16 h48; u8 p4A[0x16]; s8 finished; u8 p61[0x13F]; CutsceneActor *mobys[1]; } CutscenePlayer;
typedef struct { u8 p0[0x1A4]; s32 w1A4; } CutscenePad;

extern CutscenePlayer scene_player_mp;
extern u8 movie_queue_mp[];
extern f32 screen_fade_mp;
extern s32 movie_playback_flags_mp;
extern CutscenePad *mp_active_pad;
extern s32 mp_player_settings[];
extern s16 disc_read_state_mp[];

extern void popup_queue_flush(void *);
extern s32 game_mode_pop_mp(s32, s32);
extern void draw_requests_clear_mp(void);
extern void func_L04_00433E40(void);
extern void moby_update_all(void);
extern void sound_update_emitters_mp(void);
extern void particle_update_all(void);
extern f32 approach_float(f32 *, f32, f32);
extern void stream_promote_queued_mp(void);
extern s32 popup_queue_show_next_mp(void *);
extern void stream_pump_mp(s32);
extern void scene_chunk_start_actors_mp(void);
extern s32 scene_chunk_read_mp(s32);
extern s32 cutscene_camera_update_mp(void);
extern void moby_anim_keys(void *);
extern void vec_scale(void *, void *, f32);
extern void moby_update_bounds(void *);
extern f32 vec_distance(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void moby_ground_probe(void *);
extern void moby_glows_update_mp(void);
extern void sound_update_mp(void);
extern void lights_update(void);
extern void shadow_direction_update_mp(void);
extern void mp_frame_counters_update(void);

/* One frame of an in-engine cutscene: handles fading and button skipping, streams the next
   chunk, moves the camera and poses every scene moby between two animation frames, and leaves
   the mode when the scene ends or is skipped. */
void mp_cutscene_update(void) {
    s32 k;
    s32 chunk_frames;
    s32 skip;
    s32 ended;
    s32 camera_cut;
    s32 i;
    vu0_v4 a, b;

    if (scene_player_mp.finished != 0) {
        return;
    }
    if (scene_player_mp.total_frames == 0) {
        popup_queue_flush(movie_queue_mp);
        scene_player_mp.finished = 1;
        game_mode_pop_mp(0, 0);
        return;
    }
    if (scene_player_mp.total_frames < scene_player_mp.elapsed_frames + 15) {
        k = scene_player_mp.total_frames - 15;
        screen_fade_mp = (f32)(scene_player_mp.elapsed_frames - k) * 0.06666667f;
    }
    draw_requests_clear_mp();
    func_L04_00433E40();
    moby_update_all();
    sound_update_emitters_mp();
    particle_update_all();
    scene_player_mp.chunk_frame++;
    scene_player_mp.elapsed_frames++;
    if (scene_player_mp.elapsed_frames < 25) {
        approach_float(&screen_fade_mp, 0.0f, 0.048000004f);
        if (screen_fade_mp > 1.0f) {
            screen_fade_mp = 1.0f;
        }
    }
    if (scene_player_mp.elapsed_frames >= scene_player_mp.h48) {
        stream_promote_queued_mp();
    }
    skip = 0;
    ended = scene_player_mp.elapsed_frames >= scene_player_mp.total_frames;
    if (scene_player_mp.elapsed_frames >= 15 && screen_fade_mp == 0.0f) {
        if (!(movie_playback_flags_mp & 0x80)) {
            s32 f = movie_playback_flags_mp & ~0xC0;
            if (f != 2) {
                if (f == 0 && (mp_active_pad->w1A4 & 0x9FF)) {
                    skip = 1;
                } else {
                    s32 m = mp_active_pad->w1A4 & 0x800;
                    skip = m != 0;
                }
            }
        }
    }
    if (skip) {
        movie_playback_flags_mp &= ~0x80;
        movie_queue_mp[0x64] = 1;
        popup_queue_flush(movie_queue_mp);
        scene_player_mp.finished = 1;
        game_mode_pop_mp(0, 0);
    } else if (ended) {
        movie_playback_flags_mp &= ~0x80;
        scene_player_mp.finished = 1;
        if (popup_queue_show_next_mp(movie_queue_mp) == 0) {
            game_mode_pop_mp(0, 0);
        }
    } else {
        chunk_frames = 0x60;
        if (mp_player_settings[0]) {
            chunk_frames = 0x50;
        }
        if (scene_player_mp.chunk_frame >= chunk_frames) {
            scene_player_mp.chunk++;
            if (disc_read_state_mp[0] != 0) {
                stream_pump_mp(1);
            }
            scene_chunk_start_actors_mp();
            scene_chunk_read_mp(scene_player_mp.chunk + 1);
        }
        camera_cut = cutscene_camera_update_mp();
        for (i = 0; i < scene_player_mp.moby_count; i++) {
            CutsceneActor *moby = scene_player_mp.mobys[i];
            u8 *positions;
            s32 h = scene_player_mp.chunk_frame >> 1;
            moby->b41 = h + 1;
            moby->b40 = h;
            moby_anim_keys(moby);
            moby->f44 = (f32)(scene_player_mp.chunk_frame & 1) * 0.5f;
            if (camera_cut != 0 && (scene_player_mp.chunk_frame & 1) && moby->hB4 == 0) {
                moby->f44 = 1.0f;
            }
            positions = moby->w68;
            vec_scale(&a, positions + moby->b40 * 16, 1.0f - moby->f44);
            vec_scale(&b, positions + moby->b41 * 16, moby->f44);
            vec_add_ab((u8 *)moby + 0x10, &a, &b);
            moby->b61 = 0xFF;
            moby_update_bounds(moby);
            if (moby->b63) {
                if (scene_player_mp.chunk != 0 && scene_player_mp.chunk_frame < 16) {
                    f32 d = vec_distance(moby, (u8 *)moby + 0xF0);
                    if (d < 20.0f) {
                        f32 s = (f32)scene_player_mp.chunk_frame * 0.0625f;
                        vec3_lerp(moby, (u8 *)moby + 0xF0, moby, s);
                        moby->fC += d * (1.0f - s);
                    }
                } else {
                    *(vu0_q *)((u8 *)moby + 0xF0) = *(vu0_q *)moby;
                    moby->h34 |= 0x100;
                }
            }
            if (moby->b6F) {
                moby_ground_probe(moby);
            }
        }
    }
    moby_glows_update_mp();
    sound_update_mp();
    lights_update();
    shadow_direction_update_mp();
    mp_frame_counters_update();
}
/* localdecomp:end func_L39_005FC688 */
