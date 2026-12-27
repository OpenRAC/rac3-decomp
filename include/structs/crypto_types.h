#ifndef STRUCTS_CRYPTO_TYPES_H
#define STRUCTS_CRYPTO_TYPES_H

/* Types that several crypto files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 *a;
    /* 0x04 */ u32 b;
} BerContent;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 user;
    /* 0x0C */ BerContent content;
    /* 0x14 */ s32 pos;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 inner_err_name;
} Asn1HandlerArgs;

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 (*handler)(Asn1HandlerArgs *, void *);
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 tag;
    /* 0x10 */ char *name;
} Asn1DecodeItem;

typedef struct {
    /* 0x00 */ unsigned long *unk_00;
    /* 0x04 */ s32 top;
} BigNumTopView;

typedef struct {
    /* 0x00 */ unsigned long *unk_00;
    /* 0x04 */ s32 top;
} BitSet;

typedef struct {
    /* 0x00 */ s32 val;
    /* 0x04 */ s32 width;
    /* 0x08 */ s8 sep;
} CryptoTimeField;

struct CryptoHandleNewCryptoHandle;

typedef struct {
    /* 0x00 */ u8 *p;
    /* 0x04 */ s32 eos;
    /* 0x08 */ s32 error;
    /* 0x0C */ s32 inf;
    /* 0x10 */ s32 tag;
    /* 0x14 */ s32 xclass;
    /* 0x18 */ long slen;
    /* 0x20 */ u8 *max;
    /* 0x24 */ u8 *q;
    /* 0x28 */ u8 **cursor;
    /* 0x2C */ s32 line;
} Asn1ParseContext;

typedef struct {
    /* 0x00 */ unsigned long *d;
    /* 0x04 */ s32 top;
    /* 0x08 */ s32 dmax;
    /* 0x0C */ s32 neg;
    /* 0x10 */ s32 flags;
} Asn1TypeClearBigNum;

typedef struct {
    /* 0x000 */ s32 tos;
    /* 0x004 */ Asn1TypeClearBigNum bn[16];
} BigNumCtx;

typedef struct CryptoHandleNewCryptoHandle {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ s32 *tag;
    /* 0x34 */ struct CryptoHandleNewCryptoHandle *self;
} CryptoHandleNewCryptoHandle;

typedef struct {
    /* 0x00 */ CryptoTimeField f[10];
} CryptoTimeFieldSet;

typedef struct {
    /* 0x000 */ u8 pad[0x1C8];
    /* 0x1C8 */ s32 days[2][13];
} CryptoTimeGlobals;

typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 type;
    /* 0x08 */ u8 *data;
    /* 0x10 */ long flags;
} DesSetKeyAsn1String;

typedef struct {
    /* 0x00 */ u32 *d;
    /* 0x04 */ s32 top;
    /* 0x08 */ s32 dmax;
    /* 0x0C */ s32 neg;
    /* 0x10 */ s32 flags;
} SslBigNum;

#endif
