#include "common.h"

/* localdecomp:start func_L18_00354D88 */
extern s32 D_001A65C0[];
/* Returns 0 when the given moby is the one the hero is riding, otherwise 3. */
s32 func_L18_00354D88(s32 moby) {
    return (D_001A65C0[0] == moby) ? 0 : 3;
}
/* localdecomp:end func_L18_00354D88 */
