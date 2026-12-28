#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/thran_asteroid_belt_records.h"

#include "vu0.h"
#include "structs/moby.h"
extern void launched_enemy_move_us(void *, void *, int, float);

/* localdecomp:start func_L19_003C07A0 */
__asm__(".extern D_L19_001DE840_003C07A0, 4");
__asm__(".extern D_L19_001DE880, 4");
__asm__(".extern D_L19_001DE848, 8");
__asm__(".extern D_L19_001DE860, 8");
extern s32 D_L19_001DE840_003C07A0;
extern f32 launched_enemy_run_speed_scale_us;
extern f32 launched_enemy_walk_speeds_us[2];
extern f32 launched_enemy_walk_accels_us[2];
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_step_in_place_yaw(void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern void walker_step_facing_point(void *, void *);
extern void walker_move_by(void *, void *);

/* Sets a walker's mode to state: on a change loads its tuning via walker_set_params (scaled by
 * obj+0x48), then runs the per-state movement helpers, with state 3 using a falling z velocity. */
void launched_enemy_move_us(void *objp, void *a5, int state, float fv) {
    struct Moby *obj = objp;
    struct LaunchedEnemyRecord *p = obj->pvar;
    vu0_v4 v;
    f32 s;

    if (state != p->unk_418) {
        if (state == 2)
            obj->anim_speed = launched_enemy_run_speed_scale_us;
        if (D_L19_001DE840_003C07A0 != 0)
            obj->anim_speed = 0.1f;
        s = obj->anim_speed;
        walker_set_params(obj, launched_enemy_walk_accels_us[state] * s, launched_enemy_walk_speeds_us[state] * s, s * (DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME), s * (DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME));
        if (state == 3)
            p->walker.flags = 0x514;
        else
            p->walker.flags = 0;
    }
    p->unk_418 = state;
    switch (state) {
    case 0:
        walker_step_in_place_yaw(obj, fv);
        walker_turn_towards(obj, fv);
        break;
    case 1:
    case 2:
        walker_step_facing_point(obj, a5);
        break;
    case 3:
        v = *(vu0_v4 *)&p->walker.velocity;
        v.z = p->unk_448;
        p->unk_448 = p->unk_448 - (p->walker.gravity + p->walker.gravity);
        walker_move_by(obj, &v);
        break;
    }
}
/* localdecomp:end func_L19_003C07A0 */
