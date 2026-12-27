#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006D62D8 */
typedef struct {
    u8 pad0[0x9D];
    u8 unk_9D;
} StopRecord;
typedef struct {
    u8 pad0[0x50];
    StopRecord *connection;
} StopLobby;
extern u8 mp_lobby_online_us[];
s32 net_world_shutdown_stub_us(void);
void medius_shutdown_us(void);
void mp_session_disconnect_us(void *);

/* Clears a global byte, calls `net_world_shutdown_stub_us`, runs `mp_session_disconnect_us` on the object's sub-block when
 * its byte at 0x9D is set, calls `medius_shutdown_us` and returns 1. */
s32 mp_lobby_stop_us(StopLobby *arg0) {
    mp_lobby_online_us[0] = 0;
    net_world_shutdown_stub_us();
    if (arg0->connection->unk_9D) {
        mp_session_disconnect_us(arg0->connection);
    }
    medius_shutdown_us();
    return 1;
}
/* localdecomp:end func_L39_006D62D8 */
