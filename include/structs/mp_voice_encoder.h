#ifndef STRUCTS_MP_VOICE_ENCODER_H
#define STRUCTS_MP_VOICE_ENCODER_H

#include "common.h"

typedef struct {
    s32 capacity;
    s32 cursor;
    f32 *data;
} SampleRing;

typedef struct {
    f32 first;
    f32 second;
    f32 factor;
} FilterMemory;

typedef struct {
    f32 period;
    s32 index;
} PeriodState;

typedef struct {
    f32 period;
    s32 index;
    f32 *history;
} PitchHistory;

typedef struct {
    f32 power[4];
    f32 product[4];
    f32 totalPower;
    f32 totalProduct;
    s32 phase;
    s32 offset;
} PhaseState;

typedef struct {
    u8 pad[24];
    f32 scale;
    f32 bias;
    s16 first;
    f32 factor;
    s16 second;
    f32 gain;
    f32 strength;
    f32 period;
} VoicePostFilter;

typedef struct {
    f32 noise;
    f32 threshold;
    f32 framesPerMs;
    s16 pad;
    s16 attack;
    s16 release;
    s8 startup;
    s8 above;
    s8 speech;
    s8 active;
} VoiceGate;

typedef struct {
    f32 *bins;
    f32 mean;
    s16 age;
} VoiceHistogram;

typedef struct {
    void *owner;
    VoiceGate *gate;
    VoiceHistogram *histogram;
    f32 energy;
    f32 confidence;
    s16 gain;
    s16 target;
    u16 sensitivity;
    u16 hold;
    s16 active;
    u8 adjust;
} VoiceActivity;

typedef struct {
    SampleRing *ring;
    FilterMemory *filter;
    f32 confidence;
    s32 pad;
    PeriodState *periodState;
    PitchHistory *history;
    PhaseState *phaseState;
    f32 level;
    s32 enabled;
    s32 lastMode;
    s32 mode;
    f32 energy;
    f32 strength;
    f32 period;
    f32 previousStrength;
    f32 previousPeriod;
    void *context;
    s32 postProcess;
    VoicePostFilter *post;
    VoiceActivity *activity;
    u8 tail[8];
} VoiceEncoder;

typedef struct {
    unsigned long magic;
    unsigned long version;
    unsigned long flags;
    u8 type;
    VoiceEncoder *channel;
    u8 pad[4];
    void *context;
    u8 reserved[8];
    void *work;
    void *scratch;
} VoiceHandle;

typedef struct {
    s16 *samples;
    u16 sampleCount;
    u16 field06;
    u8 *packet;
    u16 capacity;
    u16 used;
    u8 field10;
    u8 pad11;
    u16 field12;
    u8 field14;
    u8 pad15[3];
} VoiceBuffer;

typedef struct {
    u8 pad0[0x38];
    f32 previous;
    f32 gain;
} QuantizerState;

typedef struct {
    u8 *bytes;
    u16 size;
    u16 *read;
    u8 *readBit;
    u16 *write;
    u8 *writeBit;
} BitStream;

typedef struct {
    f32 angle;
    f32 previous;
    f32 frequency;
} SynthPhase;

typedef struct {
    SynthPhase *phase;
    void *allocation;
    f32 *base;
    f32 *work;
    f32 *window;
    f32 *previousLevel;
    f32 *previousPhase;
    f32 *phases;
    f32 *levels;
    s32 pad24;
    f32 gain;
    f32 pitchScale;
    f32 pitchBias;
    f32 stretch;
    s16 offset;
    s16 start;
    f32 rate;
    f32 voicing;
    f32 volume;
    f32 duration;
    f32 position;
    s32 pad50;
    s32 counter;
    s32 pad58;
    s16 first;
    s16 pad5E;
    s16 limit;
    s16 pad62;
    s32 active;
    s32 voice;
    f32 lastPeriod;
    f32 lastStrength;
} VoiceSynth;

typedef struct {
    s32 coarseCount;
    const f32 *coarse;
    const f32 *rotation;
    s32 fineCount;
    const f32 *regular;
    const f32 *special;
    s32 specialCount;
    const s32 *list;
} Codebook;

typedef struct {
    s32 count;
    const f32 *table;
} SimpleBook;

typedef struct {
    unsigned long magic;
    unsigned long version;
    unsigned long flags;
    u8 type;
    VoiceSynth *state;
    u8 pad20[8];
    VoiceBuffer *buffer;
    u8 pad2C[4];
    void *work;
    void *scratch;
} DecoderHandle;

typedef struct {
    char text[13];
} CodecName;

typedef struct {
    u16 type;
    CodecName name;
    u8 pad0F[25];
    unsigned long version;
    unsigned long flags;
    u16 sampleRate;
    u16 sampleBits;
    u16 samples;
    u16 inputChannels;
    u16 outputChannels;
    u8 pad42[6];
    unsigned long bitRate;
    unsigned long field50;
    unsigned long field58;
    long bits;
    u16 frames;
    u16 padding;
} CodecInfo;

#endif
