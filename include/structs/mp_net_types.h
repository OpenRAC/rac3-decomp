#ifndef STRUCTS_MP_NET_TYPES_H
#define STRUCTS_MP_NET_TYPES_H

/* Types that several mp net files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s32 remaining;
    /* 0x04 */ s32 wakeups;
    /* 0x08 */ s32 alarm;
    /* 0x0C */ s32 enabled;
} AlarmState;

typedef struct {
    /* 0x00 */ char id[21];
    /* 0x15 */ char key[17];
} KeepAlive;

typedef struct {
    /* 0x00 */ u8 pad0[12];
    /* 0x0C */ u8 command;
    /* 0x0D */ u8 rest[0x68 - 13];
} MatchMessage;

typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ s32 capacity;
} RingRpcClient;

typedef struct {
    /* 0x00 */ u8 bytes[4];
} SourceAddress;

typedef struct {
    /* 0x00 */ s8 firstByte;
    /* 0x01 */ s8 secondByte;
} SourcePort;

typedef struct {
    /* 0x00 */ s32 thread;
    /* 0x04 */ AlarmState alarmState;
} VoiceTimer;

#endif
