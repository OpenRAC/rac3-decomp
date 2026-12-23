#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004B9D20 (src/levels/shared/L01_004B8EC8.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad0[4];
    s16 h4;
    u8 pad6[0x70];
    s16 h76;
    u8 pad78[0x20];
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} SceneStreamState;
extern f32 D_L01_001DF9D0_004B6188[1];
extern s32 D_L01_001DF9D8_004B6188[1];
extern u8 D_L01_001DFA64_004B6188;
extern u8 D_L01_001DFA65_004B6188;
extern u8 D_L01_001DFA66_004B6188;
extern f32 D_L01_001DFA68_004B6188;
extern f32 D_L01_001DFA6C_004B6188;
extern f32 D_L01_001DFA70_004B6188;
extern s32 D_L01_001D6720_004B6188;
extern SceneStreamState sound_stream_state_us;
extern s32 D_L01_001DF9DC_004B6188;
extern s32 D_L01_001DF9E0_004B6188;
extern void whip_rope_set_hidden(s32);

/* localdecomp:start func_L01_004B6188 */
typedef struct {
    u8 pad0[0xC];
    u8 b0C;
    u8 pad0D[0x3B];
    s32 w48[1];
} SceneEndMobyClass;

typedef struct {
    u8 pad0[0x24];
    SceneEndMobyClass *p24;
    u8 pad28[0x40];
    s32 w68;
} SceneEndMoby;

typedef struct {
    u8 pad0[0x10];
    f32 v10[2];
    f32 f18;
    u8 pad1C[4];
    f32 v20[4];
    u8 pad30[0x14];
    s16 h44;
    s16 h46;
    u8 pad48[0x28];
    s32 w70;
    s32 w74;
    s32 w78;
    u8 pad7C[4];
    f32 f80;
    f32 f84;
    f32 f88;
    f32 f8C;
    u8 pad90[0x110];
    SceneEndMoby *p1A0[1];
} PlayingSceneState;

typedef struct {
    u8 pad0[0x80];
    f32 v80[2];
    f32 f88;
    u8 pad8C[0x25C0 - 0x8C];
    s32 w25C0;
    u8 pad25C4[0x21];
    u8 b25E5;
} HeroSceneFields;

typedef struct {
    void (*fn)(void *);
    void *arg;
} SceneEndCallback;

extern PlayingSceneState D_L01_001E6E00_004B6188;
extern HeroSceneFields hero_us;
extern f32 D_L01_001DFA74_004B6188;
__asm__(".extern D_L01_001DFA74_004B6188, 4");
extern f32 D_L01_001E76B0_004B6188[];
extern u8 *D_L01_001DFC94_004B6188[] __attribute__((section(".sdata")));
extern SceneEndCallback D_L01_001D6724_004B6188;
__asm__(".extern D_L01_001D6724_004B6188, 16");
extern void *D_L01_001D6728_004B6188;
__asm__(".extern D_L01_001D6728_004B6188, 4");
extern s32 D_L01_001EA8A0_004B6188[];
extern s32 D_L01_001D6690_004B6188;
__asm__(".extern D_L01_001D6690_004B6188, 4");

extern void func_00385B60(s32);
extern void func_L01_0045CEB8(void);
extern void func_L01_0045CE70_004B6188(f32);
extern void func_003A3B00(void);
extern void cutscene_classes_unload(void);
extern void screen_fade_in_start(s32, f32);
extern void func_003821E8(s32);
extern void func_003830E8(void);
extern void func_003BD360(void *);
extern void func_L01_00500F10_004B6188(s32);
extern f32 func_003BE7F0(f32 *, s32, s32, f32);
extern void hero_update_item_visibility(void);
extern void hero_teleport(f32 *, f32 *, s32, s32);
extern void talk_tree_step(void *, void *, s32);
extern void music_set_active_track_value(s32);
extern void sequence_ship_show(void);

