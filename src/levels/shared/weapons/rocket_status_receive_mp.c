#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0054C780 */
typedef struct { u8 pad[108]; u8 b108; } RocketStatusVarsMp;
typedef struct { u8 pad0[32]; u8 b32; u8 pad1[71]; RocketStatusVarsMp *sub; } RocketStatusMobyMp;
extern RocketStatusMobyMp *rocket_by_id_table_mp[][24];
/* Receives a rocket status message (rocket id, status, player index): stores the status on that
   rocket if it is still alive and has none yet. Returns 3, the payload size. */
s32 rocket_status_receive_mp(s32 a0, s32 a1, s32 a2, u8 *payload) {
    RocketStatusMobyMp *rocket = rocket_by_id_table_mp[payload[2]][payload[0]];
    if (rocket != 0 && rocket->b32 != 254 && rocket->b32 != 253) {
        RocketStatusVarsMp *pvars = rocket->sub;
        if (pvars->b108 == 0) pvars->b108 = payload[1];
    }
    return 3;
}
/* localdecomp:end func_L39_0054C780 */
