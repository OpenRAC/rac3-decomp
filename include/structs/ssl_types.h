#ifndef STRUCTS_SSL_TYPES_H
#define STRUCTS_SSL_TYPES_H

/* Types that several ssl files use. */

#include "common.h"

struct SslSessionListNode;

typedef struct SslSessionListNode {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ struct SslSessionListNode *session3;
    /* 0x2C */ struct SslSessionListNode *session;
    /* 0x30 */ u8 pad30[0x94];
    /* 0xC4 */ struct SslSessionListNode *session2;
    /* 0xC8 */ struct SslSessionListNode *next;
} SslSessionListNode;

#endif
