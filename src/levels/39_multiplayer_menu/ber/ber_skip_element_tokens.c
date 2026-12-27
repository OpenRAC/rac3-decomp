#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050CE50 */
typedef struct BerTokenCursor {
    /* 0x00 */ s32 pos;
} BerTokenCursor;
/*
 * Advances the cursor past one element in an array of 5 word BER tokens: it counts the opening
 * tokens (flag 0x20, kinds 0x30 and 0x31, or tagged constructed ones) and the closing marker 0x103
 * until the nesting depth is back to zero. Parameters: self the cursor (its position is the first
 * field), entries the token array.
 */
void ber_skip_element_tokens(BerTokenCursor *cursor, u32 *entries) {
    s32 depth = 0;
    cursor->pos = 0;
    for (;;) {
        s32 i = cursor->pos;
        u32 flags = entries[i * 5];
        u32 kind;
        cursor->pos = i + 1;
        kind = flags & 0xFFFF75FF;
        if (flags & 0x20) {
            if (kind - 0x30 < 2 || (flags & 0x1400) == 0x1000) depth++;
            else continue;
        } else if (kind == 0x103) {
            depth--;
        }
        if (depth <= 0) break;
    }
}
/* localdecomp:end func_L39_0050CE50 */
