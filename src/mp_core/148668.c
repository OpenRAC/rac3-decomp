#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad_00[0x30];
    s32 max_len;
} StreamCtx;
extern u32 func_00120884(const char *);
extern char *func_001206F4(char *, const char *);

/* localdecomp:start func_00148668 */
s32 func_00148668(StreamCtx *ctx, u32 *buf, s32 word_idx, const char *str) {
    s32 remain;
    s32 len;

    remain = ctx->max_len - word_idx * 4;
    if (str == 0) {
        return 0;
    }
    len = func_00120884(str) + 1;
    if (len < 0) {
        return -0x21F;
    }
    if (len > remain) {
        return -0x21F;
    }
    func_001206F4((char *)&buf[word_idx], str);
    return len;
}
/* localdecomp:end func_00148668 */
