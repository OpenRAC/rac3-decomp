#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L23_003373D0 */
__asm__(".extern D_L23_001DCCE8, 4");
extern f32 giant_clank_shot_scale;
extern f32 giant_clank_size_scale;
extern s32 hero_state[];
extern GiantClankShotSpawnView camera_basis_holostar;
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void matrix_to_angles(void *, void *);

/* Spawns a class 0x100 moby that follows src, copying its rotation (or a fixed matrix while the
   hero state is 1) and placing it at pos at twice the computed scale, with a 125 timer. Returns
   it or 0. */
struct Moby *giant_clank_shot_spawn(struct Moby *parent, vu0_v4 *pos, s32 target)
{
    struct Moby *moby = moby_spawn(0x100, 0x80);
    struct GiantClankVars *vars;

    if (moby != 0) {
        vars = moby->pvar;
        moby_follow_parent(moby, parent);
        moby->scale *= giant_clank_shot_scale * giant_clank_size_scale;
        vars->unk_2C = 0.40000004f;
        *(GiantClankShotSpawnView *)moby->matrix = *(GiantClankShotSpawnView *)parent->matrix;
        if (hero_state[0] == 1)
            *(GiantClankShotSpawnView *)moby->matrix = camera_basis_holostar;
        matrix_to_angles(moby->matrix, &moby->rotation);
        vars->parent = parent;
        vars->target = target;
        *(vu0_v4 *)&moby->position = *pos;
        vars->unk_24 = 0x7D;
        moby->scale += moby->scale;
    }
    return moby;
}
/* localdecomp:end func_L23_003373D0 */
