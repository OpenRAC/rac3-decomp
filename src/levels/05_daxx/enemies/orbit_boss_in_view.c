#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/05_daxx/enemies/orbit_boss_in_view.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_enemies.h"

/* declared by functions of L05_003AFC08.c, which this file was cut from */
extern struct CameraPosition camera_position;

/* localdecomp:start func_L05_003B15D0 */
__asm__(".extern D_L05_001E2700, 16");
extern f32 orbit_boss_arena_center_sda;
__asm__(".extern D_001DE7B0_sda, 4");
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x428];
    /* 0x428 */ f32 unk_428;
} OrbitBossInViewCamera;


/* Returns 1 if either the orbiting boss or the point on its orbit that it is heading for is
   within half the camera's field of view, seen from above. */
s32 orbit_boss_in_view(struct Moby *moby) {
    u8 *camera_forward = &camera_position.forward_380;
    OrbitBossInViewCamera *camera;
    struct OrbitBossVars *pvars;
    vu0_v4 forward;
    vu0_v4 to_point;
    vu0_v4 destination;
    vu0_v4 heading;

    forward = *(vu0_v4 *)camera_forward;
    camera = camera_forward - 0x380;
    pvars = moby->pvar;
    forward.z = 0.0f;
    vec_set_length(&forward, &forward, 1.0f);
    vec_sub_ab(&to_point, &moby->position, camera_forward - 0x380);
    to_point.z = 0.0f;
    vec_set_length(&to_point, &to_point, 1.0f);
    if (fabs_asm(1.5707964f - fast_asin(vec3_dot(&forward, &to_point))) < camera->unk_428 * 0.5f) {
        return 1;
    }
    *(vu0_q *)&heading = 0;
    heading.x = fast_cos(pvars->goal_angle_27C);
    heading.y = fast_sin(pvars->goal_angle_27C);
    destination = heading;
    vec_set_length(&destination, &destination, pvars->radius);
    vec_add_ba(&destination, &orbit_boss_arena_center_sda, &destination);
    vec_sub_ab(&to_point, &destination, camera_forward - 0x380);
    to_point.z = 0.0f;
    vec_set_length(&to_point, &to_point, 1.0f);
    return fabs_asm(1.5707964f - fast_asin(vec3_dot(&forward, &to_point))) < camera->unk_428 * 0.5f;
}
/* localdecomp:end func_L05_003B15D0 */

/* localdecomp:start func_L05_003B1778 */
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern s32 orbit_boss_in_view(struct Moby *);
extern void orbit_boss_pick_goal(struct Moby *);
extern vu0_v4 orbit_boss_arena_center __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DE7B0, 4");

/* Moves the orbiting boss one frame: turns it around the arena center toward its goal angle,
   eases radius and height, banks it into the turn and faces it at the center. Picks a new goal
   on arrival, or when neither it nor the goal is in view. */
void orbit_boss_move(struct Moby *moby) {
    struct OrbitBossVars *pvars = moby->pvar;
    f32 turn;
    f32 max_turn_speed;
    vu0_v4 offset;
    vu0_v4 heading;

    if (pvars->unk_2BE == 0) {
        if (fabs_asm(angle_sub(pvars->goal_angle_278, pvars->goal_angle_27C)) < 0.034906585f
            || orbit_boss_in_view(moby) == 0) {
            orbit_boss_pick_goal(moby);
        }
    }
    max_turn_speed = 0.013962635f;
    turn = pvars->turn;
    angle_approach(&pvars->goal_angle_278, pvars->goal_angle_27C, &pvars->turn, 0.000104719766f, 0.00013962634f, max_turn_speed, 0);
    turn = angle_sub(pvars->turn, turn);
    if (turn * pvars->turn < 0.0f) {
        f32 t = 1.0f - fabs_asm(pvars->turn) / max_turn_speed;
        turn = angle_sub(((turn < 0.0f) ? -t : t) * 0.17453292f, moby->rotation.x);
        moby->rotation.x = angle_add(moby->rotation.x, turn * 0.011999965f);
    } else {
        moby->rotation.x *= 0.98800004f;
    }
    turn = 0.00040000002f;
    approach_eased(&pvars->radius, pvars->vel2, pvars->radius2, turn, turn, 0.080000006f);
    approach_eased(&pvars->pos_x, pvars->vel, pvars->target, turn, turn, 0.10000001f);
    *(vu0_q *)&heading = 0;
    heading.x = fast_cos(pvars->goal_angle_278);
    heading.y = fast_sin(pvars->goal_angle_278);
    offset = heading;
    vec_set_length(&offset, &offset, pvars->radius);
    offset.z = pvars->pos_x;
    vec_add_ab(&moby->position, &orbit_boss_arena_center, &offset);
    if (pvars->unk_2BF == 0) {
        turn = angle_add(pvars->goal_angle_278, 3.14159274f);
        angle_approach(&moby->rotation.z, turn, &pvars->goal, 0.00041887906f, 0.00055850536f, 0.05585054f, 0);
    }
}
/* localdecomp:end func_L05_003B1778 */
