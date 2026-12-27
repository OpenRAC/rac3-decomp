#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L23_00336B70 */
__asm__(".extern D_L23_001DCD28, 4");
extern f32 giant_clank_projectile_scale;
extern f32 giant_clank_size_scale_us;
extern s32 hero_state_us[];
extern GiantClankShotSpawnView D_L23_001E1E40;
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void matrix_to_angles_us(void *, void *);

/* Spawns a moby of class 0x100 that follows a source moby (moby_follow_parent), copies the source's
 * rotation (or a fixed one in some mode), places it at the given position, doubles its scale and
 * returns it, or 0. */
struct Moby *giant_clank_projectile_spawn_us(struct Moby *src, vu0_v4 *pos, s32 arg)
{
    struct Moby *m = moby_spawn_us(0x100, 0x80);
    struct GiantClankVars *v;

    if (m != 0) {
        v = m->pvar;
        moby_follow_parent(m, src);
        m->scale *= giant_clank_projectile_scale * giant_clank_size_scale_us;
        v->unk_2C = 0.333333343f;
        *(GiantClankShotSpawnView *)m->matrix = *(GiantClankShotSpawnView *)src->matrix;
        if (hero_state_us[0] == 1)
            *(GiantClankShotSpawnView *)m->matrix = D_L23_001E1E40;
        matrix_to_angles_us(m->matrix, &m->rotation);
        v->parent = src;
        v->target = arg;
        *(vu0_v4 *)&m->position = *pos;
        v->unk_24 = 0x96;
        m->scale += m->scale;
    }
    return m;
}
/* localdecomp:end func_L23_00336B70 */
