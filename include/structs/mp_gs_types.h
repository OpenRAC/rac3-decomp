#ifndef STRUCTS_MP_GS_TYPES_H
#define STRUCTS_MP_GS_TYPES_H

/* Types that several mp gs files use. */

#include "common.h"

typedef struct {
    unsigned long loops : 15;
    unsigned long endOfPacket : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long usePrimitive : 1;
    unsigned long primitive : 11;
    unsigned long encoding : 2;
    unsigned long registerCount : 4;
    unsigned long firstRegister : 4;
    unsigned long otherRegisters : 60;
} GifTag;

typedef struct {
    /* 0x00 */ u64 pmode;
    /* 0x08 */ u64 smode2;
    /* 0x10 */ u64 dispfb;
    /* 0x18 */ u64 display;
    /* 0x20 */ u64 backgroundColor;
} GsDisplayEnv;

typedef struct {
    /* 0x00 */ s16 interlace;
    /* 0x02 */ s16 outputMode;
    /* 0x04 */ s16 frameMode;
    /* 0x06 */ u16 version;
    /* 0x08 */ int vsyncCallback;
    /* 0x0C */ int handlerId;
} GsParameters;

#endif
