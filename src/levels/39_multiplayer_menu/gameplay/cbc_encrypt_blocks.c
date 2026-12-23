#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5100 */
typedef struct CbcContext { void *pad0; u32 *iv; u32 *buf; u32 bs; } CbcContext;
typedef struct CbcCipherMethods { void *pad0; void *pad4; void (*enc)(void *, u32 *, u32 *); void (*dec)(void *, u32 *, u32 *); } CbcCipherMethods;

/* cbc_encrypt_blocks: CBC-encrypts whole blocks with the cipher object ci. Each 8-byte half-block is loaded little-endian into a word buffer, XORed with the chaining value, run through ci->enc and written back little-endian; the output becomes the new chaining value. A trailing partial block is ignored.
 * Parameters: ctx (chaining value, work buffer, block size), ci (cipher methods), key schedule, out, outlen (bytes written), in, inlen.
 * Returns 0. */
s32 cbc_encrypt_blocks(CbcContext *state, CbcCipherMethods *cipher, void *schedule, u8 *dst, u32 *dst_len, u8 *src, u32 src_len) {
    u32 block_size = state->bs;
    u32 *work = state->buf;
    u32 words = block_size / 4;
    u32 done = 0;
    u32 byte_pos;
    u32 word_pos;
    u32 w;

    while (src_len >= block_size) {
        for (byte_pos = 0, word_pos = 0; byte_pos < block_size; byte_pos += 8, word_pos += 2) {
            work[word_pos] = src[byte_pos] + (src[byte_pos + 1] << 8) + (src[byte_pos + 2] << 16) + (src[byte_pos + 3] << 24);
            work[word_pos + 1] = src[byte_pos + 4] + (src[byte_pos + 5] << 8) + (src[byte_pos + 6] << 16) + (src[byte_pos + 7] << 24);
        }
        for (w = 0; w < words; w++) {
            work[w] ^= state->iv[w];
        }
        cipher->enc(schedule, work, work);
        for (w = 0; w < words; w++) {
            state->iv[w] = work[w];
        }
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
/* localdecomp:end func_L39_004F5100 */

/* localdecomp:start func_L39_004F5320 */
typedef struct S_004F5320 { void *pad0; u32 *iv; u32 *buf; u32 bs; } S_004F5320;
typedef struct S2_004F5320 { void *pad0; void *pad4; void (*enc)(void *, u32 *, u32 *); void (*dec)(void *, u32 *, u32 *); } S2_004F5320;

/* cbc_decrypt_blocks: CBC-decrypts whole blocks with the cipher object ci: loads a block, runs ci->dec, XORs with the chaining value, writes it back, and takes the ciphertext block as the next chaining value. A trailing partial block is ignored.
 * Parameters: as for cbc_encrypt_blocks. Returns 0. */
s32 cbc_decrypt_blocks(S_004F5320 *state, S2_004F5320 *cipher, void *schedule, u8 *dst, u32 *dst_len, u8 *src, u32 src_len) {
    u32 block_size = state->bs;
    u32 *work = state->buf;
    u32 words = block_size / 4;
    u32 done = 0;
    u32 byte_pos;
    u32 word_pos;
    u32 w;

    while (src_len >= block_size) {
        for (byte_pos = 0, word_pos = 0; byte_pos < block_size; byte_pos += 8, word_pos += 2) {
            work[word_pos] = src[byte_pos] + (src[byte_pos + 1] << 8) + (src[byte_pos + 2] << 16) + (src[byte_pos + 3] << 24);
            work[word_pos + 1] = src[byte_pos + 4] + (src[byte_pos + 5] << 8) + (src[byte_pos + 6] << 16) + (src[byte_pos + 7] << 24);
        }
        cipher->dec(schedule, work, work);
        for (w = 0; w < words; w++) {
            work[w] ^= state->iv[w];
        }
        for (w = 0; w < words; w++) {
            state->iv[w] = ((u32 *)src)[w];
        }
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
/* localdecomp:end func_L39_004F5320 */
