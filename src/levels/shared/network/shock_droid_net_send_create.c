#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003F4510 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} ShockDroidSpawnPosition;

extern s32 net_time[];
extern u8 *moby_array;
extern void fill_words(void *, s32, s32);
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header(s32, s32, s32, s32, u8 *);
extern s32 net_next_object_id(s32);
extern s32 net_class_register(s32 id, s32 a1, s32 a2, s32 a3);
extern void shock_droid_net_update();
extern void shock_droid_net_think();
extern u8 *shock_droid_net_create();

/* shock_droid_net_send_create: asks every console to create a Shock Droid (class 0x1A1B) for the spawner moby: queues a create message (UID from net_next_object_id(2), 500 ticks ahead) with the moby index and a 3-word position,
 * registers the class's callbacks (net_class_register), and keeps pVar +0x2AC through a clear of +0x1F0.. (0x10C bytes).
 * @param moby the spawner
 * @param position where the droid appears
 * @return the UID, or -1 without a message buffer */
s32 shock_droid_net_send_create(u8 *moby, ShockDroidSpawnPosition *position) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 saved_team;
    u8 *msg;
    u8 *cursor;
    s32 uid;

    moby[0x20] = 0;
    *(s32 *)(vars + 0x2A4) = 0;
    saved_team = *(s32 *)(vars + 0x2AC);
    fill_words(vars + 0x1F0, 0, 0x10C);
    msg = net_msg_alloc();
    if (msg == 0) {
        return -1;
    }
    uid = net_next_object_id(2);
    cursor = msg + net_msg_header(0, uid, net_time[0] + 500, 0x1A1B, msg);
    *(s32 *)cursor = (moby - moby_array) >> 8;
    cursor += 4;
    *(ShockDroidSpawnPosition *)cursor = *position;
    cursor += 12;
    *(s32 *)msg = cursor - msg;
    *(s32 *)(vars + 0x2A0) = 2;
    net_class_register(0x1A1B, (s32)shock_droid_net_update, (s32)shock_droid_net_think, (s32)shock_droid_net_create);
    *(s32 *)(vars + 0x2AC) = saved_team;
    return uid;
}
/* localdecomp:end func_L40_003F4510 */
