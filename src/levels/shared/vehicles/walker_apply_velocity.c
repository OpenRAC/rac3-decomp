#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"


/* localdecomp:start func_L01_0045AF28 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x28];
    f32 max_speed;
    u8 pad2C[0xC];
    unsigned long flags;
    u8 pad40[0x20];
    vu0_v4 contact;
    vu0_v4 movement;
    s32 blocked_frames;
    s32 touched_moby;
    u8 pad88[8];
    f32 ground_z;
    u8 pad94[0xC];
    vu0_v4 velocity;
    f32 speed_limit;
} WalkerVelocityVars;
extern vu0_q walker_saved_position[] __attribute__((section(".sdata")));
extern s32 walker_collide_sphere(struct Moby *, struct WalkerRecord *);
extern s32 walker_collide_boundary(struct Moby *, struct WalkerRecord *);
extern f32 vec_length(u8 *);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick(void *);

/* Adds the walker's velocity to the moby's position and pushes it out of the level and its
   boundary in up to 8 passes; then derives the velocity actually achieved, keeps the moby above
   the ground and counts blocked frames. */
void walker_apply_velocity(struct Moby *moby, struct WalkerRecord *walker) {
    struct Moby *body = moby;
    WalkerVelocityVars *vars = (WalkerVelocityVars *)walker;
    vu0_q start_position;
    s32 hit_any;
    s32 pass;
    s32 hit;
    f32 moved;

    if ((vars->flags & 0x404) == 4) {
        vars->velocity.z = 0.0f;
    }
    vec_add_ab(&body->position, &body->position, &vars->velocity);
    hit_any = 0;
    start_position = *(vu0_q *)&body->position;
    vars->touched_moby = 0;
    qzero(&vars->contact);
    for (pass = 0; pass < 8; pass++) {
        hit = walker_collide_sphere(moby, walker);
        hit |= walker_collide_boundary(moby, walker);
        hit_any |= hit;
        if (hit == 0) {
            break;
        }
    }
    if (hit_any) {
        vec_sub_ab(&vars->velocity, &body->position, walker_saved_position);
        moved = vec_length((u8 *)&vars->velocity);
        if (vars->speed_limit < moved) {
            vec_set_length(&vars->velocity, &vars->velocity, vars->speed_limit);
        } else {
            vars->speed_limit = moved;
        }
        if (body->position.z <= vars->ground_z) {
            if (0.0f < vars->ground_z) {
                if (body->position.z < vars->ground_z) {
                    body->position.z = vars->ground_z;
                }
            } else {
                if (body->position.z < ((vu0_v4 *)walker_saved_position)->z) {
                    body->position.z = ((vu0_v4 *)walker_saved_position)->z;
                }
            }
            if (vars->velocity.z < 0.0f) {
                vars->velocity.z = 0.0f;
            }
        }
        if (vars->speed_limit < vars->max_speed * 0.5f) {
            vars->blocked_frames++;
        } else {
            timer_tick(&vars->blocked_frames);
        }
    } else {
        timer_tick(&vars->blocked_frames);
    }
    vec_sub_ab(&vars->movement, &body->position, &start_position);
}
/* localdecomp:end func_L01_0045AF28 */
