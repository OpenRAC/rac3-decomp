#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003F4510 (src/levels/shared/L40_003F4510.c) */
/* localdecomp:start func_L40_003F4050 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} ShockDroidSpawnPosition;

extern s32 net_time_us[];
extern u8 *moby_array_base_us;
extern void func_00388440(void *, s32, s32);
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, s32, s32, s32, u8 *);
extern s32 func_00197588(s32);
extern s32 net_class_register(s32 id, s32 a1, s32 a2, s32 a3);
extern void shock_droid_net_update_us();
extern void shock_droid_net_think_us();
extern void shock_droid_net_create();

/* Resets a moby's multiplayer state, clears its vars, builds a network message (0x1A1B) with the
 * moby's index and the 12 bytes from a1, registers its handlers and returns the new id (or -1 if no
 * message buffer). */
s32 shock_droid_net_send_create(u8 *m, ShockDroidSpawnPosition *a1) {
    u8 *v = *(u8 **)(m + 0x68);
    s32 saved;
    u8 *msg;
    u8 *p;
    s32 uid;

    m[0x20] = 0;
    *(s32 *)(v + 0x2A4) = 0;
    saved = *(s32 *)(v + 0x2AC);
    func_00388440(v + 0x1F0, 0, 0x10C);
    msg = net_msg_alloc();
    if (msg == 0) {
        return -1;
    }
    uid = func_00197588(2);
    p = msg + net_msg_header_us(0, uid, net_time_us[0] + 500, 0x1A1B, msg);
    *(s32 *)p = (m - moby_array_base_us) >> 8;
    p += 4;
    *(ShockDroidSpawnPosition *)p = *a1;
    p += 12;
    *(s32 *)msg = p - msg;
    *(s32 *)(v + 0x2A0) = 2;
    net_class_register(0x1A1B, (s32)shock_droid_net_update_us, (s32)shock_droid_net_think_us, (s32)shock_droid_net_create);
    *(s32 *)(v + 0x2AC) = saved;
    return uid;
}
/* localdecomp:end func_L40_003F4050 */
