#ifndef STRUCTS_BER_TYPES_H
#define STRUCTS_BER_TYPES_H

/* Types that several ber files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 *data;
    /* 0x04 */ u32 remaining;
} Cursor;

struct Asn1InputStream;

typedef struct Asn1InputStream {
    s32 (**vt)(struct Asn1InputStream *, s32 *, s32 *);
    /* 0x04 */ u8 *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
} Asn1InputStream;

typedef struct {
    /* 0x00 */ unsigned long length;
    /* 0x08 */ s32 content;
    /* 0x0C */ u8 unk_0C[0xA];
    /* 0x16 */ u8 flags;
} BerNodeContent;

typedef struct {
    /* 0x00 */ u8 prefix[12];
    /* 0x0C */ Cursor cursor;
} Input;

#endif
