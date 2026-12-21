#ifndef STRUCTS_MP_MPEG_OUTPUT_H
#define STRUCTS_MP_MPEG_OUTPUT_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/mpeg/output.c. */

typedef struct {
    u8 pad0[4];
    int width;
    int height;
    int columns;
    int rows;
    u8 pad14[4];
    long pts;
    long dts;
    int valid;
    int codingType;
    int structure;
    int progressiveSequence;
    int progressiveFrame;
    int topFirst;
    int repeatFirst;
    int displayX0;
    int displayX1;
    int displayX2;
    int displayY0;
    int displayY1;
    int displayY2;
    int widthPixels;
    int heightPixels;
} MpegPicture;

typedef struct {
    long presentationTime;
    long decodeTime;
    long flags;
} MpegTime;

typedef struct {
    u8 pad0[0x10];
    MpegTime ts[2];
} MpegOutput;

typedef struct {
    u8 pad0[8];
    int outputState;
    u8 padC[0x8C - 0xC];
    int inferTime;
    long frameDuration;
    int lastPts;
    int roundingCount;
    long durationFields;
    u8 padA8[0xC0 - 0xA8];
    int firstOutput;
    int convert;
    int offsetX0;
    int offsetX1;
    int offsetX2;
    int offsetY0;
    int offsetY1;
    u8 padDC[0xE0 - 0xDC];
    int displayWidth;
    int displayHeight;
    u8 padE8[0xF0 - 0xE8];
    int outputWidth;
    int outputHeight;
    int capacity;
    u8 padFC[0x100 - 0xFC];
    long pendingPts;
    int timestampState;
    u8 pad10C[0x128 - 0x10C];
    int pictureIndex;
    u8 pad12C[0x184 - 0x12C];
    int pictureStructure;
    u8 pad188[0x834 - 0x188];
    int outputReady;
    u8 pad838[0x868 - 0x838];
    MpegOutput *handle;
} MpegOutputState;

typedef struct {
    u8 pad0[4];
    int pendingCount;
    int outputState;
    u8 padC[0xC0 - 0xC];
    int firstOutput;
    u8 padC4[0x128 - 0xC4];
    int pictureIndex;
    u8 pad12C[0x130 - 0x12C];
    int secondField;
    u8 pad134[0x184 - 0x134];
    int pictureStructure;
    u8 pad188[0x1CC - 0x188];
    int futureFrame;
    u8 pad1D0[0x1DC - 0x1D0];
    MpegPicture *futureTop;
    u8 pad1E0[0x1EC - 0x1E0];
    MpegPicture *futureBottom;
} MpegDecoder;

#endif
