#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00514850 */
extern s32 *word_clear_and_return(s32 *);

/* Clears the word at p and returns p. */
s32 *word_clear_and_return(s32 *p) {
    *p = 0;
    return p;
}
/* localdecomp:end func_L01_00514850 */
