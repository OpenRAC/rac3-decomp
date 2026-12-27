#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `agent_pod_spawn` in src/levels/shared/render/n60_bullet_draw.c. Constants
 * changed from PAL to NTSC-U: 25 -> 30; 250 -> 300; 58 -> 70.
 */
extern struct Moby *moby_spawn_us(s32 class, s32 vars_size);
extern s32 projectile_curve_acquire(struct Moby *moby, s32 a1, f32 x, f32 y, f32 z);

/* localdecomp:start func_L01_0035D178 */

extern f32 rand_range_us(f32 low, f32 high);
extern void func_003C7C38(struct Moby *moby);
extern void agent_pod_list_add(struct Moby *pod);

/*
 * The Agents of Doom's pod (class 0x1853) at pos with velocity, turned at random, letting its
 * agents out after 300 frames (the US's 300).
 */
struct Moby *agent_pod_spawn_us(vu0_q *pos, vu0_q *velocity)
{
    struct Moby *pod = moby_spawn_us(0x1853, 0x80);
    struct AgentPodVars *vars;

    if (pod != 0) {
        pod->update_dist = 0xFF;
        pod->draw_dist = 0x1FF;
        pod->in_view = 1;
        pod->state = 0;
        vars = pod->pvar;
        *(vu0_q *)&pod->position = *pos;
        *(vu0_q *)&vars->velocity = *velocity;
        vars->landed = 0;
        vars->bounces = 30;
        vars->countdown = 300;
        /* any turn, -pi to pi, about each axis */
        pod->rotation.x = rand_range_us(-3.1415927f, 3.1415927f);
        pod->rotation.y = rand_range_us(-3.1415927f, 3.1415927f);
        pod->rotation.z = rand_range_us(-3.1415927f, 3.1415927f);
        *(s32 *)&pod->rotation.w = 0;
        /* 1.2 x its class's scale */
        pod->scale = pod->pclass->scale * 1.2f;
        func_003C7C38(pod);
        vars->shadow = projectile_curve_acquire(pod, 0, 1.0f, 1.0f, 1.0f);
        vars->sound = 0x46;
        agent_pod_list_add(pod);
    }
    return pod;
}
/* localdecomp:end func_L01_0035D178 */
