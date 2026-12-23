#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D4F30 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern s32 func_00388398(s32 *);
extern f32 func_L01_004408C0_003D34B8(f32, f32);
extern s32 func_L01_00440878_003D34B8(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003D34B8 */
#include "vu0.h"
typedef struct { u8 pad[0x20]; u32 color0; u8 pad24[4]; u32 color1; u8 pad2c[0x84]; vu0_v4 position; s32 timer; s32 delay; s32 target; u8 padcc[4]; u8 *parent; u8 tail[0xC]; } Row_003D4F30;
extern vu0_v4 coll_hit_point_us_l01[];
void arc_update(u8 *self, s32 index)
{
    extern void moby_pvar_point_world(void *, u8 *);
    extern s32 coll_sphere_push(void *, f32, s32, u8 *);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_L01_004408C0_003D34B8(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern void func_0037E2F0(void *, f32, f32);
    extern s32 func_L01_00440878_003D34B8(s32, s32);
    extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern void curve_handles_wobble(void *, s32);
    extern s32 func_00388398(s32 *);
    vu0_v4 previous, direction, velocity;
    Row_003D4F30 *rows = *(Row_003D4F30 **)(self + 0x68);
    s32 i;
    moby_pvar_point_world(&rows[index], rows[index].parent);
    if (rows[index].timer <= 0) {
        if (coll_sphere_push(&rows[index], 4.0f, 0, rows[index].parent)) {
            previous = rows[index].position;
            rows[index].position = coll_hit_point_us_l01[0];
            rows[index].target = 0;
            rows[index].timer = rows[index].delay;
            if (func_003887C8(&previous, &rows[index].position) > 1.6f) {
                func_00388830(&direction, &coll_hit_point_us_l01[2], func_L01_004408C0_003D34B8(1.5f, 1.7f) * 0.0166666675f);
                for (i = 0; i < 5; i++) {
                    func_0037E2F0(&velocity, 0.03f, 0.045f);
                    vec_add_ab(&velocity, &velocity, &direction);
                    particle_spawn_moving_ray(&rows[index].position, &velocity, (func_L01_00440878_003D34B8(20, 30)),
                        0.07f, 0.25f, 0.6f, 0.5f, rows[index].color0, rows[index].color1, 0, 0);
                }
            }
        }
    }
    if (rows[index].target == 0) *(vu0_v4 *)((u8 *)&rows[index] + 0x10) = rows[index].position;
    else moby_pvar_point_world((u8 *)&rows[index] + 0x10, (u8 *)rows[index].target);
    if (func_003887C8(&rows[index], (u8 *)&rows[index] + 0x10) > 2.8f) rows[index].timer = 0;
    else rows[index].timer = rows[index].delay;
    curve_handles_wobble(&rows[index], *(s32 *)((u8 *)rows + 0x2A0));
    if (rows[index].timer > 0) func_00388398(&rows[index].timer);
}
/* localdecomp:end func_L01_003D34B8 */
