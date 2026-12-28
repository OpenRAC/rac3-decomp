#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x1D];
    u8 active;
    u8 pad1[0x50 - 0x1E];
    u8 *object;
} ConnectedLobby;

/* localdecomp:start func_L39_006DA4C8 */
extern u8 mp_session_connected_flag_us[];

/* When the global state at 0x0024D860 is inactive and enabled is nonzero, sets `mp_session_connected_flag_us` to 1 and
 * updates two flag bytes on its linked object. */
void mp_session_connected_us(s32 enabled) {
    ConnectedLobby *state = *(ConnectedLobby **)BY_VERSION(0x0024D860, 0x253CE0, 0x294060);
    u8 *object = state->object;
    if (state->active == 0 && enabled != 0) {
        mp_session_connected_flag_us[0] = 1;
        object[0x9D] = 1;
        object[0x9B] = 0;
    }
}
/* localdecomp:end func_L39_006DA4C8 */
