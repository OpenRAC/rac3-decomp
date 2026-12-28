#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `ammo_pickup_update_mp`. Constants changed from PAL to NTSC-U: 0.0942478 ->
 * 0.0785398; 76 -> 91.
 */

/* localdecomp:start func_L40_003D60B0 */
#include "vu0.h"
extern struct CollResult coll_result_l40_us;
__asm__(".extern D_L40_002412A0, 16");
extern s32 *D_L40_002412A0;
__asm__(".extern D_L40_00246B04, 4");
extern f32 pickup_collect_range_sq_l40_us;
extern s32 pickup_spawn_allowed(struct Moby *);
extern void moby_remove_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 moby_make_guber(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern f32 angle_add_us(f32, f32);
extern void quaternion_from_axis_angle_us(f32 *out, u8 *axis, f32 angle);
extern void quat_rotate_vec_us(void *out, void *a, void *b);
extern void matrix_to_angles_us(void *, void *);
extern struct MpHero *hero_local_get_us(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 pickup_player_can_take(struct MpHero *, struct Moby *);
extern void ammo_pickup_draw_sparkles_us(struct Moby *);

/* Steps a projectile-like moby: state 0 sets it up with a collision test and per-class values then
 * moves to state 1; state 1 clears flags and spins or rotates it by angle_add or
 * quat_from_axis_angle, removing itself when done. */
void ammo_pickup_update_mp_us(struct Moby *m) {
    struct AmmoPickup2Vars *v = m->pvar;
    vu0_v4 a;
    vu0_v4 b;
    AmmoPickupRow *e;
    s32 i;
    struct MpHero *p;

    switch (m->state) {
    case 0:
        if (pickup_spawn_allowed(m) == 0) {
            moby_remove_us(m);
            break;
        }
        vec_set_length_us(&a, &m->matrix[2], 0.5f);
        vec_add_ba(&a, &a, &m->position);
        vec_set_length_us(&b, &m->matrix[2], -20.0f);
        vec_add_ab(&b, &b, &m->position);
        if (coll_line_us(&a, &b, 2, 0, 0) != 0 && coll_result_l40_us.moby == 0) {
            vec_set_length_us(&m->position, &m->matrix[2], 0.75f);
            vec_add_ba(&m->position, &m->position, &coll_result_l40_us.pos);
        }
        m->scale = m->pclass->scale * 1.5f;
        v->unk_18 = 0;
        v->unk_14 *= 1000;
        e = mp_class_table_find(m->oclass);
        v->weapon_id = e->pad[0];
        v->unk_20 = e->pad[1];
        v->unk_24 = e->pad[2];
        v->unk_28 = e->pad[3];
        v->unk_2C = e->pad[4];
        moby_make_guber(m, -1, 1);
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            m->mode_flags &= ~0x41;
        }
        if (m->rotation.x == 0.0f && m->rotation.y == 0.0f) {
            m->rotation.z = angle_add_us(m->rotation.z, DEG_TO_RAD(4.5f));
        } else {
            quaternion_from_axis_angle_us((f32 *)&a, &m->matrix[2], DEG_TO_RAD(4.5f));
            quat_rotate_vec_us(m->matrix, m->matrix, &a);
            quat_rotate_vec_us(&m->matrix[1], &m->matrix[1], &a);
            matrix_to_angles_us(m->matrix, &m->rotation);
        }
        if (m->in_view != 0) {
            ammo_pickup_draw_sparkles_us(m);
        }
        for (i = 0; i < *D_L40_002412A0; i++) {
            p = hero_local_get_us(i);
            if (p == 0) {
                continue;
            }
            if (vec_distance_squared(&p->position, &m->position) < pickup_collect_range_sq_l40_us && pickup_player_can_take(p, m) != 0) {
                m->mode_flags |= 0x41;
                moby_set_state(m, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (++m->state_time >= 0x5B) {
            m->mode_flags &= ~0x41;
            moby_set_state(m, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            m->mode_flags |= 0x41;
        }
        break;
    }
}
/* localdecomp:end func_L40_003D60B0 */
