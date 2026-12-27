#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004D2090 */
/* Return x rotated left by n bits. */
static __inline__ u32 rol_004D2090(u32 x, s32 n) {
    return (x << n) | (x >> (32 - n));
}

/* Compress the block in schedule into state, reusing the sixteen schedule slots. */
void dnas_sha1_compress(u32 *schedule, struct DnasSha1CompressRecord *state) {
    u32 a, b, c, d, e, next;
    s32 i, slot;

    /* a to e are the five SHA-1 working variables. */
    a = state->unk_00;
    b = state->unk_04;
    c = state->unk_08;
    d = state->unk_0C;
    e = state->unk_10;
    for (i = 0; i < 20; i++) {
        slot = i & 0xF;
        if (i >= 16) {
            u32 expanded = schedule[(slot + 13) & 0xF] ^ schedule[(slot + 8) & 0xF] ^ schedule[(slot + 2) & 0xF] ^ schedule[slot];
            schedule[slot] = rol_004D2090(expanded, 1);
        }
        next = rol_004D2090(a, 5) + ((b & c) | (~b & d)) + e + schedule[slot] + 0x5A827999;
        e = d;
        d = c;
        c = rol_004D2090(b, 30);
        b = a;
        a = next;
    }
    for (; i < 40; i++) {
        slot = i & 0xF;
        if (i >= 16) {
            u32 expanded = schedule[(slot + 13) & 0xF] ^ schedule[(slot + 8) & 0xF] ^ schedule[(slot + 2) & 0xF] ^ schedule[slot];
            schedule[slot] = rol_004D2090(expanded, 1);
        }
        next = rol_004D2090(a, 5) + (b ^ c ^ d) + e + schedule[slot] + 0x6ED9EBA1;
        e = d;
        d = c;
        c = rol_004D2090(b, 30);
        b = a;
        a = next;
    }
    for (; i < 60; i++) {
        slot = i & 0xF;
        if (i >= 16) {
            u32 expanded = schedule[(slot + 13) & 0xF] ^ schedule[(slot + 8) & 0xF] ^ schedule[(slot + 2) & 0xF] ^ schedule[slot];
            schedule[slot] = rol_004D2090(expanded, 1);
        }
        next = rol_004D2090(a, 5) + ((b & (c | d)) | (c & d)) + e + schedule[slot] + 0x8F1BBCDC;
        e = d;
        d = c;
        c = rol_004D2090(b, 30);
        b = a;
        a = next;
    }
    for (; i < 80; i++) {
        slot = i & 0xF;
        if (i >= 16) {
            u32 expanded = schedule[(slot + 13) & 0xF] ^ schedule[(slot + 8) & 0xF] ^ schedule[(slot + 2) & 0xF] ^ schedule[slot];
            schedule[slot] = rol_004D2090(expanded, 1);
        }
        next = rol_004D2090(a, 5) + (b ^ c ^ d) + e + schedule[slot] + 0xCA62C1D6;
        e = d;
        d = c;
        c = rol_004D2090(b, 30);
        b = a;
        a = next;
    }
    state->unk_00 += a;
    state->unk_04 += b;
    state->unk_08 += c;
    state->unk_0C += d;
    state->unk_10 += e;
}
/* localdecomp:end func_L39_004D2090 */

/* localdecomp:start func_L39_004D2468 */
extern void dnas_sha1_init(unsigned int *p);
extern void dnas_sha1_compress(u32 *w, struct DnasSha1CompressRecord *state);

/* Digest len bytes of data with the DNAS block routine and write 20 bytes to out. */
void dnas_sha1(u8 *data, s32 len, u8 *out) {
    u32 schedule[16];
    u32 state[8];
    u8 block[64];
    s32 bits = len * 8;
    s32 i;
    s32 j;
    s32 k;
    u8 *cursor;
    u8 *padding;

    dnas_sha1_init(state);
    while (len >= 48) {
        if (len < 64) {
            cursor = block;
            for (j = 0; j < len; j++) cursor[j] = data[j];
            cursor[len] = 0x80;
            if (63 - len > 0) {
                padding = cursor + len + 1;
                for (k = 0; k < 63 - len; k++) padding[k] = 0;
            }
        } else {
            cursor = data;
        }
        for (i = 0; i < 16; i++) {
            schedule[i] = (cursor[0] << 24) | (cursor[1] << 16) | (cursor[2] << 8) | cursor[3];
            cursor += 4;
        }
        dnas_sha1_compress(schedule, state);
        len -= 64;
        data += 64;
    }
    if (len > 0) {
        cursor = block;
        for (j = 0; j < len; j++) cursor[j] = data[j];
        cursor[len] = 0x80;
        if (55 - len > 0) {
            padding = cursor + len + 1;
            for (k = 0; k < 55 - len; k++) padding[k] = 0;
        }
        for (i = 0; i < 14; i++) {
            schedule[i] = (cursor[0] << 24) | (cursor[1] << 16) | (cursor[2] << 8) | cursor[3];
            cursor += 4;
        }
    } else {
        schedule[0] = len ? 0 : 0x80000000;
        for (i = 1; i < 14; i++) {
            schedule[i] = 0;
        }
    }
    schedule[15] = bits;
    schedule[14] = 0;
    dnas_sha1_compress(schedule, state);
    for (i = 0; i < 5; i++) {
        out[0] = state[i] >> 24;
        out[1] = state[i] >> 16;
        out[2] = state[i] >> 8;
        out[3] = state[i];
        out += 4;
    }
}
/* localdecomp:end func_L39_004D2468 */
