#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003A6890 (src/frontbin/3A6890.c): the frame-count threshold is 18, not 15 (60 Hz) */
/* localdecomp:start func_U_003A1438 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A1438;
typedef struct {
    u8 pad[0x10]; V4_003A1438 f10; u8 pad20[0x40 - 0x20]; u8 f40; u8 f41; u8 pad42[2]; f32 f44;
    u8 pad48[0x61 - 0x48]; u8 f61; u8 pad62; u8 f63; u8 pad64[4]; u8 *f68; u8 pad6C[0xAA - 0x6C]; s16 fAA;
} CutsceneActorPose;
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0x34 - 0x21]; u16 f34; u8 pad36[0xAA - 0x36]; s16 fAA; u8 padAC[0x100 - 0xAC]; } CutsceneSceneMoby;
typedef struct {
    u8 pad[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x60 - 0x4A]; s8 f60; u8 pad61[0x1A0 - 0x61]; CutsceneActorPose *f1A0[1];
} CutsceneFrameState;
typedef struct { u8 pad[0x1A0]; unsigned long f1A0; } CutscenePadButtons;
typedef struct { u8 pad[0x25C0]; CutsceneActorPose *f25C0; } CutsceneHeroLink;
extern CutsceneFrameState D_U_00225780;
extern CutsceneHeroLink hero_us;
extern s32 game_mode_pending_frontbin_us;
extern CutscenePadButtons *hero_pad_us;
extern s32 D_00142690[];
extern s32 D_001D4D40;
extern s32 level_current;
extern s32 D_00143950[];
extern s16 D_001CCFD4[];
extern CutsceneActorPose *D_U_001DA088;
extern s32 D_001D4B60;
extern CutsceneSceneMoby *D_U_001DA51C;
extern CutsceneSceneMoby *D_U_001DA524;
extern void front_reset_frame_draw_counts(void);
extern s32 stream_voice_play_preloaded(void);
extern void moby_anim_keys(CutsceneActorPose *);
extern void vec_scale(void *, void *, f32);
extern void update_ship_moby(CutsceneActorPose *, s32);
extern void front_draw_callback2_add(void (*)(), CutsceneActorPose *);
extern void moby_update_bounds(CutsceneActorPose *);
extern void func_U_0037DD10(CutsceneActorPose *, s32);
extern void func_U_0037DC38(CutsceneActorPose *);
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
s32 update_cutscene(void) {
    s32 r;
    s32 over;
    f32 f;
    if (D_U_00225780.f60 != 0) return 0;
    if (!(D_U_00225780.f34 + 1 < D_U_00225780.f40)) {
        game_mode_pending_frontbin_us = 0;
        D_U_00225780.f60 = 1;
        return 0;
    }
    front_reset_frame_draw_counts();
    update_cutscene_effect_us();
    f = D_U_001D9C50[0] - 0.34f;
    D_U_00225780.f38++;
    D_U_00225780.f34++;
    D_U_001D9C50[0] = f;
    if (f < 0.0f) D_U_001D9C50[0] = 0.0f;
    if (!(D_U_00225780.f34 < D_U_00225780.f48)) stream_voice_play_preloaded();
    r = 0;
    over = !(D_U_00225780.f34 < D_U_00225780.f40);
    if (D_U_00225780.f34 >= 18 && D_U_001D9C50[0] == 0.0f) {
        if (((D_00142690[0] & 0xFFFF0000) != 0 || D_001D4D40 != 0 || level_current <= 0)
            && (((s32 *)&hero_pad_us->f1A0)[1] & 0x800)) {
            r = 1;
        } else {
            r = 1;
            if ((hero_pad_us->f1A0 & 0x8000000000FUL) ^ 0x8000000000FUL) r = 0;
        }
    }
    if (r != 0 || over) {
        D_U_00225780.f60 = 1;
        game_mode_pending_frontbin_us = 0;
    } else {
        s32 i;
        s32 v;
        s32 lim = D_00143950[0] ? 0x50 : 0x60;
        if (D_U_00225780.f38 >= lim) {
            D_U_00225780.f3C++;
            if (D_001CCFD4[0] != 0) disc_read_update(1);
            load_cutscene_chunk();
            read_cutscene_chunk(D_U_00225780.f3C + 1);
        }
        v = camera_track_apply();
        for (i = 0; i < D_U_00225780.f44; i++) {
            CutsceneActorPose *o = D_U_00225780.f1A0[i];
            s32 h = D_U_00225780.f38 >> 1;
            u8 *p;
            V4_003A1438 a, b;
            o->f41 = h + 1;
            o->f40 = h;
            moby_anim_keys(o);
            o->f44 = (f32)(D_U_00225780.f38 & 1) * 0.5f;
            if (v != 0 && (D_U_00225780.f38 & 1)) o->f44 = 1.0f;
            p = o->f68;
            vec_scale(&a, p + o->f40 * 16, 1.0f - o->f44);
            vec_scale(&b, p + o->f41 * 16, o->f44);
            {
                vu0_q x, y;
                __asm__("lqc2 %0, %1" : "=j"(x) : "m"(a));
                __asm__("lqc2 %0, %1" : "=j"(y) : "m"(b));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                __asm__("sqc2 %1, %0" : "=m"(o->f10) : "j"(x));
            }
            {
                s32 aa = o->fAA;
                if (aa == 0xD54) {
                    o->f63 = 8;
                    update_ship_moby(o, 0);
                    if (D_U_001DA088 == 0 || D_U_001DA088->fAA == aa) front_draw_callback2_add(draw_ship_glass_us, o);
                }
            }
            o->f61 = 0xFF;
            moby_update_bounds(o);
            if (o->fAA == 0) {
                hero_us.f25C0 = o;
                func_U_0037DD10(o, 1);
            }
            if (o->fAA == 10) func_U_0037DC38(o);
        }
        if (D_001D4B60 == 4 || skin_get() > 0) {
            CutsceneSceneMoby *e;
            for (e = D_U_001DA51C; e < D_U_001DA524; e++) {
                if (e->f20 < 0xFE && e->fAA == 0x50A) e->f34 |= 1;
            }
        }
    }
    front_sound_update_us();
    lights_update();
    level_frame_count_update();
    return r;
}
/* localdecomp:end func_U_003A1438 */
