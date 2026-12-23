#include "common.h"

/* localdecomp:start func_L32_00347C30 */
/* Adds to *value the change in a followed coordinate since last time, and remembers the new
   coordinate in *last. */
void func_L32_00347C30(f32 *value, f32 *last, f32 current) {
    *value += current - *last;
    *last = current;
}
/* localdecomp:end func_L32_00347C30 */
