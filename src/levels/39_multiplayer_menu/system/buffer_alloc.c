#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5880 */
typedef struct CipherBuffer {
    /* 0x00 */ void *buf;
    /* 0x04 */ u32 size;
} CipherBuffer;
extern void *lib_malloc(u32 n);

/*
 * Allocates a buffer of *len bytes (`lib_malloc`), stores pointer and length in out. The middle
 * argument is unused. Returns 0, or 0x10 when the allocation fails.
 */
s32 buffer_alloc(CipherBuffer *out, s32 unused, u8 *length_in) {
    u32 size = *length_in;
    void *ptr = lib_malloc(size);
    out->buf = ptr;
    if (ptr == 0) {
        return 0x10;
    }
    out->size = size;
    return 0;
}
/* localdecomp:end func_L39_004F5880 */

/* localdecomp:start func_L39_004F58D0 */
typedef struct EcbWorkBuffer {
    /* 0x00 */ u32 *buf;
    /* 0x04 */ u32 block_size;
} EcbWorkBuffer;
typedef struct BlockCipherMethods {
    /* 0x00 */ void *pad0;
    /* 0x04 */ void *pad4;
    /* 0x08 */ void (*fn)(void *, u32 *, u32 *);
    /* 0x0C */ void (*dec)(void *, u32 *, u32 *);
} BlockCipherMethods;

/*
 * ECB-encrypts whole blocks with the cipher object ci: each 8-byte half-block is loaded
 * little-endian into a word buffer, passed to ci->enc (offset 8) in place and written back
 * little-endian. A trailing partial block is ignored. Parameters: ctx (work buffer and block
 * size), ci, key schedule, out, outlen (bytes written), in, inlen. Returns 0.
 */
s32 ecb_encrypt_blocks(EcbWorkBuffer *state, BlockCipherMethods *cipher, void *schedule, u8 *dst, u32 *dst_len, u8 *src, u32 src_len) {
    u32 block_size = state->block_size;
    u32 *work = state->buf;
    u32 done = 0;
    u32 byte_pos;
    u32 word_pos;

    while (src_len >= block_size) {
        for (byte_pos = 0, word_pos = 0; byte_pos < block_size; byte_pos += 8, word_pos += 2) {
            work[word_pos] = src[byte_pos] + (src[byte_pos + 1] << 8) + (src[byte_pos + 2] << 16) + (src[byte_pos + 3] << 24);
            work[word_pos + 1] = src[byte_pos + 4] + (src[byte_pos + 5] << 8) + (src[byte_pos + 6] << 16) + (src[byte_pos + 7] << 24);
        }
        cipher->fn(schedule, work, work);
        for (byte_pos = 0, word_pos = 0; byte_pos < block_size; byte_pos += 8, word_pos += 2) {
            dst[byte_pos] = work[word_pos];
            dst[byte_pos + 1] = work[word_pos] >> 8;
            dst[byte_pos + 2] = work[word_pos] >> 16;
            dst[byte_pos + 3] = work[word_pos] >> 24;
            dst[byte_pos + 4] = work[word_pos + 1];
            dst[byte_pos + 5] = work[word_pos + 1] >> 8;
            dst[byte_pos + 6] = work[word_pos + 1] >> 16;
            dst[byte_pos + 7] = work[word_pos + 1] >> 24;
        }
        src_len -= block_size;
        src += block_size;
        dst += block_size;
        done += block_size;
    }
    *dst_len = done;
    return 0;
}
/* localdecomp:end func_L39_004F58D0 */

/* localdecomp:start func_L39_004F5A78 */
typedef struct S2_004F5A78 {
    /* 0x00 */ void *pad0;
    /* 0x04 */ void *pad4;
    /* 0x08 */ void (*enc)(void *, u32 *, u32 *);
    /* 0x0C */ void (*fn)(void *, u32 *, u32 *);
} S2_004F5A78;

/*
 * ECB-decrypts whole blocks: like ecb_encrypt_blocks but through the method at offset 0xC of ci. A
 * trailing partial block is ignored. Returns 0.
 */
s32 ecb_decrypt_blocks(EcbWorkBuffer *state, S2_004F5A78 *cipher, void *schedule, u8 *dst, u32 *dst_len, u8 *src, u32 src_len) {
    u32 block_size = state->block_size;
    u32 *work = state->buf;
    u32 done = 0;
    u32 byte_pos;
    u32 word_pos;

    while (src_len >= block_size) {
        for (byte_pos = 0, word_pos = 0; byte_pos < block_size; byte_pos += 8, word_pos += 2) {
            work[word_pos] = src[byte_pos] + (src[byte_pos + 1] << 8) + (src[byte_pos + 2] << 16) + (src[byte_pos + 3] << 24);
            work[word_pos + 1] = src[byte_pos + 4] + (src[byte_pos + 5] << 8) + (src[byte_pos + 6] << 16) + (src[byte_pos + 7] << 24);
        }
        cipher->fn(schedule, work, work);
        for (byte_pos = 0, word_pos = 0; byte_pos < block_size; byte_pos += 8, word_pos += 2) {
            dst[byte_pos] = work[word_pos];
            dst[byte_pos + 1] = work[word_pos] >> 8;
            dst[byte_pos + 2] = work[word_pos] >> 16;
            dst[byte_pos + 3] = work[word_pos] >> 24;
            dst[byte_pos + 4] = work[word_pos + 1];
            dst[byte_pos + 5] = work[word_pos + 1] >> 8;
            dst[byte_pos + 6] = work[word_pos + 1] >> 16;
            dst[byte_pos + 7] = work[word_pos + 1] >> 24;
        }
        src_len -= block_size;
        src += block_size;
        dst += block_size;
        done += block_size;
    }
    *dst_len = done;
    return 0;
}
/* localdecomp:end func_L39_004F5A78 */
