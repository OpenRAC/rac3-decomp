#ifndef STRUCTS_MP_VOICE_RPC_H
#define STRUCTS_MP_VOICE_RPC_H

#include "common.h"

typedef void *(*VoiceAlloc)(u32);
typedef void (*VoiceFree)(void *);

typedef struct {
    u8 channels;
    u8 bits;
    u16 rate;
    u16 bufferSize;
} VoiceFormat;

typedef struct {
    u8 mode;
    u8 pad;
    VoiceFormat input;
    VoiceFormat output;
} VoiceStreamConfig;

typedef struct {
    s32 words[83];
} VoiceDeviceInfo;

typedef union {
    VoiceStreamConfig config;
    VoiceDeviceInfo info;
    s32 size;
} VoicePayload;

typedef struct {
    s32 result;
    s32 reserved;
    s32 device;
    s32 handle;
    u8 channel;
    u8 level;
    u8 direction;
    u8 pad13[13];
    VoicePayload payload;
} VoiceRpc;

typedef struct {
    u8 header[36];
    void *server;
} VoiceClient;

typedef struct {
    s32 attr;
    s32 option;
    s32 initial;
    s32 max;
    s32 waiting;
    void *name;
} VoiceSema;

typedef struct {
    void *data;
    s32 *out;
    s32 status;
} VoiceEvent;

#endif
