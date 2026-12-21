#include "common.h"

/* localdecomp:start func_L40_003F4510 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} S_003F4510;

extern s32 D_001A5DF8[];
extern u8 *D_L40_0024845C;
extern void func_0038CB78(void *, s32, s32);
extern u8 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, s32, s32, s32, u8 *);
extern s32 func_00197498(s32);
extern s32 func_L40_0053D8C8(s32 id, s32 a1, s32 a2, s32 a3);
extern void func_L40_003F47B0();
extern void func_L40_003F3C60();
extern u8 *func_L40_003F4638();

/* shock_droid_net_send_create: asks every console to create a Shock Droid (class 0x1A1B) for the spawner moby: queues a create message (UID from net_next_object_id(2), 500 ticks ahead) with the moby index and a 3-word position,
 * registers the class's callbacks (net_class_register), and keeps pVar +0x2AC through a clear of +0x1F0.. (0x10C bytes).
 * @param moby the spawner
 * @param position where the droid appears
 * @return the UID, or -1 without a message buffer */
s32 func_L40_003F4510(u8 *moby, S_003F4510 *position) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 saved_team;
    u8 *msg;
    u8 *cursor;
    s32 uid;

    moby[0x20] = 0;
    *(s32 *)(vars + 0x2A4) = 0;
    saved_team = *(s32 *)(vars + 0x2AC);
    func_0038CB78(vars + 0x1F0, 0, 0x10C);
    msg = func_L39_0066C2B8();
    if (msg == 0) {
        return -1;
    }
    uid = func_00197498(2);
    cursor = msg + func_L39_0066C280(0, uid, D_001A5DF8[0] + 500, 0x1A1B, msg);
    *(s32 *)cursor = (moby - D_L40_0024845C) >> 8;
    cursor += 4;
    *(S_003F4510 *)cursor = *position;
    cursor += 12;
    *(s32 *)msg = cursor - msg;
    *(s32 *)(vars + 0x2A0) = 2;
    func_L40_0053D8C8(0x1A1B, (s32)func_L40_003F47B0, (s32)func_L40_003F3C60, (s32)func_L40_003F4638);
    *(s32 *)(vars + 0x2AC) = saved_team;
    return uid;
}
/* localdecomp:end func_L40_003F4510 */
