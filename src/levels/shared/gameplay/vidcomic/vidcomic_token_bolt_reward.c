#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* declared by functions of L30_00357570.c, which this file was cut from */
extern s32 level_current;

/* localdecomp:start func_L30_00357C78 */
typedef struct {
    f32 rate_first;
    f32 rate_second;
    f32 rate_rest;
} VidcomicTokenBoltRates;

extern s32 level_current;
extern u8 vidcomic_token_totals[] __attribute__((section(".sdata")));
extern f32 vidcomic_token_challenge_scales; __asm__(".extern D_L30_001DDAE8, 4");
extern VidcomicTokenBoltRates vidcomic_token_bolt_rates[];
extern s32 challenge_mode_active(void);

/* Returns the bolts earned for a number of tokens collected in this level. The rate changes
   after the 100th and 200th token, counting the ones already recorded, and challenge mode
   multiplies it. */
s32 vidcomic_token_bolt_reward(s32 tokens) {
    s32 level_index = level_current - 30;
    f32 scale;
    s32 previous_tokens;
    s32 tokens_left;
    s32 total;

    if (challenge_mode_active()) {
        scale = (&vidcomic_token_challenge_scales)[level_index];
    } else {
        scale = 1.0f;
    }
    tokens_left = tokens;
    total = 0;
    previous_tokens = vidcomic_token_totals[level_index];
    if (previous_tokens < 100) {
        s32 n = 100 - previous_tokens;
        if (tokens_left < n) {
            n = tokens_left;
        }
        previous_tokens += n;
        tokens_left -= n;
        total = vidcomic_token_bolt_rates[level_index].rate_first * n * scale;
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
        total += (s32)(vidcomic_token_bolt_rates[level_index].rate_second * n * scale);
        if (tokens_left <= 0) {
            return total;
        }
    }
    return total + (s32)(vidcomic_token_bolt_rates[level_index].rate_rest * tokens_left * scale);
}
/* localdecomp:end func_L30_00357C78 */
