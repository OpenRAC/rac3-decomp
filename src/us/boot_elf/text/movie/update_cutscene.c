#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* NTSC-U version of `update_cutscene`: the minimum count 15 -> 18 (60 Hz). */
/* localdecomp:start func_U_003A6B18 */
extern CutscenePlayback cutscene_playback_us;
extern struct Hero hero_us;
extern f32 screen_fade_black_us[1];
extern s32 game_mode_pending_us;
extern struct Pad *hero_pad_us;
extern s32 D_00142690[];
extern s32 movie_play_flags_us;
extern s32 level_current;
extern s32 display_is_50hz_us[];
extern s16 disc_read_state_us[];
extern struct Moby *D_U_001DA088;
extern s32 D_001D4B60;
extern struct Moby *D_U_001DA51C;
extern struct Moby *D_U_001DA524;
extern void update_cutscene_effect(void);
extern s32 camera_track_apply(void);
extern void draw_ship_glass();
extern s32 sound_update_boot_us(void);
extern void front_reset_frame_draw_counts(void);
extern s32 stream_voice_play_preloaded(void);
extern void moby_anim_keys(struct Moby *);
extern void vec_scale(void *, void *, f32);
extern void update_ship_moby(struct Moby *, s32);
extern void front_draw_callback2_add(void (*)(), struct Moby *);
extern void moby_update_bounds(struct Moby *);
extern void func_U_00381CA0(struct Moby *, s32);
extern void func_U_00381BC8(struct Moby *);
extern s32 skin_get(void);
extern void lights_update(void);
extern void load_cutscene_chunk(void);
extern s32 read_cutscene_chunk(s32);
extern s32 disc_read_update(s32);
extern void level_frame_count_update(void);
/* Advances the running real-time cutscene by one frame: fades in, loads the next chunk when the
   current one runs out, poses every actor moby (positions are blended at half steps) and checks
   for a skip. Returns 1 when the player skips it. */
s32 update_cutscene(void) {
    s32 r;
    s32 over;
    f32 f;
    if (cutscene_playback_us.finished != 0) return 0;
    if (!(cutscene_playback_us.frame + 1 < cutscene_playback_us.length)) {
        game_mode_pending_us = 0;
        cutscene_playback_us.finished = 1;
        return 0;
    }
    front_reset_frame_draw_counts();
    update_cutscene_effect();
    f = screen_fade_black_us[0] - 0.34f;
    cutscene_playback_us.chunk_frame++;
    cutscene_playback_us.frame++;
    screen_fade_black_us[0] = f;
    if (f < 0.0f) screen_fade_black_us[0] = 0.0f;
    if (!(cutscene_playback_us.frame < cutscene_playback_us.voice_frame)) stream_voice_play_preloaded();
    r = 0;
    over = !(cutscene_playback_us.frame < cutscene_playback_us.length);
    if (cutscene_playback_us.frame >= 18 && screen_fade_black_us[0] == 0.0f) {
        if (((D_00142690[0] & 0xFFFF0000) != 0 || movie_play_flags_us != 0 || level_current <= 0)
            && (((long)*(unsigned long *)&hero_pad_us->held >> 32) & 0x800)) {
            r = 1;
        } else if ((*(unsigned long *)&hero_pad_us->held & 0x8000000000FUL) == 0x8000000000FUL) {
            r = 1;
        }
    }
    if (r != 0 || over) {
        cutscene_playback_us.finished = 1;
        game_mode_pending_us = 0;
    } else {
        s32 i;
        s32 v;
        s32 lim = display_is_50hz_us[0] ? 0x50 : 0x60;
        if (cutscene_playback_us.chunk_frame >= lim) {
            cutscene_playback_us.chunk++;
            if (disc_read_state_us[0] != 0) disc_read_update(1);
            load_cutscene_chunk();
            read_cutscene_chunk(cutscene_playback_us.chunk + 1);
        }
        v = camera_track_apply();
        for (i = 0; i < cutscene_playback_us.actor_count; i++) {
            struct Moby *o = cutscene_playback_us.actors[i];
            s32 h = cutscene_playback_us.chunk_frame >> 1;
            u8 *p;
            vu0_v4 a, b;
            o->cur_key = h + 1;
            o->prev_key = h;
            moby_anim_keys(o);
            o->anim_time = (f32)(cutscene_playback_us.chunk_frame & 1) * 0.5f;
            if (v != 0 && (cutscene_playback_us.chunk_frame & 1)) o->anim_time = 1.0f;
            p = o->pvar;
            vec_scale(&a, p + o->prev_key * 16, 1.0f - o->anim_time);
            vec_scale(&b, p + o->cur_key * 16, o->anim_time);
            {
                vu0_q x, y;
                __asm__("lqc2 %0, %1" : "=j"(x) : "m"(a));
                __asm__("lqc2 %0, %1" : "=j"(y) : "m"(b));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                __asm__("sqc2 %1, %0" : "=m"(o->position) : "j"(x));
            }
            {
                s32 aa = o->oclass;
                if (aa == 0xD54) {
                    o->metal_dist = 8;
                    update_ship_moby(o, 0);
                    if (D_U_001DA088 == 0 || D_U_001DA088->oclass == aa) front_draw_callback2_add(draw_ship_glass, o);
                }
            }
            o->bounds_frame = 0xFF;
            moby_update_bounds(o);
            if (o->oclass == 0) {
                hero_us.body_moby = o;
                func_U_00381CA0(o, 1);
            }
            if (o->oclass == 10) func_U_00381BC8(o);
        }
        if (D_001D4B60 == 4 || skin_get() > 0) {
            struct Moby *e;
            for (e = D_U_001DA51C; e < D_U_001DA524; e++) {
                if (e->state < 0xFE && e->oclass == 0x50A) e->mode_flags |= 1;
            }
        }
    }
    sound_update_boot_us();
    lights_update();
    level_frame_count_update();
    return r;
}
/* localdecomp:end func_U_003A6B18 */
