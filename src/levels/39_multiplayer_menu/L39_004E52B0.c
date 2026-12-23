#include "common.h"

/* SSLeay / OpenSSL RC2 (rc2_cbc.c: RC2_cbc_encrypt, then RC2_encrypt and RC2_decrypt with
 * their rounds written out), built with -O0 as retail's $fp frames and stack homes show. */
typedef unsigned short RC2_INT_4E6030;
typedef struct { RC2_INT_4E6030 data[64]; } RC2_KEY_4E6030;

/* localdecomp:start func_L39_004E52B0 */
void func_L39_004E6030(unsigned long *d, RC2_KEY_4E6030 *key);
void func_L39_004E7E58(unsigned long *d, RC2_KEY_4E6030 *key);

#define c2l(c, l) (l = ((unsigned long)(*((c)++))), \
                   l |= ((unsigned long)(*((c)++))) << 8L, \
                   l |= ((unsigned long)(*((c)++))) << 16L, \
                   l |= ((unsigned long)(*((c)++))) << 24L)

#define c2ln(c, l1, l2, n) { \
        c += n; \
        l1 = l2 = 0; \
        switch (n) { \
        case 8: l2 = ((unsigned long)(*(--(c)))) << 24L; \
        case 7: l2 |= ((unsigned long)(*(--(c)))) << 16L; \
        case 6: l2 |= ((unsigned long)(*(--(c)))) << 8L; \
        case 5: l2 |= ((unsigned long)(*(--(c)))); \
        case 4: l1 = ((unsigned long)(*(--(c)))) << 24L; \
        case 3: l1 |= ((unsigned long)(*(--(c)))) << 16L; \
        case 2: l1 |= ((unsigned long)(*(--(c)))) << 8L; \
        case 1: l1 |= ((unsigned long)(*(--(c)))); \
        } \
    }

#define l2c(l, c) (*((c)++) = (unsigned char)(((l)) & 0xff), \
                   *((c)++) = (unsigned char)(((l) >> 8L) & 0xff), \
                   *((c)++) = (unsigned char)(((l) >> 16L) & 0xff), \
                   *((c)++) = (unsigned char)(((l) >> 24L) & 0xff))

#define l2cn(l1, l2, c, n) { \
        c += n; \
        switch (n) { \
        case 8: *(--(c)) = (unsigned char)(((l2) >> 24L) & 0xff); \
        case 7: *(--(c)) = (unsigned char)(((l2) >> 16L) & 0xff); \
        case 6: *(--(c)) = (unsigned char)(((l2) >> 8L) & 0xff); \
        case 5: *(--(c)) = (unsigned char)(((l2)) & 0xff); \
        case 4: *(--(c)) = (unsigned char)(((l1) >> 24L) & 0xff); \
        case 3: *(--(c)) = (unsigned char)(((l1) >> 16L) & 0xff); \
        case 2: *(--(c)) = (unsigned char)(((l1) >> 8L) & 0xff); \
        case 1: *(--(c)) = (unsigned char)(((l1)) & 0xff); \
        } \
    }

/* rc2_cbc_encrypt: Process length bytes from in to out under schedule and update iv. The encrypt
 * flag selects the CBC direction. */
void func_L39_004E52B0(const unsigned char *in, unsigned char *out, long length,
                       RC2_KEY_4E6030 *schedule, unsigned char *iv, int encrypt) {
    register unsigned long input_lo, input_hi;
    register unsigned long output_lo, output_hi, chain_lo, chain_hi;
    register long remaining = length;
    unsigned long block[2];

    if (encrypt) {
        c2l(iv, output_lo);
        c2l(iv, output_hi);
        iv -= 8;
        for (remaining -= 8; remaining >= 0; remaining -= 8) {
            c2l(in, input_lo);
            c2l(in, input_hi);
            input_lo ^= output_lo;
            input_hi ^= output_hi;
            block[0] = input_lo;
            block[1] = input_hi;
            func_L39_004E6030(block, schedule);
            output_lo = block[0];
            l2c(output_lo, out);
            output_hi = block[1];
            l2c(output_hi, out);
        }
        if (remaining != -8) {
            c2ln(in, input_lo, input_hi, remaining + 8);
            input_lo ^= output_lo;
            input_hi ^= output_hi;
            block[0] = input_lo;
            block[1] = input_hi;
            func_L39_004E6030(block, schedule);
            output_lo = block[0];
            l2c(output_lo, out);
            output_hi = block[1];
            l2c(output_hi, out);
        }
        l2c(output_lo, iv);
        l2c(output_hi, iv);
    } else {
        c2l(iv, chain_lo);
        c2l(iv, chain_hi);
        iv -= 8;
        for (remaining -= 8; remaining >= 0; remaining -= 8) {
            c2l(in, input_lo);
            block[0] = input_lo;
            c2l(in, input_hi);
            block[1] = input_hi;
            func_L39_004E7E58(block, schedule);
            output_lo = block[0] ^ chain_lo;
            output_hi = block[1] ^ chain_hi;
            l2c(output_lo, out);
            l2c(output_hi, out);
            chain_lo = input_lo;
            chain_hi = input_hi;
        }
        if (remaining != -8) {
            c2l(in, input_lo);
            block[0] = input_lo;
            c2l(in, input_hi);
            block[1] = input_hi;
            func_L39_004E7E58(block, schedule);
            output_lo = block[0] ^ chain_lo;
            output_hi = block[1] ^ chain_hi;
            l2cn(output_lo, output_hi, out, remaining + 8);
            chain_lo = input_lo;
            chain_hi = input_hi;
        }
        l2c(chain_lo, iv);
        l2c(chain_hi, iv);
    }
    input_lo = input_hi = output_lo = output_hi = chain_lo = chain_hi = 0;
    block[0] = block[1] = 0;
}
/* localdecomp:end func_L39_004E52B0 */

