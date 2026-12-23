#include "common.h"
#include "names/levels/level_39.h"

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
extern u8 base64_decode_table[];

/* EVP_DecodeBlock: decodes base64 text (whole groups of four characters) into bytes, after
   skipping leading spaces and dropping trailing whitespace. The table `base64_decode_table` gives each
   character its 6-bit value or a class code (0xE0 space, 0xF0 newline, 0xF2 end, 0xFF bad).
   Parameters: output, input, length of the input. Returns the number of bytes written (three per
   group), or -1 on bad input. */
s32 EVP_DecodeBlock(u8 *output, u8 *input, s32 length) {
    s32 i, written = 0, value0, value1, value2, value3;
    u64 triple;

    while ((base64_decode_table[*input & 0x7F] == 0xE0) && (length > 0)) {
        input++;
        length--;
    }
    /* OR-ing in 0x13 turns the space, newline and end codes all into 0xF3. */
    while ((length > 3) && ((base64_decode_table[input[length - 1] & 0x7F] | 0x13) == 0xF3)) {
        length--;
    }
    if (length % 4 != 0) {
        return -1;
    }
    for (i = 0; i < length; i += 4) {
        value0 = base64_decode_table[*(input++) & 0x7F];
        value1 = base64_decode_table[*(input++) & 0x7F];
        value2 = base64_decode_table[*(input++) & 0x7F];
        value3 = base64_decode_table[*(input++) & 0x7F];
        if ((value0 & 0x80) || (value1 & 0x80) || (value2 & 0x80) || (value3 & 0x80)) {
            return -1;
        }
        triple = (((u64)value0 << 18) | ((u64)value1 << 12) | ((u64)value2 << 6) | ((u64)value3));
        *(output++) = (u8)(triple >> 16) & 0xFF;
        *(output++) = (u8)(triple >> 8) & 0xFF;
        *(output++) = (u8)(triple) & 0xFF;
        written += 3;
    }
    return written;
}
/* localdecomp:end func_L39_005047E8 */

/* localdecomp:start func_L39_00504970 */
/* EVP_DecodeFinal: Decodes any characters still pending in the context and returns the bytes.
 * Parameters: arg0 the context, arg1 the output, arg2 receives the byte count. Returns 1, or -1 when the pending data is bad. */
s32 EVP_DecodeFinal(s32 *ctx, s32 out, s32 *outl) {
    s32 r;

    *outl = 0;
    if (*ctx != 0) {
        r = EVP_DecodeBlock((u8 *)out, (u8 *)(ctx + 2), *ctx);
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
} ErrState;

extern ErrState *ERR_get_state();

/* err_set_file_line: Records a source file and line in the current error entry: stores them in the 16-slot rings of the thread error state (files at +0x88, lines at +0xC8) at the slot after the last error (slot 15 when the top is 0).
 * Parameters: a0 the file name, a1 the line. */
void err_set_file_line(s32 file, s32 line) {
    ErrState *state = ERR_get_state();
    s32 slot = state->f188;

    if (slot == 0) {
        slot = 15;
    }
    state->f88[slot] = file;
    state->fC8[state->f188] = line;
}
/* localdecomp:end func_L39_005049D8 */
