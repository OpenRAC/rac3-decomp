#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BCDE0.c, which this file was cut from */
typedef struct LhashRetrieveView {
    u8 _00[0x88];
    long f88;
    long f90;
    u8 _98[8];
    s32 fA0;
} LhashRetrieveView;
extern s32 **lh_find_slot(LhashRetrieveView *, s32, s32 *);

/* localdecomp:start func_L39_004BD4E0 */
extern s32 crypto_normalize_id(s32);
extern s32 (*dnas_exit_operations[])(s32, s32, s32, s32, s32);

/* dnas_block_exit: Apply the exit operations for the range from start to end, respecting the
 * offsets relative to base. Return zero. */
s32 dnas_block_exit(s32 start, s32 end, s32 base, s32 selector, s32 count, s32 offsets)
{
    s32 steps;
    s32 step_count;
    s32 i;

    steps = crypto_normalize_id(selector);
    step_count = (u32)steps >> 28;
    for (i = 0; i < step_count; i++) {
        dnas_exit_operations[(steps >> (i * 4)) & 0xF](start, end, base, count, offsets);
    }
    return 0;
}
/* localdecomp:end func_L39_004BD4E0 */
