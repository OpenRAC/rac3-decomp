#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/collision/cuboid_field_init.h"

typedef int Quad_3B4FB0 __attribute__((mode(TI)));
typedef struct CuboidFieldInitVars {
    s32 cuboid_index;
    f32 alpha;
    s32 w8;
    s32 triggered;
    s32 w10;
    s32 sound_slot;
    s32 charge_time;
} CuboidFieldInitVars;
typedef struct CuboidFieldCuboid {
    u8 pad0[0x10];
    f32 e10[4];
    f32 e20[4];
    Quad_3B4FB0 pos;
    u8 pad40[0x40];
} CuboidFieldCuboid;

/* localdecomp:start func_L11_003B4FB0 */
/* PAL port of the NTSC-U match src/us/levels/func_L11_003B30A8.c */

extern CuboidFieldCuboid *cuboids_003B30A8;
__asm__(".extern D_L11_001DEF00_003B30A8, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 progress_flags[];
extern void copy_memory_aligned(void *, void *, s32);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void moby_update_bounds(void *);
extern void moby_remove(void *);
extern void func_L01_003F5E88(void *);
extern void moby_set_state(void *, s32, s32);

/* Initializes the effect volume: converts its charge time to 50 Hz frames (values under 10 are
   seconds), takes its position, orientation and size from its cuboid, removes it if its progress
   flag is already set, and starts it in state 1 or 2. */
void cuboid_field_init(void *moby_ptr) {
    u8 *moby = (u8 *)moby_ptr;
    CuboidFieldInitVars *pvars = *(CuboidFieldInitVars **)(moby + 0x68);
    f32 inv_size;
    f32 len_x;
    f32 len_y;
    f32 size;
    u8 *basis;
    CuboidFieldCuboid *cuboids;

    pvars->alpha = 1.0f;
    pvars->sound_slot = -1;
    pvars->w8 = 0;
    pvars->w10 = 0;
    if (pvars->charge_time < 10) {
        pvars->charge_time = (s32)((f32)pvars->charge_time * 50.0f);
    } else {
        pvars->charge_time = (pvars->charge_time * 5 + 2) / 6;
    }
    basis = moby + 0xC0;
    cuboids = cuboids_003B30A8;
    *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 0x145;
    *(Quad_3B4FB0 *)(moby + 0x10) = cuboids[pvars->cuboid_index].pos;
    copy_memory_aligned(basis, &cuboids_003B30A8[pvars->cuboid_index], 0x30);
    len_x = vec_length(cuboids_003B30A8[pvars->cuboid_index].e10);
    len_y = vec_length(cuboids_003B30A8[pvars->cuboid_index].e20);
    size = len_y < len_x ? len_x : len_y;
    inv_size = 1.0f / size;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * size;
    vec_scale(basis, basis, inv_size);
    vec_scale(moby + 0xD0, moby + 0xD0, inv_size);
    vec_scale(moby + 0xE0, moby + 0xE0, inv_size);
    moby_update_bounds(moby);
    if (progress_flags[moby[0xB0] + (level_current << 4)] & 0x80) {
        moby_remove(moby);
        return;
    }
    func_L01_003F5E88(moby);
    if (pvars->triggered != 0) {
        pvars->alpha = 0.0f;
        moby_set_state(moby, 1, 1);
    } else {
        pvars->alpha = 1.0f;
        moby_set_state(moby, 2, 1);
    }
}
/* localdecomp:end func_L11_003B4FB0 */
