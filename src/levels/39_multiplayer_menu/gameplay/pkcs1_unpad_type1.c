#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050C9E8 */
typedef struct {
    char _p0[0x30];
    u8 *f30;
} Pkcs1BlockView;
typedef struct {
    u8 *f0;
    u32 f4;
} Pkcs1Payload;

/* pkcs1_unpad_type1: Checks and strips PKCS#1 block type 1 padding: 00 01, then FF bytes, then 00. It sets out to the start and length of the data after the padding.
 * Parameters: s the block record (data pointer at +0x30), out receives the data pointer and length, n the block length. Returns 0, or 0x20C when the padding is wrong. */
s32 pkcs1_unpad_type1(Pkcs1BlockView *blk, Pkcs1Payload *out, u32 block_len) {
    u8 *p = blk->f30;
    u32 i;

    if (p[0] != 0 || p[1] != 1) {
        return 0x20C;
    }
    for (i = 2; i < block_len; i++) {
        if (p[i] != 0xFF) {
            break;
        }
    }
    i++;
    if (i > block_len || p[i - 1] != 0) {
        return 0x20C;
    }
    out->f4 = block_len - i;
    out->f0 = blk->f30 + i;
    return 0;
}
/* localdecomp:end func_L39_0050C9E8 */

LINKER_REMNANT("asm/levels", func_L39_0050CA78);

/* localdecomp:start func_L39_0050CA80 */
/* crypto_error_normalise: Maps a detailed library error code onto a small group of codes: the many protocol and parse errors (0x64, 0x65, 0x1F4 and so on) become 5, a few become 10, 7 or 0x10, and any other code is returned unchanged. 0 stays 0.
 * Parameter err is the code. */
s32 crypto_error_normalise(s32 code) {
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 0x64:
    case 0x65:
    case 0x1F4:
    case 0x1F5:
    case 0x1F7:
    case 0x1F8:
    case 0x1FB:
    case 0x3EA:
    case 0x3EF:
    case 0x3F1:
    case 0x3F2:
    case 0x3F3:
    case 0x3F4:
    case 0x4B1:
    case 0x4B2:
    case 0x4B3:
        return 5;
    case 0x101:
    case 0x102:
    case 0x103:
    case 0x104:
        return 5;
    case 0x105:
        return 5;
    case 0x1F9:
    case 0x3F0:
        return 10;
    case 0x100:
        return 0x10;
    case 0x106:
        return 5;
    case 0x107:
        return 7;
    case 0x108:
        return 5;
    case 0x109:
        return 5;
    case 0x10A:
        return 5;
    case 0x10B:
        return 5;
    case 0x10C:
        return 10;
    case 0x3E9:
        return 0x10;
    }
    return code;
}
/* localdecomp:end func_L39_0050CA80 */
