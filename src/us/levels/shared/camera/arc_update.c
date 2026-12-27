#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern s32 timer_tick_us(s32 *);
extern f32 func_L01_004408C0_003D34B8(f32, f32);
extern s32 func_L01_00440878_003D34B8(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L01_003D34B8 */
#include "vu0.h"
typedef struct {
    u8 pad_00[0x10];
    vu0_v4 position2;
    u32 color0;
    u8 pad24[4];
    u32 color1;
    u8 pad2c[0x84];
    vu0_v4 position;
    s32 timer;
    s32 delay;
    s32 target;
    u8 padcc[4];
    u8 *parent;
    u8 tail[0xC];
} Row;
extern vu0_v4 coll_hit_point_us_l01[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x2A0];
    /* 0x2A0 */ s32 unk_2A0;
} ArcUpdateRows;

/* Updates one arc: its start follows the first moby; when the timer expires it may latch the end
   onto nearby world geometry, throwing sparks if the contact moved far. The end otherwise follows
   the second moby, and the handles wobble. */
void arc_update_us(struct Moby *self, s32 index)
{
    extern void moby_pvar_point_world(void *, u8 *);
    extern s32 coll_sphere_push(void *, f32, s32, u8 *);
    extern f32 vec_distance_us(void *, void *);
    extern f32 func_L01_004408C0_003D34B8(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void rand_direction_us(void *, f32, f32);
    extern s32 func_L01_00440878_003D34B8(s32, s32);
    extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern void curve_handles_wobble(void *, s32);
    extern s32 timer_tick_us(s32 *);
    vu0_v4 previous, direction, velocity;
    Row *rows = self->pvar;
    s32 i;
    moby_pvar_point_world(&rows[index], rows[index].parent);
    if (rows[index].timer <= 0) {
        if (coll_sphere_push(&rows[index], 4.0f, 0, rows[index].parent)) {
            previous = rows[index].position;
            rows[index].position = coll_hit_point_us_l01[0];
            rows[index].target = 0;
            rows[index].timer = rows[index].delay;
            if (vec_distance_us(&previous, &rows[index].position) > 1.6f) {
                vec_set_length_us(&direction, &coll_hit_point_us_l01[2], func_L01_004408C0_003D34B8(1.5f, 1.7f) * 0.0166666675f);
                for (i = 0; i < 5; i++) {
                    rand_direction_us(&velocity, 0.03f, 0.045f);
                    vec_add_ab(&velocity, &velocity, &direction);
                    particle_spawn_moving_ray(&rows[index].position, &velocity, (func_L01_00440878_003D34B8(20, 30)),
                        0.07f, 0.25f, 0.6f, 0.5f, rows[index].color0, rows[index].color1, 0, 0);
                }
            }
        }
    }
    if (rows[index].target == 0) (&rows[index])->position2 = rows[index].position;
    else moby_pvar_point_world((u8 *)&rows[index] + 0x10, (u8 *)rows[index].target);
    if (vec_distance_us(&rows[index], (u8 *)&rows[index] + 0x10) > 2.8f) rows[index].timer = 0;
    else rows[index].timer = rows[index].delay;
    curve_handles_wobble(&rows[index], ((ArcUpdateRows *)rows)->unk_2A0);
    if (rows[index].timer > 0) timer_tick_us(&rows[index].timer);
}
/* localdecomp:end func_L01_003D34B8 */
