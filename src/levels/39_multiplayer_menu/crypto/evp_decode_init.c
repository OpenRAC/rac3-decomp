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

/* localdecomp:start func_L39_005045A8 */
typedef struct Type1 {
    s32 f0;
    s32 f4;
    char _p8[0x58 - 0x8];
    s32 f58;
    s32 f5C;
} Type1;

/* from rac4-decomp's func_L00_005403B8, renamed */
/* EVP_DecodeInit: Prepares a base64 decoding context: clears the pending count, the line number and the newline flag, and sets the line length to 30 bytes.
 * Parameter arg0 is the context. */
void EVP_DecodeInit(Type1 *ctx) {
    ctx->f5C = 0;
    ctx->f0 = 0;
    ctx->f58 = 0;
    ctx->f4 = 30;
}
/* localdecomp:end func_L39_005045A8 */
