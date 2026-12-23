#include "common.h"

/* localdecomp:start func_L40_003D3D80 */
typedef int Q_003D3D80 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D3D80;
extern u8 *D_L40_002495D0[16];
extern void func_L01_00446BC8(u8 *, u8 *, s32, u8 *, f32);

/* unit_spawn_hit_linked_player: After a unit (Ball Bot, Shock Droid or Ranger legs) is created, finds the slot in the 16-entry table D_L40_002495D0
 * whose pVar +0x70 points at the new unit and queues a damage entry for the pair (damage_queue_add_unpushed, flag 0x10000, white colour, 5.0).
 * The exact purpose is not proven: it looks like the lock-on or hit-flash hook for the unit's first frame.
 * @param m the new unit's moby; nothing happens when it is 0.
 * @param cls the unit's class id (0x109A, 0x1A1B or 0x109F); not used by the code.
 */
void func_L40_003D3D80(u8 *unit, s32 cls) {
    s32 i;
    u8 *slot;
    V4_003D3D80 v;

    if (unit == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        slot = D_L40_002495D0[i];
        if (slot != 0 && *(u8 **)(*(u8 **)(slot + 0x68) + 0x70) == unit) {
            *(Q_003D3D80 *)&v = 0;
            v.x = 1.0f;
            v.y = 1.0f;
            v.z = 1.0f;
            v.w = 1.0f;
            func_L01_00446BC8(slot, unit, 0x10000, (u8 *)&v, 5.0f);
            return;
        }
    }
}
/* localdecomp:end func_L40_003D3D80 */
