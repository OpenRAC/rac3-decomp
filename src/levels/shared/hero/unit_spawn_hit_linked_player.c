#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_003D3D80 */
extern u8 *unit_link_player_mobys_mp[16];
extern void damage_queue_add_unpushed(u8 *, u8 *, s32, u8 *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 *unk_70;
} UnitSpawnHitLinkedPlayerVars;


/*
 * After a unit (Ball Bot, Shock Droid or Ranger legs) is created, finds the slot in the 16-entry
 * table `unit_link_player_mobys_mp` whose pVar +0x70 points at the new unit and queues a damage
 * entry for the pair (damage_queue_add_unpushed, flag 0x10000, white colour, 5.0). The exact
 * purpose is not proven: it looks like the lock-on or hit-flash hook for the unit's first frame.
 * @param m the new unit's moby; nothing happens when it is 0.
 * @param cls the unit's class id (0x109A, 0x1A1B or 0x109F); not used by the code.
 */
void unit_spawn_hit_linked_player(u8 *unit, s32 cls) {
    s32 i;
    struct Moby *slot;
    vu0_v4 v;

    if (unit == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        slot = unit_link_player_mobys_mp[i];
        if (slot != 0 && ((UnitSpawnHitLinkedPlayerVars *)slot->pvar)->unk_70 == unit) {
            *(vu0_q *)&v = 0;
            v.x = 1.0f;
            v.y = 1.0f;
            v.z = 1.0f;
            v.w = 1.0f;
            damage_queue_add_unpushed(slot, unit, 0x10000, (u8 *)&v, 5.0f);
            return;
        }
    }
}
/* localdecomp:end func_L40_003D3D80 */
