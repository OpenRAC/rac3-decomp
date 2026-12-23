#include "common.h"

/* localdecomp:start func_L30_0034C9F8 */
extern f32 func_0038DB48(f32 a);
extern f32 func_0038D160(f32 a, f32 b);

/* Returns the angle of a vector in the x-z plane, handling a zero x as straight up or down. */
f32 func_L30_0034C9F8(f32 *vector) {
    if (vector[0] == 0.0f) {
        if (vector[2] > 0.0f) {
            return func_0038DB48(1.5707964f);
        }
        return func_0038DB48(-1.5707964f);
    }
    return func_0038D160(vector[0], vector[2]);
}
/* localdecomp:end func_L30_0034C9F8 */

/* localdecomp:start func_L30_0034CA78 */
extern u8 D_00142731[];
/* Returns the number of set bits in the byte D_00142731. */
s32 func_L30_0034CA78(void) {
    s32 bits = D_00142731[0];
    s32 count = 0;
    while (bits != 0) {
        count += bits % 2;
        bits >>= 1;
    }
    return count;
}
/* localdecomp:end func_L30_0034CA78 */
