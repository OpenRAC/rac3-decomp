#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L01_004B66E0 */
#include "vu0.h"

typedef struct { u8 p0[0xC]; f32 fC; u8 p10[0x24]; u16 h34; u8 p36[0xA]; u8 b40; u8 b41; u8 p42[2]; f32 f44; u8 p48[0x19]; u8 b61; u8 p62; u8 b63; u8 p64[4]; u8 *w68; u8 p6C[3]; u8 b6F; u8 p70[0x3A]; s16 hAA; u8 pAC[8]; s16 hB4; } SceneObjectMoby;
typedef struct { u8 p0[0x34]; s32 w34; s32 w38; s32 w3C; s16 h40; u8 p42[2]; s16 h44; u8 p46[2]; s16 h48; u8 p4A[0x16]; s8 b60; u8 p61[0x13F]; SceneObjectMoby *arr[1]; } PlayingSceneState;
typedef struct { u8 p0[0x1A4]; s32 w1A4; } SceneSkipPad;

extern PlayingSceneState playing_scene_us;
extern u8 popup_queue_us[];
extern f32 screen_fade_level_us;
extern s32 D_001D4D40;
extern SceneSkipPad *hero_pad_us;
extern s32 display_is_50hz_us[];
extern s16 D_001CCFD4[];

extern void func_0038E410(void *);
extern s32 func_0039BF98(s32, s32);
extern void veldin_cutscene_screens_update(void);
extern void func_003DFFD0(void);
extern void func_003C7AE8(void);
extern void sound_emitters_update(void);
extern void hero_model_setup(void *, s32);
extern void hero_tick_us(void);
extern void func_003C7DE0(void);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_0039C710(void);
extern s32 func_0038E440(void *);
extern void func_0039D6C8(s32);
extern void func_00395648(void);
extern s32 cutscene_chunk_read(s32);
extern s32 func_003E0190(void);
extern void func_003BD490(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_003C26C8(void *);
extern f32 func_003887C8(void *, void *);
extern void func_003886C0(void *, void *, void *, f32);
extern void moby_ground_probe(void *);
extern void hero_moby_effects_us(void *);
extern void veldin_scene_update_us(void);
extern void func_0039EE68(void);
extern void func_003CB5B0(void);
extern void func_L01_00437AB8(void);
extern void func_003E0068(void);

void scripted_scene_update(void) {
    s32 k;
    s32 lim;
    s32 done;
    s32 end;
    s32 r;
    s32 i;
    vu0_v4 a, b;

    if (playing_scene_us.b60 != 0) {
        return;
    }
    if (playing_scene_us.h40 == 0) {
        func_0038E410(popup_queue_us);
        playing_scene_us.b60 = 1;
        func_0039BF98(0, 0);
        return;
    }
    if (playing_scene_us.h40 < playing_scene_us.w34 + 15) {
        k = playing_scene_us.h40 - 15;
        screen_fade_level_us = (f32)(playing_scene_us.w34 - k) * 0.06666667f;
    }
    func_003DFFD0();
    veldin_cutscene_screens_update();
    func_003C7AE8();
    sound_emitters_update();
    hero_tick_us();
    func_003C7DE0();
    playing_scene_us.w38++;
    playing_scene_us.w34++;
    if (playing_scene_us.w34 < 30) {
        func_003BEBF8(&screen_fade_level_us, 0.0f, 0.0400000028f);
        if (screen_fade_level_us > 1.0f) {
            screen_fade_level_us = 1.0f;
        }
    }
    if (playing_scene_us.w34 >= playing_scene_us.h48) {
        func_0039C710();
    }
    done = 0;
    end = playing_scene_us.w34 >= playing_scene_us.h40;
    if (playing_scene_us.w34 >= 18 && screen_fade_level_us == 0.0f) {
        if (!(D_001D4D40 & 0x80)) {
            s32 f = D_001D4D40 & ~0xC0;
            if (f != 2) {
                if (f == 0 && (hero_pad_us->w1A4 & 0x9FF)) {
                    done = 1;
                } else {
                    s32 m = hero_pad_us->w1A4 & 0x800;
                    done = m != 0;
                }
            }
        }
    }
    if (done) {
        D_001D4D40 &= ~0x80;
        popup_queue_us[0x64] = 1;
        func_0038E410(popup_queue_us);
        playing_scene_us.b60 = 1;
        func_0039BF98(0, 0);
    } else if (end) {
        D_001D4D40 &= ~0x80;
        playing_scene_us.b60 = 1;
        if (func_0038E440(popup_queue_us) == 0) {
            func_0039BF98(0, 0);
        }
    } else {
        lim = 0x60;
        if (display_is_50hz_us[0]) {
            lim = 0x50;
        }
        if (playing_scene_us.w38 >= lim) {
            playing_scene_us.w3C++;
            if (D_001CCFD4[0] != 0) {
                func_0039D6C8(1);
            }
            func_00395648();
            cutscene_chunk_read(playing_scene_us.w3C + 1);
        }
        r = func_003E0190();
        for (i = 0; i < playing_scene_us.h44; i++) {
            SceneObjectMoby *o = playing_scene_us.arr[i];
            u8 *base;
            s32 h = playing_scene_us.w38 >> 1;
            o->b41 = h + 1;
            o->b40 = h;
            func_003BD490(o);
            o->f44 = (f32)(playing_scene_us.w38 & 1) * 0.5f;
            if (r != 0 && (playing_scene_us.w38 & 1) && o->hB4 == 0) {
                o->f44 = 1.0f;
            }
            base = o->w68;
            func_003886E8(&a, base + o->b40 * 16, 1.0f - o->f44);
            func_003886E8(&b, base + o->b41 * 16, o->f44);
            vec_add_ab((u8 *)o + 0x10, &a, &b);
            o->b61 = 0xFF;
            func_003C26C8(o);
            if (o->b63) {
                if (playing_scene_us.w3C != 0 && playing_scene_us.w38 < 16) {
                    f32 d = func_003887C8(o, (u8 *)o + 0xF0);
                    if (d < 20.0f) {
                        f32 s = (f32)playing_scene_us.w38 * 0.0625f;
                        func_003886C0(o, (u8 *)o + 0xF0, o, s);
                        o->fC += d * (1.0f - s);
                    }
                } else {
                    *(vu0_q *)((u8 *)o + 0xF0) = *(vu0_q *)o;
                    o->h34 |= 0x100;
                }
            }
            if (o->b6F) {
                moby_ground_probe(o);
            }
            if (o->hAA == 0 || o->hAA == 0xF6B) {
                hero_model_setup(o, 0);
            }
            if (o->hAA == 0xA || o->hAA == 0x19C9 || o->hAA == 0x1159 || o->hAA == 0x1F6B || o->hAA == 0x57 || o->hAA == 0x259 || o->hAA == 0x1F6B) {
                hero_moby_effects_us(o);
            }
        }
    }
    veldin_scene_update_us();
    func_0039EE68();
    func_003CB5B0();
    func_L01_00437AB8();
    func_003E0068();
}
/* localdecomp:end func_L01_004B66E0 */
