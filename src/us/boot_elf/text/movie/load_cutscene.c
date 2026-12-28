#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/stream.h"

/*
 * NTSC-U version of `load_cutscene` in src/boot_elf/text/movie/update_cutscene.c:
 * `fade_to_black`(5) -> (6), data shifted.
 */
/* localdecomp:start func_U_003A71B0 */
typedef struct {
    /* 0x000 */ u8 pad[0x30];
    /* 0x030 */ s32 slot;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ u8 pad38[4];
    /* 0x03C */ s32 unk_3C;
    /* 0x040 */ u8 pad40[8];
    /* 0x048 */ s16 unk_48;
    /* 0x04A */ u8 pad4A[2];
    /* 0x04C */ s32 unk_4C;
    /* 0x050 */ u8 pad50[8];
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ u8 pad5C[0x68 - 0x5C];
    /* 0x068 */ s32 unk_68;
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ u8 pad70[0x1E0 - 0x70];
} CutscenePlayerState;
typedef struct {
    /* 0x000 */ u8 pad[8];
    /* 0x008 */ s32 off;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ u8 pad10[0x14C - 0x10];
} CutsceneDiscRecord;
typedef struct {
    /* 0x0000 */ u8 pad[0x1284 + DISC_TOC_SHIFT];
    /* 0x1284 */ s32 unk_1284;
    /* 0x1288 */ u8 pad1288[0x1300 - 0x1288];
    /* 0x1300 */ CutsceneDiscRecord r[1];
} CutsceneDiscToc;
typedef struct {
    /* 0x00 */ u8 pad[6];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 pad7[9];
} S_143950;
extern CutscenePlayerState cutscene_playback_us;
extern CutsceneDiscToc D_00160C40_003A71B0;
extern StreamState D_001CCFD0_003A71B0;
extern S_143950 D_00143950_003A71B0;
extern u32 D_142BA0[];
extern s32 memory_top_address_us[];
extern u8 D_1A5DC0[];
extern u8 D_U_001D99E0[8];
extern u8 D_U_001D9920[8];
extern u8 D_U_001E22C0[];
extern u8 D_U_001D9960[8];
extern u8 D_U_001D99A0[8];
extern f32 cutscene_camera_fov_scale_us;
extern s32 cutscene_camera_pull_back_us;
extern s32 game_mode_us;
extern s32 letterbox_active_us;
extern s32 letterbox_height_us;
extern f32 screen_fade_black_us[1];
extern s32 screen_fade_white_us[1];
extern void fill_words(void *, s32, s32);
extern s32 find_cutscene_slot(s32);
extern void fade_to_black(s32);
extern s32 read_cutscene_chunk(s32);
extern void load_cutscene_chunk(void);
extern void init_cutscene_effect(void);
extern void stream_voice_request(s32, s32);
extern s32 func_12C908(s32);
extern s32 stream_voice_play_preloaded(void);
extern s32 disc_read_start(s32, s32, s32);
extern s32 disc_read_update(s32);
extern s32 sound_update_boot_us(void);
__asm__(".extern D_U_001D9C60, 4");
/* Loads real-time cutscene lvl: marks its id as seen, clears the cutscene state and buffers,
   reads its extra data and first chunk, starts its audio stream and waits until that is ready.
   Returns 0 if the id has no cutscene, else 1. */
s32 load_cutscene_boot_us(s32 lvl) {
    s32 slot;
    s32 b;
    s32 i;
    s32 dst;
    s32 n;
    s32 off;
    S_143950 *p;
    if (lvl >= 0) { u32 *w = &D_142BA0[(u32)lvl >> 2]; *w |= 1 << (lvl & 0x1F); }
    slot = find_cutscene_slot(lvl);
    if (slot < 0) return 0;
    fill_words(D_1A5DC0, 0, 0x230);
    fill_words(&cutscene_playback_us, 0, 0x1E0);
    fill_words(D_U_001D99E0, 0, 0x40);
    fill_words(D_U_001D9920, 0, 0x40);
    fill_words(D_U_001E22C0, 0, 0x40);
    fill_words(D_U_001E22C0 + 0x40, 0, 0x40);
    fill_words(D_U_001D9960, 0, 0x40);
    fill_words(D_U_001D99A0, 0, 0x40);
    b = memory_top_address_us[0];
    cutscene_playback_us.slot = slot;
    cutscene_playback_us.unk_68 = b - 0x82000;
    cutscene_playback_us.unk_6C = b - 0x102000;
    cutscene_camera_fov_scale_us = 1.0f;
    cutscene_camera_pull_back_us = 0;
    cutscene_playback_us.unk_34 = 0;
    cutscene_playback_us.unk_3C = 0;
    cutscene_playback_us.unk_58 = b - 0x90000;
    { s32 j; for (j = 0; j < 1; j++) { screen_fade_black_us[j] = 1.0f; screen_fade_white_us[j] = 0; } }
    game_mode_us = 2;
    letterbox_active_us = 1;
    letterbox_height_us = 0x34;
    p = &D_00143950_003A71B0;
    if (p->unk_06 != 0) {
        cutscene_playback_us.unk_4C = 0;
        dst = cutscene_playback_us.unk_58 + 0x8E000;
        n = D_00160C40_003A71B0.r[cutscene_playback_us.slot].unk_0C;
        off = D_00160C40_003A71B0.r[cutscene_playback_us.slot].off;
        if (n > 0) {
            disc_read_start(dst, off + D_00160C40_003A71B0.unk_1284, n);
            disc_read_update(1);
            cutscene_playback_us.unk_4C = dst;
        }
    }
    if (D_001CCFD0_003A71B0.read_status != 0) {
        fade_to_black(6);
        disc_read_update(1);
        read_cutscene_chunk(0);
    } else {
        read_cutscene_chunk(0);
        fade_to_black(6);
    }
    if (D_001CCFD0_003A71B0.read_status != 0) disc_read_update(1);
    load_cutscene_chunk();
    init_cutscene_effect();
    stream_voice_request(cutscene_playback_us.slot + 4000, 0);
    while (D_001CCFD0_003A71B0.channels[1].state != 0 || D_001CCFD0_003A71B0.channels[2].state != 3 || D_001CCFD0_003A71B0.channels[2].track >= 7000) {
        sound_update_boot_us();
        func_12C908(0);
    }
    cutscene_playback_us.unk_48 = -3;
    stream_voice_play_preloaded();
    read_cutscene_chunk(1);
    for (i = 0; cutscene_playback_us.unk_48 < i; i--) func_12C908(0);
    return 1;
}
/* localdecomp:end func_U_003A71B0 */
