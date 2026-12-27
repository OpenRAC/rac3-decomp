#include "common.h"
#include "names/us/frontbin.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* NTSC-U version of `update_cutscene`: the frame-count threshold is 18, not 15 (60 Hz). */
/* localdecomp:start func_U_003A1438 */
#include "vu0.h"
extern CutscenePlayback D_U_00225780;
extern struct Hero hero_us;
extern s32 game_mode_pending_frontbin_us;
extern struct Pad *hero_pad_us;
extern s32 D_00142690[];
extern s32 D_001D4D40;
extern s32 level_current;
extern s32 D_00143950[];
extern s16 D_001CCFD4[];
extern struct Moby *D_U_001DA088;
extern s32 D_001D4B60;
extern struct Moby *D_U_001DA51C;
extern struct Moby *D_U_001DA524;
extern void front_reset_frame_draw_counts(void);
extern s32 stream_voice_play_preloaded(void);
extern void moby_anim_keys(struct Moby *);
extern void vec_scale(void *, void *, f32);
extern void update_ship_moby(struct Moby *, s32);
extern void front_draw_callback2_add(void (*)(), struct Moby *);
extern void moby_update_bounds(struct Moby *);
extern void func_U_0037DD10(struct Moby *, s32);
extern void func_U_0037DC38(struct Moby *);
extern s32 skin_get(void);
extern void lights_update(void);
extern void load_cutscene_chunk(void);
extern s32 disc_read_update(s32);
extern void level_frame_count_update(void);
extern f32 D_U_001D9C50[1];
extern void update_cutscene_effect_us(void);
extern s32 camera_track_apply(void);
extern void draw_ship_glass_us(void *);
extern s32 read_cutscene_chunk(s32);
extern void front_sound_update_us();
/* Advances the running real-time cutscene by one frame: fades in, loads the next chunk when the
   current one runs out, poses every actor moby (positions are blended at half steps) and checks
   for a skip. Returns 1 when the player skips it. */
s32 update_cutscene(void) {
    s32 r;
    s32 over;
    f32 f;
    if (D_U_00225780.finished != 0) return 0;
    if (!(D_U_00225780.frame + 1 < D_U_00225780.length)) {
        game_mode_pending_frontbin_us = 0;
        D_U_00225780.finished = 1;
        return 0;
    }
    front_reset_frame_draw_counts();
    update_cutscene_effect_us();
    f = D_U_001D9C50[0] - 0.34f;
    D_U_00225780.chunk_frame++;
    D_U_00225780.frame++;
    D_U_001D9C50[0] = f;
    if (f < 0.0f) D_U_001D9C50[0] = 0.0f;
    if (!(D_U_00225780.frame < D_U_00225780.voice_frame)) stream_voice_play_preloaded();
    r = 0;
    over = !(D_U_00225780.frame < D_U_00225780.length);
    if (D_U_00225780.frame >= 18 && D_U_001D9C50[0] == 0.0f) {
        if (((D_00142690[0] & 0xFFFF0000) != 0 || D_001D4D40 != 0 || level_current <= 0)
            && (((s32 *)&*(unsigned long *)&hero_pad_us->held)[1] & 0x800)) {
            r = 1;
        } else {
            r = 1;
            if ((*(unsigned long *)&hero_pad_us->held & 0x8000000000FUL) ^ 0x8000000000FUL) r = 0;
        }
    }
    if (r != 0 || over) {
        D_U_00225780.finished = 1;
        game_mode_pending_frontbin_us = 0;
    } else {
        s32 i;
        s32 v;
        s32 lim = D_00143950[0] ? 0x50 : 0x60;
        if (D_U_00225780.chunk_frame >= lim) {
            D_U_00225780.chunk++;
            if (D_001CCFD4[0] != 0) disc_read_update(1);
            load_cutscene_chunk();
            read_cutscene_chunk(D_U_00225780.chunk + 1);
        }
        v = camera_track_apply();
        for (i = 0; i < D_U_00225780.actor_count; i++) {
            struct Moby *o = D_U_00225780.actors[i];
            s32 h = D_U_00225780.chunk_frame >> 1;
            u8 *p;
            vu0_v4 a, b;
            o->cur_key = h + 1;
            o->prev_key = h;
            moby_anim_keys(o);
            o->anim_time = (f32)(D_U_00225780.chunk_frame & 1) * 0.5f;
            if (v != 0 && (D_U_00225780.chunk_frame & 1)) o->anim_time = 1.0f;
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
                    if (D_U_001DA088 == 0 || D_U_001DA088->oclass == aa) front_draw_callback2_add(draw_ship_glass_us, o);
                }
            }
            o->bounds_frame = 0xFF;
            moby_update_bounds(o);
            if (o->oclass == 0) {
                hero_us.body_moby = o;
                func_U_0037DD10(o, 1);
            }
            if (o->oclass == 10) func_U_0037DC38(o);
        }
        if (D_001D4B60 == 4 || skin_get() > 0) {
            struct Moby *e;
            for (e = D_U_001DA51C; e < D_U_001DA524; e++) {
                if (e->state < 0xFE && e->oclass == 0x50A) e->mode_flags |= 1;
            }
        }
    }
    front_sound_update_us();
    lights_update();
    level_frame_count_update();
    return r;
}
/* localdecomp:end func_U_003A1438 */
