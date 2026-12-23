#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_003B67B0 (src/levels/23_holostar_studios_clank/L23_003B3BB8.c): 0.00502655 -> 0.00349066; 0.125664 -> 0.10472 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct {
    u8 pad0[0xA8];
    s32 xA8;
    u8 padAC[0x2C8 - 0xAC];
    s32 x2C8;
    u8 pad2CC[0x310 - 0x2CC];
    u128_t x310;
    V4 x320;
} Vars_3B67B0;
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
#include "structs/hero.h"
#include "vu0.h"
extern void enemy_1be3_move_us(void *owner, void *p, int z, float f, float g);
extern void enemy_1be3_move_us(void *, void *, int, float, float);

/* localdecomp:start func_L23_003B4E68 */
/* MATCH: needs -mvu0-use-vf0-vf2 on L23_003B3BB8.c (vec_* helpers) */
#include "vu0.h"

extern f32 enemy_1be3_retreat_speed_scale_us;
__asm__(".extern D_L23_001DE4BC, 4");
extern s32 enemy_1be3_slow_motion_us;
__asm__(".extern D_L23_001DE480, 4");
extern f32 enemy_1be3_accelerations_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE4A0, 4");
extern f32 enemy_1be3_max_speeds_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE488, 4");
extern f32 enemy_1be3_jump_height_us;
__asm__(".extern D_L23_001DE4D8, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step_facing_point(void *, void *);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern s32 walker_move_by(u8 *, u128_t *);
extern void func_003886E8(void *, void *, f32);

/* Moves a walker moby for the given mode z: on a mode change it sets walker_set_params from
 * per-mode tables, then steps toward a point (modes 0 to 2) or along a hopping arc between two
 * saved positions (mode 3), using the fraction g. */
void enemy_1be3_move_us(void *owner, void *p, int z, float f, float g)
{
    u8 *m = owner;
    Vars_3B67B0 *v = *(Vars_3B67B0 **)(m + 0x68);
    V4 d;
    u128_t e;
    f32 t;

    if (z != v->x2C8) {
        if (z == 2) {
            *(f32 *)(m + 0x48) = enemy_1be3_retreat_speed_scale_us;
        }
        if (enemy_1be3_slow_motion_us != 0) {
            *(f32 *)(m + 0x48) = 0.1f;
        }
        walker_set_params(m, enemy_1be3_accelerations_us[z] * *(f32 *)(m + 0x48), enemy_1be3_max_speeds_us[z] * *(f32 *)(m + 0x48),
                          *(f32 *)(m + 0x48) * 0.00349065871f, *(f32 *)(m + 0x48) * 0.104719765f);
        if (z == 3) {
            v->x310 = *(u128_t *)(m + 0x10);
            v->xA8 = 0x514;
        } else {
            v->xA8 = 0;
        }
    }
    v->x2C8 = z;
    switch (z) {
    case 0:
        walker_step_in_place_yaw(m, f);
        walker_turn_towards(m, f);
        break;
    case 1:
    case 2:
        walker_step_facing_point(m, p);
        break;
    case 3:
        t = g + g - 1.0f;
        t = (1.0f - t * t) * enemy_1be3_jump_height_us;
        vec_sub_ba(&d, &v->x320, &v->x310);
        func_003886E8(&d, &d, g);
        vec_add_ba(&d, &d, &v->x310);
        d.z += t;
        vec_sub_ba(&e, &d, m + 0x10);
        walker_move_by(m, &e);
        break;
    }
}
/* localdecomp:end func_L23_003B4E68 */
