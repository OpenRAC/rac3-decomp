#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_004B6308 */
typedef struct {
    u8 pad0[36];
    s32 f36;
    u8 pad1[200];
} WeaponSequenceRow;

extern u8 hero[];
extern u8 item_weapon_rows[];
extern WeaponSequenceRow weapon_table_florana[];
extern s32 hero_item_in_slot(s32);
extern s32 hero_low_health(void);

/* Returns the sequence the hero should stand in: 1 in disguise, the held weapon's sequence when
   use_weapon is set and a weapon is ready, 74 at low health, 85 when +0x1474 is set, else 0. */
s32 hero_l02_idle_sequence(s32 use_weapon) {
    if (hero[9700] == 3) {
        return 1;
    }
    if (use_weapon != 0 && hero[9707] != 0 && *(s16 *)(hero + 10356) == 0) {
        s32 item = hero_item_in_slot(0);
        return ((WeaponSequenceRow *)(item_weapon_rows[item] * 240 + (u8 *)weapon_table_florana))->f36;
    }
    if (hero_low_health() != 0) {
        return 74;
    }
    if (hero[5236] != 0) {
        return 85;
    }
    return 0;
}
/* localdecomp:end func_L02_004B6308 */
