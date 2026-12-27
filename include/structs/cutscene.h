#ifndef STRUCTS_CUTSCENE_H
#define STRUCTS_CUTSCENE_H

#include "common.h"
#include "structs/moby.h"
#include "vu0.h"

/* A flat screen that a cutscene shows on up to four mobys, such as a monitor on the ship. */
typedef struct CutsceneScreen {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ f32 rotation[4];
    /* 0x20 */ vu0_v4 *corners;
    /* 0x24 */ f32 uv_scale_x;
    /* 0x28 */ f32 uv_scale_y;
    /* 0x2C */ s32 panel_count;
    /* 0x30 */ s32 has_glint;     /* a bright band moves over it */
    /* 0x34 */ f32 glint_speed;
    /* 0x38 */ f32 glint_position;
    /* 0x3C */ s32 glint_delay;   /* frames until the next one */
    /* 0x40 */ struct Moby *mobys[4];
} CutsceneScreen;

/* A cutscene that runs in the engine. The disc holds it in chunks: one plays while the next is read. */
typedef struct CutscenePlayback {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ f32 hero_place[2];
    /* 0x018 */ f32 hero_ground_z;
    /* 0x01C */ u8 unk_1C[4];
    /* 0x020 */ f32 hero_angles[4];
    /* 0x030 */ s32 slot;             /* its place in the table of cutscenes on the disc */
    /* 0x034 */ s32 frame;            /* since the start */
    /* 0x038 */ s32 chunk_frame;      /* since the start of this chunk; two frames are one key */
    /* 0x03C */ s32 chunk;
    /* 0x040 */ s16 length;           /* in frames */
    /* 0x042 */ u8 unk_42[2];
    /* 0x044 */ s16 actor_count;
    /* 0x046 */ s16 moves_hero;       /* not 0: the hero goes to hero_place when it ends */
    /* 0x048 */ s16 voice_frame;      /* the voice starts here */
    /* 0x04A */ u8 unk_4A[2];
    /* 0x04C */ u8 *subtitles;        /* 0 when they are off or the disc has none */
    /* 0x050 */ CutsceneScreen *screen;
    /* 0x054 */ struct Moby *ship;
    /* 0x058 */ s32 effect_buffer;
    /* 0x05C */ s16 class_count;      /* moby classes that it loaded */
    /* 0x05E */ s16 music_paused;
    /* 0x060 */ s8 finished;
    /* 0x061 */ u8 unk_61[3];
    /* 0x064 */ u8 *camera_keys;
    /* 0x068 */ s32 chunk_data;       /* the unpacked chunk */
    /* 0x06C */ s32 chunk_packed;     /* the next one, as the disc has it */
    /* 0x070 */ s32 scene_fog_red;          /* the fog of the level, put back when the cutscene ends */
    /* 0x074 */ s32 scene_fog_green;
    /* 0x078 */ s32 scene_fog_blue;
    /* 0x07C */ s16 tail_sectors;     /* of the packed chunk */
    /* 0x07E */ s16 head_sectors;
    /* 0x080 */ f32 fog_near;
    /* 0x084 */ f32 fog_far;
    /* 0x088 */ f32 scene_fog_near_intensity;
    /* 0x08C */ f32 scene_fog_far_intensity;
    /* 0x090 */ s32 chunk_sources[68];
    /* 0x1A0 */ struct Moby *actors[16];
} CutscenePlayback;

#endif
