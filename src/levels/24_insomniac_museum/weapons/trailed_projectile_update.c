#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"
#include "structs/insomniac_museum_records.h"
#include "structs/globals_vehicles.h"
#include "structs/weapons_types.h"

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
extern void trailed_projectile_trail_emit(struct Moby *, f32 *, f32 *);
extern struct CollisionResult collision_result;


/* Update of a projectile that drags a curve effect and a growing trail moby: state 1 moves it
   and, on a hit or after 150 frames, sets off damage or removes it; state 2 explodes. It also
   leaves it if it flies out of the level bounds. */
void trailed_projectile_update(struct Moby *moby) {
    struct TrailedProjectileVars *pvars = moby->pvar;
    f32 previous_position[4];
    f32 direction[4];
    u8 damage[0x30];
    s32 hit_moby;
    f32 *previous;
    vu0_v4 *hit_point;

    switch (moby->state) {
    case 1:
        previous = previous_position;
        *(vu0_q *)previous = *(vu0_q *)&moby->position;
        vec_add_ba(&moby->position, pvars, &moby->position);
        projectile_curve_update(pvars->unk_20, pvars, 0);
        ((TrailedProjectileVarsMoby *)pvars->moby)->unk_10 = *(vu0_q *)&moby->position;
        ((struct TrailedProjectileRecord *)pvars->moby)->unk_2C = ((struct TrailedProjectileRecord *)pvars->moby)->unk_2C * 1.036f;
        if (0.06f < ((struct TrailedProjectileRecord *)pvars->moby)->unk_2C) {
            ((struct TrailedProjectileRecord *)pvars->moby)->unk_2C = 0.06f;
        }
        if (moby->position.x < 2.0f || 1021.0f < moby->position.x
            || moby->position.y < 2.0f || 1021.0f < moby->position.y
            || moby->position.z < 2.0f || 1021.0f < moby->position.z) {
            projectile_curve_release(pvars->unk_20);
            if (pvars->moby != 0) {
                moby_remove(pvars->moby);
            }
            moby_remove(moby);
            return;
        }
        pvars->unk_14 = pvars->unk_14 + 1;
        if (coll_line(previous, &moby->position, 0, pvars->unk_1C, 0) != 0) {
            hit_point = &collision_result.pos;
            moby->position = *hit_point;
            moby->state = 2;
            *(vu0_q *)direction = *(vu0_q *)&pvars->velocity;
            vec_scale(direction, direction, 3.0f);
            direction[3] = 5627.9248f;
            damage_info_fill(damage, moby, 0x10001, pvars->damage, direction);
            damage[0x18] = 0;
            damage[0x19] = 1;
            ((struct FireballDamage *)damage)->oclass = moby->oclass;
            hit_moby = (s32)collision_result.hit;
            if (hit_moby != 0) {
                if (hit_moby != (s32)pvars->unk_1C) {
                    ball_damage((f32 *)hit_point, 0, 0.3f, moby, damage);
                }
            } else {
                ball_damage((f32 *)hit_point, 0, 0.6f, moby, damage);
            }
        }
        if (pvars->unk_14 >= 0x97) {
            moby_remove(moby);
            return;
        }
        break;
    case 2:
        explosion_spawn(&moby->position, 0, 15, 5, 15, 20, 0, 1, 0.25f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 1, 0, 0x1010001, 0, 0x1010FF, 0x4040FF, 0x407FFF, 0x20FF, 0x20FF, 0xFF3000, 0x7F2020FF, 0x280000FF, 0xFF2034, 0);
        projectile_curve_release(pvars->unk_20);
        if (pvars->moby != 0) {
            moby_remove(pvars->moby);
            pvars->moby = 0;
        }
        moby_remove(moby);
        return;
    }
    draw_callback_add(trailed_projectile_glow_draw, moby);
    *(vu0_q *)direction = *(vu0_q *)&moby->position;
    trailed_projectile_trail_emit(moby, direction, previous_position);
}
/* localdecomp:end func_L24_0034CD58 */
