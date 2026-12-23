#include "common.h"

/* localdecomp:start func_L05_003DB758 */
typedef struct { u8 p0[0x31]; u8 b31; u8 p32[0x36]; void *w68; } M_3D9760;
extern s32 func_0038CAD0(void *);
extern void func_L05_003DB5C0(M_3D9760 *);

/* Update for a particle emitter: ticks the timer at the start of its pvars and, once it has run
   out and the byte at +0x31 is set (probably when drawn), emits two bursts in random directions
   of particles, which restarts the timer. */
void func_L05_003DB758(M_3D9760 *moby) {
    if (func_0038CAD0(moby->w68) && moby->b31) {
        func_L05_003DB5C0(moby);
    }
}
/* localdecomp:end func_L05_003DB758 */
