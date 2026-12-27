#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006D18A8 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    char _p0[0x18];
    s32 status;
    s32 world_id;
} CreateReply;
void net_set_world_id_us(s32);
void net_set_world_reporting_us(s32);

/* Sets an error code in the global menu block from a result value: -0x3CF gives 0x2B, -0x3C7 gives
 * 3, other nonzero gives 0x2A (only if no code is already set); zero calls `net_set_world_id_us` and
 * `net_set_world_reporting_us`(1). Then clears a byte flag. */
void mp_game_create_reply_us(CreateReply *arg) {
    struct MpLobbyContext *g = mp_lobby_context_us;
    s8 *p = g->games;
    s32 k = arg->status;

    if (k != 0) {
        switch (k) {
        case -0x3CF:
            g->error = 0x2B;
            if (g->first_error == 0) {
                g->first_error = 0x2B;
            }
            break;
        case -0x3C7:
            g->error = 3;
            if (g->first_error == 0) {
                g->first_error = 3;
            }
            break;
        default:
            g->error = 0x2A;
            if (g->first_error == 0) {
                g->first_error = 0x2A;
            }
            break;
        }
    } else {
        net_set_world_id_us(arg->world_id);
        net_set_world_reporting_us(1);
    }
    p[1] = 0;
}
/* localdecomp:end func_L39_006D18A8 */
