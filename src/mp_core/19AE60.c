#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s8 first;
    s8 remaining[21];
} GameOptions __attribute__((aligned(8)));

/* The option symbols name the first signed byte of each aligned block.
 * The menu reads D_00241648 directly in func_L39_0069BA50. */
extern s8 D_00241648;
extern s8 D_00241660;

/* localdecomp:start func_0019AE60 */
void func_0019AE60(void)
{
    GameOptions *active = (GameOptions *)&D_00241648;
    const GameOptions *defaults = (const GameOptions *)&D_00241660;

    *active = *defaults;
}
/* localdecomp:end func_0019AE60 */
