#ifndef STRUCTS_MC_TYPES_H
#define STRUCTS_MC_TYPES_H

/* Types that several mc files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 b[8];
} CdClock;

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ s32 serve;
} CdScmdClientView;

typedef struct {
    /* 0x00 */ u64 pmode;
    /* 0x08 */ u64 smode2;
    /* 0x10 */ u64 dispfb;
    /* 0x18 */ u64 display;
    /* 0x20 */ u64 bgcolor;
} GsDispEnv;

typedef struct {
    u64 ATE : 1;
    u64 pad : 63;
} GsFlagRegister;

typedef struct {
    /* 0x00 */ u64 frame1;
    /* 0x08 */ u64 frame1addr;
    /* 0x10 */ u64 zbuf1;
    /* 0x18 */ u64 zbuf1addr;
    /* 0x20 */ u64 xyoffset1;
    /* 0x28 */ u64 xyoffset1addr;
    /* 0x30 */ u64 scissor1;
    /* 0x38 */ u64 scissor1addr;
    /* 0x40 */ GsFlagRegister prmodecont;
    /* 0x50 */ u64 prmodecontaddr;
    /* 0x58 */ GsFlagRegister colclamp;
    /* 0x68 */ u64 colclampaddr;
    /* 0x70 */ GsFlagRegister dthe;
    /* 0x80 */ u64 dtheaddr;
    /* 0x88 */ u64 test1;
    /* 0x90 */ u64 test1addr;
} GsDrawEnv;

typedef struct {
    /* 0x00 */ s16 inter;
    /* 0x02 */ s16 omode;
    /* 0x04 */ s16 ffmode;
    /* 0x06 */ u16 version;
    /* 0x08 */ int vsc;
    /* 0x0C */ int vscid;
} GsGParam;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
} GsGParamHead;

typedef struct {
    /* 0x00 */ int count;
    /* 0x04 */ int max_count;
    /* 0x08 */ int init_count;
    /* 0x0C */ int wait_threads;
    /* 0x10 */ u32 attr;
    /* 0x14 */ u32 option;
} McSemaphoreParams;

#endif
