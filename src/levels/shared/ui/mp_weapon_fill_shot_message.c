#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00548DB0 */
extern void mp_player_find_by_moby(u8 *, u8 **);
extern u32 moby_guber_uid(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *ratchet;
} MpWeaponFillShotMessagePvars;


typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *ratchet;
} MpWeaponFillShotMessageVars;


/*
 * Moby message handler: for message 8, writes the hero's vector (the aim) to msg+0x18 and the
 * guber UID of the hero's target to msg+8, or -1 without one. Probably fills in the data of a shot
 * sent to other players.
 */
void mp_weapon_fill_shot_message(struct Moby *weapon, struct MpWeaponFillShotMessageMsg *msg) {
    u8 *pvars;
    u8 *ratchet;
    f32 *aim;
    f32 *out_aim;

    if (msg->unk_03 != 8) {
        return;
    }
    pvars = weapon->pvar;
    ratchet = ((MpWeaponFillShotMessagePvars *)pvars)->ratchet;
    if (ratchet == 0) {
        mp_player_find_by_moby(weapon, (u8 **)(pvars + 80));
        ratchet = ((MpWeaponFillShotMessageVars *)weapon->pvar)->ratchet;
        if (ratchet == 0) {
            return;
        }
    }
    aim = (f32 *)(ratchet + 944);
    out_aim = (f32 *)((u8 *)msg + 24);
    out_aim[0] = aim[0];
    out_aim[1] = aim[1];
    out_aim[2] = aim[2];
    if (((struct MpHero *)ratchet)->hand_gun_target != 0) {
        msg->unk_08 = moby_guber_uid(((struct MpHero *)ratchet)->hand_gun_target);
    } else {
        msg->unk_08 = 0xFFFFFFFF;
    }
}
/* localdecomp:end func_L39_00548DB0 */
