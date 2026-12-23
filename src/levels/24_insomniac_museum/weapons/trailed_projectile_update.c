#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_0034CD58 */
#include "vu0.h"
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_curve_release(s32);
extern void moby_remove(void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage(f32 *, s32, f32, void *, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void trailed_projectile_glow_draw(u8 *);
extern void trailed_projectile_trail_emit(u8 *, f32 *, f32 *);
typedef struct {
    u8 p0[0x18];
    s32 moby;
    u8 p1C[4];
    vu0_v4 point;
} CollResultMuseum;
extern CollResultMuseum collision_result;

/* Update of a projectile that drags a curve effect and a growing trail moby: state 1 moves it
   and, on a hit or after 150 frames, sets off damage or removes it; state 2 explodes. It also
   leaves it if it flies out of the level bounds. */
void trailed_projectile_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 previous_position[4];
    f32 direction[4];
    u8 damage[0x30];
    s32 hit_moby;
    f32 *previous;
    vu0_v4 *hit_point;

    switch (moby[0x20]) {
    case 1:
        previous = previous_position;
        *(vu0_q *)previous = *(vu0_q *)(moby + 0x10);
        vec_add_ba(moby + 0x10, pvars, moby + 0x10);
        projectile_curve_update(*(s32 *)(pvars + 0x20), pvars, 0);
        *(vu0_q *)(*(u8 **)(pvars + 0x18) + 0x10) = *(vu0_q *)(moby + 0x10);
        *(f32 *)(*(u8 **)(pvars + 0x18) + 0x2C) = *(f32 *)(*(u8 **)(pvars + 0x18) + 0x2C) * 1.036f;
        if (0.06f < *(f32 *)(*(u8 **)(pvars + 0x18) + 0x2C)) {
            *(f32 *)(*(u8 **)(pvars + 0x18) + 0x2C) = 0.06f;
        }
        if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10)
            || *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14)
            || *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
            projectile_curve_release(*(s32 *)(pvars + 0x20));
            if (*(u8 **)(pvars + 0x18) != 0) {
                moby_remove(*(u8 **)(pvars + 0x18));
            }
            moby_remove(moby);
            return;
        }
        *(s32 *)(pvars + 0x14) = *(s32 *)(pvars + 0x14) + 1;
        if (coll_line(previous, moby + 0x10, 0, *(void **)(pvars + 0x1C), 0) != 0) {
            hit_point = &collision_result.point;
            *(vu0_v4 *)(moby + 0x10) = *hit_point;
            moby[0x20] = 2;
            *(vu0_q *)direction = *(vu0_q *)pvars;
            vec_scale(direction, direction, 3.0f);
            direction[3] = 5627.9248f;
            damage_info_fill(damage, moby, 0x10001, *(f32 *)(pvars + 0x24), direction);
            damage[0x18] = 0;
            damage[0x19] = 1;
            *(u16 *)(damage + 0x1A) = *(u16 *)(moby + 0xAA);
            hit_moby = collision_result.moby;
            if (hit_moby != 0) {
                if (hit_moby != *(s32 *)(pvars + 0x1C)) {
                    ball_damage((f32 *)hit_point, 0, 0.3f, moby, damage);
                }
            } else {
                ball_damage((f32 *)hit_point, 0, 0.6f, moby, damage);
            }
        }
        if (*(s32 *)(pvars + 0x14) >= 0x97) {
            moby_remove(moby);
            return;
        }
        break;
    case 2:
        explosion_spawn(moby + 0x10, 0, 15, 5, 15, 20, 0, 1, 0.25f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 1, 0, 0x1010001, 0, 0x1010FF, 0x4040FF, 0x407FFF, 0x20FF, 0x20FF, 0xFF3000, 0x7F2020FF, 0x280000FF, 0xFF2034, 0);
        projectile_curve_release(*(s32 *)(pvars + 0x20));
        if (*(u8 **)(pvars + 0x18) != 0) {
            moby_remove(*(u8 **)(pvars + 0x18));
            *(u8 **)(pvars + 0x18) = 0;
        }
        moby_remove(moby);
        return;
    }
    draw_callback_add(trailed_projectile_glow_draw, moby);
    *(vu0_q *)direction = *(vu0_q *)(moby + 0x10);
    trailed_projectile_trail_emit(moby, direction, previous_position);
}
/* localdecomp:end func_L24_0034CD58 */
