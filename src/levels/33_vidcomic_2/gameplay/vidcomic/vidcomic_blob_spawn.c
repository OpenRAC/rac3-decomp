#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L33_00353800 */
extern u8 *func_003C24B0(s32, s32);
s32 func_L33_00352760(s32, s32, s32);
void func_L33_003532D8(void *);
void func_L33_00352ED0(void *, s32);

extern f32 D_L33_001DDB28[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDB28, 8");

/* Spawns a splitting blob of the given size index (0 large) at pos with a starting velocity, if
   the weight budget allows or force is set; it starts dormant when it has a jump cuboid or is a
   small one with a moby to trigger. Returns it or 0. */
void *func_L33_00353800(void *position, void *velocity, s32 size_index, s32 wake_cuboid, s32 jump_cuboid, s32 trigger_moby_index, s32 force) {
    s32 class_id;
    f32 size;
    u8 *moby;
    u8 *pvars;

    class_id = 0x1761 - size_index;
    if (func_L33_00352760(1, class_id, force) == 0) {
        return 0;
    }
    size = D_L33_001DDB28[size_index];
    moby = func_003C24B0(class_id, 0xD0);
    if (moby == 0) {
        func_L33_00352760(0, class_id, 0);
        return 0;
    }
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)position;
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0x40;
    *(f32 *)(moby + 0x2C) = size * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    func_L33_003532D8(moby);
    pvars = *(u8 **)(moby + 0x68);
    vec_add_ba(pvars + 0x60, pvars + 0x60, velocity);
    *(s32 *)(pvars + 0xAC) = -1;
    *(s32 *)(pvars + 0x98) = trigger_moby_index;
    *(s32 *)(pvars + 0x9C) = jump_cuboid;
    *(s32 *)(pvars + 0xA0) = wake_cuboid;
    *(s32 *)(pvars + 0xA4) = -1;
    *(s32 *)(pvars + 0x70) = 3;
    if (jump_cuboid != -1 || (size_index == 2 && trigger_moby_index != jump_cuboid)) {
        func_L33_00352ED0(moby, 0xF);
    } else {
        func_L33_00352ED0(moby, 5);
    }
    return moby;
}
/* localdecomp:end func_L33_00353800 */
