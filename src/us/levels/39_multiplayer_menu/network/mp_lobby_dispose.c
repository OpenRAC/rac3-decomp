#include "common.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_L39_006D5508 */
extern s32 net_menu_callbacks_us[];
extern void func_0011D534(s32 *, s32, s32);
extern void func_001975C8(s32);
extern void mp_lobby_release_lists(void *);
extern void func_L39_00619718(void *);

/* Clears a 0x148-byte block at `net_menu_callbacks_us`, calls func_001975C8(0) and `mp_lobby_release_lists` on the
 * object, and also calls func_L39_00619718 when bit 0 of flags is set. */
void mp_lobby_dispose_us(void *object, s32 flags) {
    func_0011D534(net_menu_callbacks_us, 0, 0x148);
    func_001975C8(0);
    mp_lobby_release_lists(object);
    if (flags & 1) {
        func_L39_00619718(object);
    }
}
/* localdecomp:end func_L39_006D5508 */
