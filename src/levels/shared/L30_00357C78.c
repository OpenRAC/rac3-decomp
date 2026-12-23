#include "common.h"

/* declared by functions of L30_00357570.c, which this file was cut from */
extern s32 D_001D545C;

/* localdecomp:start func_L30_00357C78 */
typedef struct {
    f32 rate_first;
    f32 rate_second;
    f32 rate_rest;
} S_00357C78;

extern s32 D_001D545C;
extern u8 D_001D55B0[] __attribute__((section(".sdata")));
extern f32 D_L30_001DDAE8; __asm__(".extern D_L30_001DDAE8, 4");
extern S_00357C78 D_L30_002B1A80[];
extern s32 func_L01_0041A4F0(void);

/* Returns the bolts earned for a number of tokens collected in this level. The rate changes
   after the 100th and 200th token, counting the ones already recorded, and challenge mode
   multiplies it. */
s32 func_L30_00357C78(s32 tokens) {
    s32 level_index = D_001D545C - 30;
    f32 scale;
    s32 previous_tokens;
    s32 tokens_left;
    s32 total;

    if (func_L01_0041A4F0()) {
        scale = (&D_L30_001DDAE8)[level_index];
    } else {
        scale = 1.0f;
    }
    tokens_left = tokens;
    total = 0;
    previous_tokens = D_001D55B0[level_index];
    if (previous_tokens < 100) {
        s32 n = 100 - previous_tokens;
        if (tokens_left < n) {
            n = tokens_left;
        }
        previous_tokens += n;
        tokens_left -= n;
        total = D_L30_002B1A80[level_index].rate_first * n * scale;
        if (tokens_left <= 0) {
            return total;
        }
    }
    if (previous_tokens < 200) {
        s32 n = 200 - previous_tokens;
        if (tokens_left < n) {
            n = tokens_left;
        }
        tokens_left -= n;
        total += (s32)(D_L30_002B1A80[level_index].rate_second * n * scale);
        if (tokens_left <= 0) {
            return total;
        }
    }
    return total + (s32)(D_L30_002B1A80[level_index].rate_rest * tokens_left * scale);
}
/* localdecomp:end func_L30_00357C78 */
