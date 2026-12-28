#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"

/*
 * NTSC-U version of `load_cutscene` in src/frontbin/movie/update_cutscene.c: (frontbin): 5 -> 6; 5
 * -> 6.
 */
#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"


extern s32 stream_voice_play_preloaded(void);
extern void load_cutscene_chunk(void);
extern s32 disc_read_update(s32);
typedef struct {
    /* 0x0000 */ u8 pad[0x1284 + DISC_TOC_SHIFT];
    /* 0x1284 */ s32 unk_1284;
    /* 0x1288 */ u8 pad1288[0x1300 - 0x1288];
    /* 0x1300 */ CutsceneTocEntry r[1];
} CutsceneTocView;
extern CutscenePlayback D_U_00225780_003A6F28;
extern CutsceneTocView D_160C40_003A6F28;
extern CutsceneAudioState D_1CCFD0_003A6F28;
extern CutsceneOptionsView D_00143950_003A6F28;
extern u32 D_142BA0[];
extern s32 D_U_0022766C[];
extern u8 D_1A5DC0[];
extern u8 D_U_001D99E0[8];
extern u8 D_U_001D9920[8];
extern u8 D_U_001E22C0[];
extern u8 D_U_001D9960[8];
extern u8 D_U_001D99A0[8];
extern f32 cutscene_camera_fov_scale_us;
extern s32 cutscene_camera_pull_back_us;
extern s32 game_mode_us;
extern s32 D_U_001D9C5C_003A6F28;
extern s32 D_U_001D9C60_003A6F28;
extern f32 D_U_001D9C50_003A6F28[1];
extern s32 D_U_001D9C58_003A6F28[1];
extern void fill_words(void *, s32, s32);
extern void fade_to_black(s32);
extern void stream_voice_request(s32, s32);
extern s32 func_12C908(s32);
/* localdecomp:start func_U_003A1AD0 */
extern s32 read_cutscene_chunk(s32);
extern void init_cutscene_effect(void);
extern void front_sound_update_us(void);
extern s32 disc_read_start(s32, s32, s32);
/* Loads real-time cutscene lvl: marks its id as seen, clears the cutscene state and buffers,
   reads its extra data and first chunk, starts its audio stream and waits until that is ready.
   Returns 0 if the id has no cutscene, else 1. */
s32 load_cutscene_us(s32 lvl) {
    s32 slot;
    s32 b;
    s32 i;
    s32 dst;
    s32 n;
    s32 off;
    CutsceneOptionsView *p;
    if (lvl >= 0) { u32 *w = &D_142BA0[(u32)lvl >> 2]; *w |= 1 << (lvl & 0x1F); }
    slot = find_cutscene_slot(lvl);
    if (slot < 0) return 0;
    fill_words(D_1A5DC0, 0, 0x230);
    fill_words(&D_U_00225780_003A6F28, 0, 0x1E0);
    fill_words(D_U_001D99E0, 0, 0x40);
    fill_words(D_U_001D9920, 0, 0x40);
    fill_words(D_U_001E22C0, 0, 0x40);
    fill_words(D_U_001E22C0 + 0x40, 0, 0x40);
    fill_words(D_U_001D9960, 0, 0x40);
    fill_words(D_U_001D99A0, 0, 0x40);
    b = D_U_0022766C[0];
    D_U_00225780_003A6F28.slot = slot;
    D_U_00225780_003A6F28.chunk_data = b - 0x82000;
    D_U_00225780_003A6F28.chunk_packed = b - 0x102000;
    cutscene_camera_fov_scale_us = 1.0f;
    cutscene_camera_pull_back_us = 0;
    D_U_00225780_003A6F28.frame = 0;
    D_U_00225780_003A6F28.chunk = 0;
    D_U_00225780_003A6F28.effect_buffer = b - 0x90000;
    { s32 j; for (j = 0; j < 1; j++) { D_U_001D9C50_003A6F28[j] = 1.0f; D_U_001D9C58_003A6F28[j] = 0; } }
    game_mode_us = 2;
    D_U_001D9C5C_003A6F28 = 1;
    D_U_001D9C60_003A6F28 = 0x34;
    p = &D_00143950_003A6F28;
    if (p->unk_06 != 0) {
        D_U_00225780_003A6F28.subtitles = 0;
        dst = D_U_00225780_003A6F28.effect_buffer + 0x8E000;
        n = D_160C40_003A6F28.r[D_U_00225780_003A6F28.slot].unk_0C;
        off = D_160C40_003A6F28.r[D_U_00225780_003A6F28.slot].off;
        if (n > 0) {
            disc_read_start(dst, off + D_160C40_003A6F28.unk_1284, n);
            disc_read_update(1);
            D_U_00225780_003A6F28.subtitles = dst;
        }
    }
    if (D_1CCFD0_003A6F28.unk_04 != 0) {
        fade_to_black(6);
        disc_read_update(1);
        read_cutscene_chunk(0);
    } else {
        read_cutscene_chunk(0);
        fade_to_black(6);
    }
    if (D_1CCFD0_003A6F28.unk_04 != 0) disc_read_update(1);
    load_cutscene_chunk();
    init_cutscene_effect();
    stream_voice_request(D_U_00225780_003A6F28.slot + 4000, 0);
    while (D_1CCFD0_003A6F28.unk_76 != 0 || D_1CCFD0_003A6F28.unk_9E != 3 || D_1CCFD0_003A6F28.unk_98 >= 7000) {
        front_sound_update_us();
        func_12C908(0);
    }
    D_U_00225780_003A6F28.voice_frame = -3;
    stream_voice_play_preloaded();
    read_cutscene_chunk(1);
    for (i = 0; D_U_00225780_003A6F28.voice_frame < i; i--) func_12C908(0);
    return 1;
}
/* localdecomp:end func_U_003A1AD0 */
