#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"

/*
 * NTSC-U version of `weapon_pickup_respawner_update`. Constants changed from PAL to NTSC-U:
 * 0.0942478 -> 0.0785398; 76 -> 91.
 */
/* localdecomp:start func_L39_005606F0 */
#include "vu0.h"
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern f32 weapon_pickup_radius_us;
__asm__(".extern D_L39_0024B51C, 4");
extern void vec_set_length_us(void *, void *, f32);
extern s32 moby_make_guber(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern f32 angle_add_us(f32, f32);
extern void quaternion_from_axis_angle_us(f32 *q, void *axis, f32 angle);
extern void quat_rotate_vec_us(void *out, void *a, void *b);
extern void matrix_to_angles_us(void *, void *);
extern void pickup_glow_draw_us(struct Moby *);
extern struct MpHero *hero_local_get_us(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 weapon_pickup_player_can_collect(struct MpHero *, struct Moby *, s32);
extern s32 pickup_offers_new_weapon(struct MpHero *, struct Moby *);

/* Updates a rotating, moving moby through states 0-3: nudges its position, turns it toward its
 * target direction by 0.0785 rad per frame, and tests nearby mobies, entering state 2 when
 * `weapon_pickup_player_can_collect` or `pickup_offers_new_weapon` reports a hit. */
void weapon_pickup_respawner_update_us(struct Moby *m) {
    vu0_v4 t;
    s32 i;
    struct MpHero *o;

    switch (m->state) {
    case 0:
        vec_set_length_us(&t, &m->matrix[2], 0.75f);
        vec_add_ab(&m->position, &m->position, &t);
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
            quaternion_from_axis_angle_us((f32 *)&t, &m->matrix[2], DEG_TO_RAD(4.5f));
            quat_rotate_vec_us(m->matrix, m->matrix, &t);
            quat_rotate_vec_us(&m->matrix[1], &m->matrix[1], &t);
            matrix_to_angles_us(m->matrix, &m->rotation);
        }
        if (m->in_view != 0) {
            pickup_glow_draw_us(m);
        }
        for (i = 0; i < *mp_local_player_count_us; i++) {
            o = hero_local_get_us(i);
            if (o == 0) continue;
            if (vec_distance_squared(&o->position, &m->position) < weapon_pickup_radius_us) {
                if (weapon_pickup_player_can_collect(o, m, 1) != 0) {
                    m->mode_flags |= 0x41;
                    moby_set_state(m, 2, -1);
                    break;
                }
                if (pickup_offers_new_weapon(o, m) != 0) {
                    moby_set_state(m, 2, -1);
                    break;
                }
            }
        }
        break;
    case 2:
        m->state_time += 1;
        if (m->in_view != 0) {
            pickup_glow_draw_us(m);
            if (m->rotation.x == 0.0f && m->rotation.y == 0.0f) {
                m->rotation.z = angle_add_us(m->rotation.z, DEG_TO_RAD(4.5f));
            } else {
                quaternion_from_axis_angle_us((f32 *)&t, &m->matrix[2], DEG_TO_RAD(4.5f));
                quat_rotate_vec_us(m->matrix, m->matrix, &t);
                quat_rotate_vec_us(&m->matrix[1], &m->matrix[1], &t);
                matrix_to_angles_us(m->matrix, &m->rotation);
            }
        }
        if (m->state_time >= 0x5B) {
            m->mode_flags &= ~0x41;
            moby_set_state(m, 1, -1);
        }
        break;
    case 3:
        if (m->in_view != 0) {
            pickup_glow_draw_us(m);
        }
        break;
    }
}
/* localdecomp:end func_L39_005606F0 */
