#ifndef STRUCTS_SSL3_TYPES_H
#define STRUCTS_SSL3_TYPES_H

/* Types that several ssl3 files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ u8 *data;
} BufMem;

typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ u8 *data;
} ClientHelloBuffer;

typedef struct {
    /* 0x00 */ u8 pad0[0x64];
    /* 0x64 */ u8 client_random[0x20];
} ClientHelloS3;

typedef struct {
    /* 0x00 */ s32 ssl_version;
    /* 0x04 */ u8 unk_04[0x40];
    /* 0x44 */ u32 session_id_length;
    /* 0x48 */ u8 session_id[0x20];
    /* 0x68 */ u8 unk_68[0x24];
    /* 0x8C */ s32 not_resumable;
} ClientHelloSession;

typedef struct {
    /* 0x000 */ s32 version;
    /* 0x004 */ u8 unk_04[0x24];
    /* 0x028 */ s32 new_session;
    /* 0x02C */ u8 unk_2C[0x4];
    /* 0x030 */ s32 state;
    /* 0x034 */ u8 unk_34[0x8];
    /* 0x03C */ ClientHelloBuffer *init_buf;
    /* 0x040 */ s32 init_num;
    /* 0x044 */ s32 init_off;
    /* 0x048 */ u8 unk_48[0xC];
    /* 0x054 */ ClientHelloS3 *s3;
    /* 0x058 */ u8 unk_58[0x58];
    /* 0x0B0 */ ClientHelloSession *session;
    /* 0x0B4 */ u8 unk_B4[0x58];
    /* 0x10C */ s32 client_version;
} ClientHelloSsl;

#endif
