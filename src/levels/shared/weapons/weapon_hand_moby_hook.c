#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_hand_moby_hook.h"
#include "structs/hero.h"
#include "structs/weapon.h"

typedef struct {
    u8 pad0[0x1200];
    s32 unk_1200;
    u8 pad1204[0x1228 - 0x1204];
    s32 unk_1228;
    u8 pad122C[0x25C0 - 0x122C];
    s32 body_moby;
} S_4B4898;

/* localdecomp:start func_L02_004B8AE0 */


extern struct Hero hero;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_florana[];
extern void moby_empty_update_19(s32, s32);

/* If the weapon row of the item at hero +0x1228 has byte +1 set and the first item slot has a
   moby, calls ``moby_empty_update_19`` with that moby and the body moby (the shared level-1 version is
   empty). */
void weapon_hand_moby_hook(void) {
    S_4B4898 *ratchet = &hero;
    s32 item = ratchet->unk_1228;
    if (item >= 0 && ((struct WeaponRow *)((u8 *)weapon_table_florana + item_weapon_rows[item] * 240))->level != 0 && ratchet->unk_1200 != 0) {
        moby_empty_update_19(ratchet->unk_1200, ratchet->body_moby);
    }
}
/* localdecomp:end func_L02_004B8AE0 */
