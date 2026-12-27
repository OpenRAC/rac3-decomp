#ifndef STRUCTS_GLOBALS_MOVIE_H
#define STRUCTS_GLOBALS_MOVIE_H

/*
 * Globals of scenes and movies. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

struct Moby;

/* `cutscene_playback`. */
struct KorosCutscenePlayback {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ s32 scene;
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 unk_38[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 unk_46[0x15A];
    /* 0x1A0 */ u8 *mobys[4];
    /* 0x1B0 */ u8 *centerpiece;
};

/* `cutscene_screen_effect`. */
struct CutsceneScreenEffect {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xC];
    /* 0x40 */ void *unk_40[4];
};

/* `movie_video_dec`. */
struct MovieVideoDec {
    /* 0x00 */ u8 unk_00[0xB0];
    /* 0xB0 */ s32 dma_handler_id;
};

/* `movie_video_decoder`. */
struct MovieVideoDecoder {
    /* 0x00 */ u8 unk_00[0xB0];
    /* 0xB0 */ s32 handle;
};

/* `mpeg_pes_trick_mode_bits`. */
struct MpegPesTrickModeBits {
    /* 0x00 */ u8 unk_00[16];
};

/* `particle_pool_slots`. */
struct ParticlePoolSlots {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 roll;
    /* 0x28 */ f32 size;
    /* 0x2C */ u8 unk_2C[0x4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0x4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 texture;
};

/* `playing_scene`, the data at 0x50. */
struct PlayingSceneUnk50 {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ void *unk_40[4];
};

/* `playing_scene`. */
struct PlayingScene {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ f32 unk_10[2];
    /* 0x018 */ f32 spot_ground_z;
    /* 0x01C */ u8 unk_1C[0x4];
    /* 0x020 */ f32 angles[4];
    /* 0x030 */ s32 scene_num;
    /* 0x034 */ s32 timer;
    /* 0x038 */ s32 chunk_frame;
    /* 0x03C */ s32 chunk;
    /* 0x040 */ s16 length;
    /* 0x042 */ u8 unk_42[0x2];
    /* 0x044 */ s16 count;
    /* 0x046 */ s16 unk_46;
    /* 0x048 */ s16 unk_48;
    /* 0x04A */ u8 unk_4A[0x6];
    /* 0x050 */ struct PlayingSceneUnk50 *unk_50;
    /* 0x054 */ u8 unk_54[0x4];
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ s16 unk_5C;
    /* 0x05E */ s16 unk_5E;
    /* 0x060 */ s8 unk_60;
    /* 0x061 */ u8 unk_61[0x7];
    /* 0x068 */ s32 unk_68;
    /* 0x06C */ void *unk_6C;
    /* 0x070 */ s32 unk_70;
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ s32 unk_78;
    /* 0x07C */ s16 unk_7C;
    /* 0x07E */ s16 unk_7E;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ f32 unk_84;
    /* 0x088 */ f32 unk_88;
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ u32 arr90[68];
    /* 0x1A0 */ u8 *mobys[3];
    /* 0x1AC */ u8 *moby;
};

/* `scene_player_mp`. */
struct ScenePlayerMp {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ s32 elapsed_frames;
    /* 0x038 */ s32 chunk_frame;
    /* 0x03C */ s32 chunk;
    /* 0x040 */ s16 total_frames;
    /* 0x042 */ u8 unk_42[0x2];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 unk_46[0x2];
    /* 0x048 */ s16 unk_48;
    /* 0x04A */ u8 unk_4A[0x2];
    /* 0x04C */ u8 *subtitles;
    /* 0x050 */ void *screen;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ u8 unk_58[0x8];
    /* 0x060 */ s8 finished;
    /* 0x061 */ u8 unk_61[0x3];
    /* 0x064 */ u8 *arr;
    /* 0x068 */ u8 *unk_68;
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ u8 unk_70[0xC];
    /* 0x07C */ s16 unk_7C;
    /* 0x07E */ s16 unk_7E;
    /* 0x080 */ u8 unk_80[0x120];
    /* 0x1A0 */ void *arr_1A0[1];
};

/* `ship_glass_world_vertices`. */
struct ShipGlassWorldVertices {
    /* 0x00 */ vu0_q unk_00;
};

/* `mp_player_settings`. */
struct MpPlayerSettings {
    /* 0x00 */ s32 pal;
    /* 0x04 */ u8 unk_04[0x1];
    /* 0x05 */ u8 flag;
    /* 0x06 */ u8 unk_06[0x2];
    /* 0x08 */ s32 audio_mode;
    /* 0x0C */ s32 group_one_volume;
    /* 0x10 */ s32 effects_volume;
    /* 0x14 */ u8 unk_14[0x90];
    /* 0xA4 */ u8 time[4];
    /* 0xA8 */ u8 unk_A8[0x5];
    /* 0xAD */ u8 widescreen;
    /* 0xAE */ u8 unk_AE[0x8];
    /* 0xB6 */ u8 unk_B6;
    /* 0xB7 */ u8 language;
    /* 0xB8 */ u8 unk_B8[0x6];
};

#endif
