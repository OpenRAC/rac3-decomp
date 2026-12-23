#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D8E30 (src/levels/39_multiplayer_menu/L39_006D5208.c) */
/* localdecomp:start func_L39_006D62D8 */
typedef struct {
    u8 pad0[0x9D];
    u8 f9D;
} StopRecord;
typedef struct {
    u8 pad0[0x50];
    StopRecord *f50;
} StopLobby;
extern u8 mp_lobby_online_us[];
s32 func_0019B860(void);
void func_0017DF60(void);
void mp_session_disconnect_us(void *);

/* Clears a global byte, calls func_0019B860, runs `mp_session_disconnect_us` on the object's sub-block when
 * its byte at 0x9D is set, calls func_0017DF60 and returns 1. */
s32 mp_lobby_stop_us(StopLobby *arg0) {
    mp_lobby_online_us[0] = 0;
    func_0019B860();
    if (arg0->f50->f9D) {
        mp_session_disconnect_us(arg0->f50);
    }
    func_0017DF60();
    return 1;
}
/* localdecomp:end func_L39_006D62D8 */
