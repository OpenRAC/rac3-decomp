#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { V4 r[3]; } M3;

/* localdecomp:start func_L23_003373D0 */
__asm__(".extern D_L23_001DCCE8, 4");
extern f32 giant_clank_shot_scale;
extern f32 giant_clank_size_scale;
extern s32 hero_state[];
extern M3 camera_basis_holostar;
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void matrix_to_angles(void *, void *);

/* Spawns a class 0x100 moby that follows src, copying its rotation (or a fixed matrix while the
   hero state is 1) and placing it at pos at twice the computed scale, with a 125 timer. Returns
   it or 0. */
u8 *giant_clank_shot_spawn(u8 *parent, V4 *pos, s32 target)
{
    u8 *moby = moby_spawn(0x100, 0x80);
    u8 *vars;

    if (moby != 0) {
        vars = *(u8 **)(moby + 0x68);
        moby_follow_parent(moby, parent);
        *(f32 *)(moby + 0x2C) *= giant_clank_shot_scale * giant_clank_size_scale;
        *(f32 *)(vars + 0x2C) = 0.40000004f;
        *(M3 *)(moby + 0xC0) = *(M3 *)(parent + 0xC0);
        if (hero_state[0] == 1)
            *(M3 *)(moby + 0xC0) = camera_basis_holostar;
        matrix_to_angles(moby + 0xC0, moby + 0xF0);
        *(u8 **)(vars + 0x20) = parent;
        *(s32 *)(vars + 0x28) = target;
        *(V4 *)(moby + 0x10) = *pos;
        *(s32 *)(vars + 0x24) = 0x7D;
        *(f32 *)(moby + 0x2C) += *(f32 *)(moby + 0x2C);
    }
    return moby;
}
/* localdecomp:end func_L23_003373D0 */