/* localdecomp:start func_L39_004E6030 */
/* RC2_encrypt */
/* rc2_encrypt: Encrypt the two words of block in place using the expanded RC2 key. */
void func_L39_004E6030(unsigned long *block, RC2_KEY_4E6030 *key) {
    RC2_INT_4E6030 rotated, word0, word1, word2, word3;
    RC2_INT_4E6030 *schedule;
    unsigned long input_word;
    schedule = key->data;
    input_word = block[0];
    word0 = input_word;
    word1 = input_word >> 16;
    input_word = block[1];
    word2 = input_word;
    word3 = input_word >> 16;
    word0 += schedule[0];
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[1];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[2];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[3];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[4];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[5];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[6];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[7];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[8];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[9];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[10];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[11];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[12];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[13];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[14];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[15];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[16];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[17];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[18];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[19];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += word2 & word1;
    word3 += ~word2 & word0;
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += schedule[word3 & 0x3f];
    word1 += schedule[word0 & 0x3f];
    word2 += schedule[word1 & 0x3f];
    word3 += schedule[word2 & 0x3f];
    word0 += schedule[20];
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[21];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[22];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[23];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[24];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[25];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[26];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[27];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[28];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[29];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[30];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[31];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[32];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[33];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[34];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[35];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[36];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[37];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[38];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[39];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[40];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[41];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[42];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[43];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += word2 & word1;
    word3 += ~word2 & word0;
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += schedule[word3 & 0x3f];
    word1 += schedule[word0 & 0x3f];
    word2 += schedule[word1 & 0x3f];
    word3 += schedule[word2 & 0x3f];
    word0 += schedule[44];
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[45];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[46];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[47];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[48];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[49];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[50];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[51];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[52];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[53];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[54];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[55];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[56];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[57];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[58];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[59];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += (word2 & word1) + (~word2 & word0);
    word0 += schedule[60];
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    word0 += (word3 & word2) + (~word3 & word1);
    word1 += schedule[61];
    rotated = word0 << 1;
    word0 >>= 15;
    word0 |= rotated;
    word1 += (word0 & word3) + (~word0 & word2);
    word2 += schedule[62];
    rotated = word1 << 2;
    word1 >>= 14;
    word1 |= rotated;
    word2 += (word1 & word0) + (~word1 & word3);
    word3 += schedule[63];
    rotated = word2 << 3;
    word2 >>= 13;
    word2 |= rotated;
    word3 += word2 & word1;
    word3 += ~word2 & word0;
    rotated = word3 << 5;
    word3 >>= 11;
    word3 |= rotated;
    block[0] = word0 | ((unsigned long)word1 << 16);
    block[1] = word2 | ((unsigned long)word3 << 16);
}
/* localdecomp:end func_L39_004E6030 */

/* localdecomp:start func_L39_004E7E58 */
/* RC2_decrypt */
/* rc2_decrypt: Decrypt the two words of block in place using the expanded RC2 key. */
void func_L39_004E7E58(unsigned long *block, RC2_KEY_4E6030 *key) {
    RC2_INT_4E6030 rotated, word0, word1, word2, word3;
    RC2_INT_4E6030 *schedule;
    unsigned long input_word;
    schedule = key->data;
    input_word = block[0];
    word0 = input_word;
    word1 = input_word >> 16;
    input_word = block[1];
    word2 = input_word;
    word3 = input_word >> 16;
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[63] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[62] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[61] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[60] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[59] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[58] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[57] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[56] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[55] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[54] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[53] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[52] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[51] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[50] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[49] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[48] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[47] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[46] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[45] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[44] - (word3 & word2) - (~word3 & word1);
    word3 -= schedule[word2 & 0x3f];
    word2 -= schedule[word1 & 0x3f];
    word1 -= schedule[word0 & 0x3f];
    word0 -= schedule[word3 & 0x3f];
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[43] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[42] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[41] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[40] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[39] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[38] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[37] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[36] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[35] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[34] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[33] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[32] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[31] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[30] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[29] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[28] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[27] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[26] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[25] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[24] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[23] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[22] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[21] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[20] - (word3 & word2) - (~word3 & word1);
    word3 -= schedule[word2 & 0x3f];
    word2 -= schedule[word1 & 0x3f];
    word1 -= schedule[word0 & 0x3f];
    word0 -= schedule[word3 & 0x3f];
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[19] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[18] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[17] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[16] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[15] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[14] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[13] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[12] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[11] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[10] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[9] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[8] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[7] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[6] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[5] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[4] - (word3 & word2) - (~word3 & word1);
    rotated = word3 << 11;
    word3 >>= 5;
    word3 |= rotated;
    word3 = word3 - schedule[3] - (word2 & word1) - (~word2 & word0);
    rotated = word2 << 13;
    word2 >>= 3;
    word2 |= rotated;
    word2 = word2 - schedule[2] - (word1 & word0) - (~word1 & word3);
    rotated = word1 << 14;
    word1 >>= 2;
    word1 |= rotated;
    word1 = word1 - schedule[1] - (word0 & word3) - (~word0 & word2);
    rotated = word0 << 15;
    word0 >>= 1;
    word0 |= rotated;
    word0 = word0 - schedule[0] - (word3 & word2) - (~word3 & word1);
    block[0] = word0 | ((unsigned long)word1 << 16);
    block[1] = word2 | ((unsigned long)word3 << 16);
}
/* localdecomp:end func_L39_004E7E58 */
