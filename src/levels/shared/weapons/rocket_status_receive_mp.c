#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0054C780 */
typedef struct { u8 pad[108]; u8 b108; } Sub_0054BE68;
typedef struct { u8 pad0[32]; u8 b32; u8 pad1[71]; Sub_0054BE68 *sub; } Obj_0054BE68;
extern Obj_0054BE68 *D_L39_003BDD20[][24];
/* Receives a rocket status message (rocket id, status, player index): stores the status on that
   rocket if it is still alive and has none yet. Returns 3, the payload size. */
s32 func_L39_0054C780(s32 a0, s32 a1, s32 a2, u8 *payload) {
    Obj_0054BE68 *rocket = D_L39_003BDD20[payload[2]][payload[0]];
    if (rocket != 0 && rocket->b32 != 254 && rocket->b32 != 253) {
        Sub_0054BE68 *pvars = rocket->sub;
        if (pvars->b108 == 0) pvars->b108 = payload[1];
    }
    return 3;
}
/* localdecomp:end func_L39_0054C780 */
