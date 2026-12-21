#include "common.h"

/* localdecomp:start func_L39_005DBAC8 */
/*
 * Returns the word at +8 of the object arg0. Nothing in src/ calls it directly.
 */
s32 func_L39_005DBAC8(void *obj) {
    return (*(s32 *)((u8 *)obj + 8));
}
/* localdecomp:end func_L39_005DBAC8 */
