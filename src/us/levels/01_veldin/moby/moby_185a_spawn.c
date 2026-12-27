#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/veldin.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_00361880 */

extern struct Moby *moby_spawn_us(s32 class, s32 vars_size);
extern f32 rand_range_us(f32 low, f32 high);
extern void moby_update_bounds_us(struct Moby *moby);
extern u8 *D_L01_001E1178;

/* Spawns a class 0x185A moby at the given position with a velocity, random rotation on all three
 * axes and a scale of 1.25x its model value, stores three extra arguments in its vars, and returns
 * it (null on failure). */
struct Moby *moby_185a_spawn_us(vu0_q *pos, vu0_q *velocity, s32 a2, s32 a3, s32 a4)
{
    struct Moby *pod = moby_spawn_us(0x185A, 0x80);
    struct ClassL01_00361880Vars *vars;

    if (pod != 0) {
        pod->update_dist = 0xFF;
        pod->draw_dist = 0x1FF;
        pod->in_view = 1;
        pod->state = 0;
        vars = pod->pvar;
        *(vu0_q *)&pod->position = *pos;
        *(vu0_q *)&vars->velocity = *velocity;
        vars->unk_40 = 0;
        pod->rotation.x = rand_range_us(-3.1415927f, 3.1415927f);
        pod->rotation.y = rand_range_us(-3.1415927f, 3.1415927f);
        pod->rotation.z = rand_range_us(-3.1415927f, 3.1415927f);
        *(s32 *)&pod->rotation.w = 0;
        pod->scale = pod->pclass->scale * 1.25f;
        vars->unk_58 = a4;
        moby_update_bounds_us(pod);
        D_L01_001E1178 = pod;
        vars->unk_48 = 0x32;
        vars->unk_50 = a3;
        vars->unk_54 = a2;
    }
    return pod;
}
/* localdecomp:end func_L01_00361880 */
