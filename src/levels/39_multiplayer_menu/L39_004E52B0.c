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
    RC2_INT_4E6030 rotated, x0, x1, x2, x3;
    RC2_INT_4E6030 *schedule;
    unsigned long word;
    schedule = key->data;
    word = block[0];
    x0 = word;
    x1 = word >> 16;
    word = block[1];
    x2 = word;
    x3 = word >> 16;
    x0 += schedule[0];
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[1];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[2];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[3];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[4];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[5];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[6];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[7];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[8];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[9];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[10];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[11];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[12];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[13];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[14];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[15];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[16];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[17];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[18];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[19];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += x2 & x1;
    x3 += ~x2 & x0;
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += schedule[x3 & 0x3f];
    x1 += schedule[x0 & 0x3f];
    x2 += schedule[x1 & 0x3f];
    x3 += schedule[x2 & 0x3f];
    x0 += schedule[20];
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[21];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[22];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[23];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[24];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[25];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[26];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[27];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[28];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[29];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[30];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[31];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[32];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[33];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[34];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[35];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[36];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[37];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[38];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[39];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[40];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[41];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[42];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[43];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += x2 & x1;
    x3 += ~x2 & x0;
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += schedule[x3 & 0x3f];
    x1 += schedule[x0 & 0x3f];
    x2 += schedule[x1 & 0x3f];
    x3 += schedule[x2 & 0x3f];
    x0 += schedule[44];
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[45];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[46];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[47];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[48];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[49];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[50];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[51];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[52];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[53];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[54];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[55];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[56];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[57];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[58];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[59];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += (x2 & x1) + (~x2 & x0);
    x0 += schedule[60];
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    x0 += (x3 & x2) + (~x3 & x1);
    x1 += schedule[61];
    rotated = x0 << 1;
    x0 >>= 15;
    x0 |= rotated;
    x1 += (x0 & x3) + (~x0 & x2);
    x2 += schedule[62];
    rotated = x1 << 2;
    x1 >>= 14;
    x1 |= rotated;
    x2 += (x1 & x0) + (~x1 & x3);
    x3 += schedule[63];
    rotated = x2 << 3;
    x2 >>= 13;
    x2 |= rotated;
    x3 += x2 & x1;
    x3 += ~x2 & x0;
    rotated = x3 << 5;
    x3 >>= 11;
    x3 |= rotated;
    block[0] = x0 | ((unsigned long)x1 << 16);
    block[1] = x2 | ((unsigned long)x3 << 16);
}
/* localdecomp:end func_L39_004E6030 */

/* localdecomp:start func_L39_004E7E58 */
/* RC2_decrypt */
/* rc2_decrypt: Decrypt the two words of block in place using the expanded RC2 key. */
void func_L39_004E7E58(unsigned long *block, RC2_KEY_4E6030 *key) {
    RC2_INT_4E6030 rotated, x0, x1, x2, x3;
    RC2_INT_4E6030 *schedule;
    unsigned long word;
    schedule = key->data;
    word = block[0];
    x0 = word;
    x1 = word >> 16;
    word = block[1];
    x2 = word;
    x3 = word >> 16;
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[63] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[62] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[61] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[60] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[59] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[58] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[57] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[56] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[55] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[54] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[53] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[52] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[51] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[50] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[49] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[48] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[47] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[46] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[45] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[44] - (x3 & x2) - (~x3 & x1);
    x3 -= schedule[x2 & 0x3f];
    x2 -= schedule[x1 & 0x3f];
    x1 -= schedule[x0 & 0x3f];
    x0 -= schedule[x3 & 0x3f];
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[43] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[42] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[41] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[40] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[39] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[38] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[37] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[36] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[35] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[34] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[33] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[32] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[31] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[30] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[29] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[28] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[27] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[26] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[25] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[24] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[23] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[22] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[21] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[20] - (x3 & x2) - (~x3 & x1);
    x3 -= schedule[x2 & 0x3f];
    x2 -= schedule[x1 & 0x3f];
    x1 -= schedule[x0 & 0x3f];
    x0 -= schedule[x3 & 0x3f];
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[19] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[18] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[17] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[16] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[15] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[14] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[13] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[12] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[11] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[10] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[9] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[8] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[7] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[6] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[5] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[4] - (x3 & x2) - (~x3 & x1);
    rotated = x3 << 11;
    x3 >>= 5;
    x3 |= rotated;
    x3 = x3 - schedule[3] - (x2 & x1) - (~x2 & x0);
    rotated = x2 << 13;
    x2 >>= 3;
    x2 |= rotated;
    x2 = x2 - schedule[2] - (x1 & x0) - (~x1 & x3);
    rotated = x1 << 14;
    x1 >>= 2;
    x1 |= rotated;
    x1 = x1 - schedule[1] - (x0 & x3) - (~x0 & x2);
    rotated = x0 << 15;
    x0 >>= 1;
    x0 |= rotated;
    x0 = x0 - schedule[0] - (x3 & x2) - (~x3 & x1);
    block[0] = x0 | ((unsigned long)x1 << 16);
    block[1] = x2 | ((unsigned long)x3 << 16);
}
/* localdecomp:end func_L39_004E7E58 */
