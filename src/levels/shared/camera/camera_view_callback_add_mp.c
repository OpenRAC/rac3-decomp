#include "common.h"

/* localdecomp:start func_L39_00578D30 */
extern s32 D_L39_0024B840[2];
extern void (*D_L39_002577D0[][16])(s32);

/* Adds a callback to one of the two per-index callback queues, unless it is already there or the
   queue holds 16. */
void func_L39_00578D30(s32 queue, void (*fn)(s32)) {
    s32 i;
    if (D_L39_0024B840[queue] < 16) {
        for (i = 0; i < D_L39_0024B840[queue]; i++) {
            if (fn == D_L39_002577D0[queue][i]) return;
        }
        {
            s32 count = D_L39_0024B840[queue];
            D_L39_0024B840[queue] = count + 1;
            D_L39_002577D0[queue][count] = fn;
        }
    }
}
/* localdecomp:end func_L39_00578D30 */

/* localdecomp:start func_L39_00578DB8 */
extern s32 D_L39_0024B840[2];
extern void (*D_L39_002577D0[][16])(s32);
/* from rac4-decomp's func_0043A470 */
void func_L39_00578DB8(s32 queue) {
    s32 i;
    for (i = 0; i < D_L39_0024B840[queue]; i++) D_L39_002577D0[queue][i](queue);
    D_L39_0024B840[queue] = 0;
}
/* localdecomp:end func_L39_00578DB8 */
