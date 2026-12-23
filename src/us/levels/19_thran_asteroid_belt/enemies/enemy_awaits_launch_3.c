#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003C2628 (src/levels/19_thran_asteroid_belt/L19_003C0938.c) */
#include "vu0.h"
extern void launched_enemy_move_us(void *, void *, int, float);

/* localdecomp:start func_L19_003C07A0 */
typedef struct { f32 x, y, z, w; } V_3C2628 __attribute__((aligned(16)));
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
    u8 *obj = objp;
    u8 *p = *(u8 **)(obj + 0x68);
    V_3C2628 v;
    f32 s;

    if (state != *(s32 *)(p + 0x418)) {
        if (state == 2)
            *(f32 *)(obj + 0x48) = launched_enemy_run_speed_scale_us;
        if (D_L19_001DE840_003C07A0 != 0)
            *(f32 *)(obj + 0x48) = 0.1f;
        s = *(f32 *)(obj + 0x48);
        walker_set_params(obj, launched_enemy_walk_accels_us[state] * s, launched_enemy_walk_speeds_us[state] * s, s * 0.0034906587f, s * 0.104719765f);
        if (state == 3)
            *(s32 *)(p + 0xA8) = 0x514;
        else
            *(s32 *)(p + 0xA8) = 0;
    }
    *(s32 *)(p + 0x418) = state;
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
        v = *(V_3C2628 *)(p + 0x110);
        v.z = *(f32 *)(p + 0x448);
        *(f32 *)(p + 0x448) = *(f32 *)(p + 0x448) - (*(f32 *)(p + 0x9C) + *(f32 *)(p + 0x9C));
        walker_move_by(obj, &v);
        break;
    }
}
/* localdecomp:end func_L19_003C07A0 */
