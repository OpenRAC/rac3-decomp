#ifndef STRUCTS_AUDIO_TYPES_H
#define STRUCTS_AUDIO_TYPES_H

/* Types that several audio files use. */

#include "version.h"
#include "common.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ u32 handle;
    /* 0x04 */ s16 track;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 state;
    /* 0x0C */ s16 control;
    /* 0x0E */ u8 unk_0E[2];
} MpStreamChannelState;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ s8 unk_03;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad[0x44];
} SoundRecord;

typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0xC];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[0xC];
    /* 0x60 */ s32 unk_60;
} AudioDecInterleavedView;

typedef struct {
    /* 0x00 */ f32 near_distance;
    /* 0x04 */ f32 far_distance;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 volume;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 flags;
    /* 0x19 */ u8 unk_19[7];
} BoxSoundDef;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
} LavaDamageRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 *object;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ vu0_v4 normal;
} LavaStreamCollResult;

typedef struct {
    /* 0x00 */ vu0_v4 force;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 type;
    /* 0x19 */ u8 active;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ s32 reserved1C;
    /* 0x20 */ s32 mask;
    /* 0x24 */ u8 unk_24[0xC];
} LavaStreamDamage;

typedef struct {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 step;
    /* 0x20 */ vu0_v4 normal;
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ s32 hit;
    /* 0x38 */ s32 handle;
    /* 0x3C */ s32 fresh;
} LavaStreamShot;

typedef union {
    u32 w[2];
    u8 b[8];
} MpHiddenStatWords;

typedef struct {
    /* 0x00 */ u32 old;
    /* 0x04 */ s16 track;
    /* 0x06 */ s16 volume;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 slot;
    /* 0x24 */ s32 timer;
} MpStreamChannel;

typedef struct {
    /* 0x00 */ u32 handle;
    /* 0x04 */ s16 track;
    /* 0x06 */ s16 volume;
    /* 0x08 */ s16 flags;
    /* 0x0A */ s16 state;
    /* 0x0C */ u8 pad8[4];
    /* 0x10 */ s16 crossfade;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ s32 poll_interval;
    /* 0x18 */ s32 sample_rate;
} MpTransitionStreamChannel;

typedef struct {
    /* 0x00 */ u8 pad0[0xBC];
    /* 0xBC */ MpTransitionStreamChannel channel[1];
} MpTransitionStreamState;

typedef struct {
    /* 0x000 */ u8 pad[0x3C0];
    /* 0x3C0 */ s32 a[2];
} SoldierVoicePvars;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 sound;
    /* 0x1C */ s32 bank_handle_index;
} SoundDef;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 sound;
    /* 0x1C */ s32 bank_handle_index;
} SoundDefinitionMp;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 w;
} __attribute__((aligned(16))) SoundEmitterBoxUpdateMpView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x9F];
    /* 0xC0 */ u8 unk_C0[0x40];
} SoundOwnerMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x9F];
    /* 0xC0 */ u8 mtx[0x40];
} SoundSourceMobyMp;

typedef struct {
    /* 0x00 */ int offset;
    /* 0x04 */ int size;
} StreamStartFromTableSoundEntry;

typedef struct {
    /* 0x0000 */ char pad[0x7a04 + DISC_TOC_SHIFT];
    /* 0x7A04 */ int base;
    /* 0x7A08 */ StreamStartFromTableSoundEntry entries[1];
} StreamStartFromTableSoundTable;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 read_status;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ s32 lba;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ void (*unk_18)(s32, s32);
    /* 0x1C */ s32 callback;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 track;
    /* 0x28 */ s32 moby;
    /* 0x2C */ s16 state;
    /* 0x2E */ u8 unk_2E[2];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s16 track2;
    /* 0x3E */ s16 sound_index;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ MpStreamChannel ch[4];
} StreamStateUs;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ u8 unk_10[0x70];
} MpSoundSlotPositionEntry;

#endif
