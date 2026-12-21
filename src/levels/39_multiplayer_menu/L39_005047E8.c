#include "common.h"

typedef struct S_00504410 {
    u8 pad[0x20];
    u8 *f20;
    void (*f24)(void);
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} S_00504410;

/* localdecomp:start func_L39_005047E8 */
extern u8 D_L39_0046EB18[];

/* OpenSSL's EVP_DecodeBlock */
/* EVP_DecodeBlock: Decodes a base64 string (whole groups of four characters) into bytes, after trimming leading and trailing spaces. The table D_L39_0046EB18 gives each character its 6-bit value or a class code (0xE0 space, 0xF0 newline, 0xF2 end, 0xFF bad).
 * Parameters: t the output, f the input, n its length. Returns the byte count, or -1 on bad input. */
s32 func_L39_005047E8(u8 *t, u8 *f, s32 n) {
    s32 i, ret = 0, a, b, c, d;
    u64 l;

    while ((D_L39_0046EB18[*f & 0x7F] == 0xE0) && (n > 0)) {
        f++;
        n--;
    }
    while ((n > 3) && ((D_L39_0046EB18[f[n - 1] & 0x7F] | 0x13) == 0xF3)) {
        n--;
    }
    if (n % 4 != 0) {
        return -1;
    }
    for (i = 0; i < n; i += 4) {
        a = D_L39_0046EB18[*(f++) & 0x7F];
        b = D_L39_0046EB18[*(f++) & 0x7F];
        c = D_L39_0046EB18[*(f++) & 0x7F];
        d = D_L39_0046EB18[*(f++) & 0x7F];
        if ((a & 0x80) || (b & 0x80) || (c & 0x80) || (d & 0x80)) {
            return -1;
        }
        l = (((u64)a << 18) | ((u64)b << 12) | ((u64)c << 6) | ((u64)d));
        *(t++) = (u8)(l >> 16) & 0xFF;
        *(t++) = (u8)(l >> 8) & 0xFF;
        *(t++) = (u8)(l) & 0xFF;
        ret += 3;
    }
    return ret;
}
/* localdecomp:end func_L39_005047E8 */

/* localdecomp:start func_L39_00504970 */
/* EVP_DecodeFinal: Decodes any characters still pending in the context and returns the bytes.
 * Parameters: arg0 the context, arg1 the output, arg2 receives the byte count. Returns 1, or -1 when the pending data is bad. */
s32 func_L39_00504970(s32 *ctx, s32 out, s32 *outl) {
    s32 r;

    *outl = 0;
    if (*ctx != 0) {
        r = func_L39_005047E8((u8 *)out, (u8 *)(ctx + 2), *ctx);
        if (r < 0) {
            return -1;
        }
        *ctx = 0;
        *outl = r;
        return 1;
    }
    return 1;
}
/* localdecomp:end func_L39_00504970 */

/* localdecomp:start func_L39_005049D8 */
typedef struct {
    char pad0[0x88];
    s32 f88[0x10];
    s32 fC8[0x10];
    char pad108[0x80];
    s32 f188;
} S_005049D8;

extern S_005049D8 *func_L39_004BC8B0();

/* err_set_file_line: Records a source file and line in the current error entry: stores them in the 16-slot rings of the thread error state (files at +0x88, lines at +0xC8) at the slot after the last error (slot 15 when the top is 0).
 * Parameters: a0 the file name, a1 the line. */
void func_L39_005049D8(s32 file, s32 line) {
    S_005049D8 *state = func_L39_004BC8B0();
    s32 slot = state->f188;

    if (slot == 0) {
        slot = 15;
    }
    state->f88[slot] = file;
    state->fC8[state->f188] = line;
}
/* localdecomp:end func_L39_005049D8 */
