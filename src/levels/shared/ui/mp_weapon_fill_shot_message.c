#include "common.h"

/* localdecomp:start func_L39_00548DB0 */
extern void func_L39_0061C4D0(u8 *, u8 **);
extern u32 func_L39_0061D780(s32);

/* Moby message handler: for message 8, writes the hero's vector at +0x3B0 (the aim) to msg+0x18
   and the guber UID of the hero's target (+0x1078) to msg+8, or -1 without one. Probably fills
   in the data of a shot sent to other players. */
void func_L39_00548DB0(u8 *weapon, u8 *msg) {
    u8 *pvars;
    u8 *hero;
    f32 *aim;
    f32 *out_aim;

    if (msg[3] != 8) {
        return;
    }
    pvars = *(u8 **)(weapon + 104);
    hero = *(u8 **)(pvars + 80);
    if (hero == 0) {
        func_L39_0061C4D0(weapon, (u8 **)(pvars + 80));
        hero = *(u8 **)(*(u8 **)(weapon + 104) + 80);
        if (hero == 0) {
            return;
        }
    }
    aim = (f32 *)(hero + 944);
    out_aim = (f32 *)(msg + 24);
    out_aim[0] = aim[0];
    out_aim[1] = aim[1];
    out_aim[2] = aim[2];
    if (*(s32 *)(hero + 4216) != 0) {
        *(u32 *)(msg + 8) = func_L39_0061D780(*(s32 *)(hero + 4216));
    } else {
        *(u32 *)(msg + 8) = 0xFFFFFFFF;
    }
}
/* localdecomp:end func_L39_00548DB0 */
