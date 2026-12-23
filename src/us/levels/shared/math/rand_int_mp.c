#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005B24C8 */
extern s32 func_0019D650(void);

/* Returns a random integer between minimum and maximum inclusive, using func_0019D650 modulo the
 * range size. */
s32 rand_int_mp_us(s32 minimum, s32 maximum) {
    return (func_0019D650() % ((maximum - minimum) + 1)) + minimum;
}
/* localdecomp:end func_L39_005B24C8 */
