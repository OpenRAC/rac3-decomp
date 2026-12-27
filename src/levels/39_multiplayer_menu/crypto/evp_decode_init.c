#include "common.h"
#include "names/levels/level_39.h"


/* localdecomp:start func_L39_005045A8 */
typedef struct Type1 {
    s32 unk_00;
    s32 unk_04;
    char _p8[0x58 - 0x8];
    s32 unk_58;
    s32 unk_5C;
} Type1;

/* from rac4-decomp's func_L00_005403B8, renamed */
/*
 * Prepares a base64 decoding context: clears the pending count, the line number and the newline
 * flag, and sets the line length to 30 bytes. Parameter arg0 is the context.
 */
void EVP_DecodeInit(Type1 *ctx) {
    ctx->unk_5C = 0;
    ctx->unk_00 = 0;
    ctx->unk_58 = 0;
    ctx->unk_04 = 30;
}
/* localdecomp:end func_L39_005045A8 */
