#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00548DB0 */
extern void mp_player_find_by_moby(u8 *, u8 **);
extern u32 moby_guber_uid(s32);

/* Moby message handler: for message 8, writes the hero's vector at +0x3B0 (the aim) to msg+0x18
   and the guber UID of the hero's target (+0x1078) to msg+8, or -1 without one. Probably fills
   in the data of a shot sent to other players. */
void mp_weapon_fill_shot_message(u8 *weapon, u8 *msg) {
    u8 *pvars;
    u8 *ratchet;
    f32 *aim;
    f32 *out_aim;

    if (msg[3] != 8) {
        return;
    }
    pvars = *(u8 **)(weapon + 104);
    ratchet = *(u8 **)(pvars + 80);
    if (ratchet == 0) {
        mp_player_find_by_moby(weapon, (u8 **)(pvars + 80));
        ratchet = *(u8 **)(*(u8 **)(weapon + 104) + 80);
        if (ratchet == 0) {
            return;
        }
    }
    aim = (f32 *)(ratchet + 944);
    out_aim = (f32 *)(msg + 24);
    out_aim[0] = aim[0];
    out_aim[1] = aim[1];
    out_aim[2] = aim[2];
    if (*(s32 *)(ratchet + 4216) != 0) {
        *(u32 *)(msg + 8) = moby_guber_uid(*(s32 *)(ratchet + 4216));
    } else {
        *(u32 *)(msg + 8) = 0xFFFFFFFF;
    }
}
/* localdecomp:end func_L39_00548DB0 */