void scripted_scene_end(void) {
    s32 i;

    if (D_L01_001DF9D0_004B6188[0] < 0.5f) {
        func_00385B60(8);
    } else {
        func_00385B60(2);
    }
    if (sound_stream_state_us.h76 != 6 && sound_stream_state_us.h76 != 7) {
        sound_stream_state_us.h76 = 5;
    }
    if (sound_stream_state_us.h9E != 6 && sound_stream_state_us.h9E != 7) {
        sound_stream_state_us.h9E = 5;
    }
    func_L01_0045CEB8();
    func_L01_0045CE70_004B6188(1.0f);
    func_003A3B00();
    cutscene_classes_unload();
    D_L01_001DF9DC_004B6188 = 0;
    D_L01_001DF9E0_004B6188 = 0;
    D_L01_001DF9D8_004B6188[0] = 0;
    D_L01_001D6720_004B6188 = 0;
    screen_fade_in_start(0, 15.0f);
    func_003DFFD0();
    D_L01_001DFA64_004B6188 = D_L01_001E6E00_004B6188.w70;
    D_L01_001DFA65_004B6188 = D_L01_001E6E00_004B6188.w74;
    D_L01_001DFA66_004B6188 = D_L01_001E6E00_004B6188.w78;
    D_L01_001DFA68_004B6188 = D_L01_001E6E00_004B6188.f80;
    D_L01_001DFA6C_004B6188 = D_L01_001E6E00_004B6188.f84;
    D_L01_001DFA70_004B6188 = D_L01_001E6E00_004B6188.f88;
    D_L01_001DFA74_004B6188 = D_L01_001E6E00_004B6188.f8C;
    func_003821E8(0);
    D_L01_001E76B0_004B6188[0] = 0.62f;
    func_003830E8();
    for (i = 0; i < D_L01_001E6E00_004B6188.h44; i++) {
        SceneEndMoby *e = D_L01_001E6E00_004B6188.p1A0[i];
        if (e != 0) {
            e->p24->b0C--;
            e->p24->w48[e->p24->b0C] = 0;
            e->w68 = 0;
            func_003BD360(e);
            D_L01_001E6E00_004B6188.p1A0[i] = 0;
        }
    }
    whip_rope_set_hidden(0);
    if (hero_us.w25C0 != 0) {
        func_L01_00500F10_004B6188(1);
        {
            f32 f = func_003BE7F0(hero_us.v80, 0, 0, 0.5f);
            if (f > 2.0f && fabsf(hero_us.f88 - f) < 4.5f) {
                hero_us.f88 = f;
            }
        }
        hero_us.b25E5 = 0;
        hero_update_item_visibility();
        if (D_L01_001E6E00_004B6188.h46 != 0) {
            f32 g = func_003BE7F0(D_L01_001E6E00_004B6188.v10, 0, 0, 0.5f);
            if (g > 2.0f && fabsf(D_L01_001E6E00_004B6188.f18 - g) < 2.0f) {
                D_L01_001E6E00_004B6188.f18 = g;
            }
            hero_teleport(D_L01_001E6E00_004B6188.v10, D_L01_001E6E00_004B6188.v20, 0, 1);
        }
    }
    if (D_L01_001DFC94_004B6188[1] != 0) {
        *(u16 *)(D_L01_001DFC94_004B6188[1] + 0x34) &= 0xFFFE;
        if (D_L01_001DFC94_004B6188[1] != 0) {
            u8 *p = D_L01_001DFC94_004B6188[1];
            void *q = D_L01_001DFC94_004B6188[2];
            D_L01_001DFC94_004B6188[1] = 0;
            D_L01_001DFC94_004B6188[2] = 0;
            talk_tree_step(p, q, 1);
        }
    }
    music_set_active_track_value(0x1e);
    if (D_L01_001D6724_004B6188.fn != 0 && D_L01_001EA8A0_004B6188[0] == 0 && D_L01_001D6690_004B6188 != 2 &&
        D_L01_001D6690_004B6188 != 1) {
        D_L01_001D6724_004B6188.fn(D_L01_001D6728_004B6188);
        D_L01_001D6724_004B6188.fn = 0;
        D_L01_001D6724_004B6188.arg = 0;
    }
    sequence_ship_show();
}
/* localdecomp:end func_L01_004B6188 */
