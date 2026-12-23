#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "vu0.h"

/* localdecomp:start func_L33_00353800 */
extern u8 *moby_spawn(s32, s32);
s32 vidcomic_blob_budget_change(s32, s32, s32);
void vidcomic_blob_init(void *);
void vidcomic_blob_set_state(void *, s32);

extern f32 vidcomic_blob_size_scale[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDB28, 8");

/* Spawns a splitting blob of the given size index (0 large) at pos with a starting velocity, if
   the weight budget allows or force is set; it starts dormant when it has a jump cuboid or is a
   small one with a moby to trigger. Returns it or 0. */
void *vidcomic_blob_spawn(void *position, void *velocity, s32 size_index, s32 wake_cuboid, s32 jump_cuboid, s32 trigger_moby_index, s32 force) {
    s32 class_id;
    f32 size;
    u8 *moby;
    u8 *pvars;

    class_id = 0x1761 - size_index;
    if (vidcomic_blob_budget_change(1, class_id, force) == 0) {
        return 0;
    }
    size = vidcomic_blob_size_scale[size_index];
    moby = moby_spawn(class_id, 0xD0);
    if (moby == 0) {
        vidcomic_blob_budget_change(0, class_id, 0);
        return 0;
    }
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)position;
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0x40;
    *(f32 *)(moby + 0x2C) = size * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    vidcomic_blob_init(moby);
    pvars = *(u8 **)(moby + 0x68);
    vec_add_ba(pvars + 0x60, pvars + 0x60, velocity);
    *(s32 *)(pvars + 0xAC) = -1;
    *(s32 *)(pvars + 0x98) = trigger_moby_index;
    *(s32 *)(pvars + 0x9C) = jump_cuboid;
    *(s32 *)(pvars + 0xA0) = wake_cuboid;
    *(s32 *)(pvars + 0xA4) = -1;
    *(s32 *)(pvars + 0x70) = 3;
    if (jump_cuboid != -1 || (size_index == 2 && trigger_moby_index != jump_cuboid)) {
        vidcomic_blob_set_state(moby, 0xF);
    } else {
        vidcomic_blob_set_state(moby, 5);
    }
    return moby;
}
/* localdecomp:end func_L33_00353800 */
