#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_003D7998 */


typedef struct BlitzerDuckVars {
    u8 pad0[0x14];
    f32 speed;                      /* 0x14 */
    struct Moby *home;            /* 0x18 */
    f32 turn;                       /* 0x1C */
    u8 pad20[0x28 - 0x20];
    struct Moby *target;          /* 0x28 */
    u8 pad2C[0x3C - 0x2C];
    s32 count;                      /* 0x3C */
    u8 pad40[0x48 - 0x40];
    s32 synced;                     /* 0x48 */
    s32 sound;                      /* 0x4C */
} BlitzerDuckVars;


extern struct Hero hero_us;
extern f32 hero_position_us[];
extern s32 hero_moby[];
extern u8 item_weapon_rows_us[];
/* a weapon row (include/structs/weapon.h, struct WeaponRow): 0xF0 bytes, damage at 0x6C */

extern struct WeaponRow weapon_table_l01_us[];
extern vu0_v4 hero_duck_point_us __attribute__((section(".sdata")));
extern u8 blitzer_duck_swarm_timer_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E24A0, 16");
__asm__(".extern D_L01_001E24B0, 16");

/* the 8-byte stub at 0x3D9540 in level 01; other levels call another copy of it (`level_custom_gravity_get` in level 02) */
extern s32 sphere_gravity_mode(void);
extern s32 gravity_turns_check(void);
extern s32 qwack_duck_v5_tick_us(void *);
extern void duck_v5_update(u8 *);
extern void qwack_duck_v5_glow_draw(void *);
extern s32 timer_tick_us(void *);
/* the file declares `moby_set_state` with void * and with u8 * (in other functions): an alias of its own */
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void func_L01_00445208_003D7998(void *, void *, void *, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern struct Moby *target_search_level(void *, f32, f32, f32, f32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 rand_range_us(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_us(void *, void *);
/* declared as `ryno_sun_update` (waiting to land in this file) declares it: the callback takes the moby */
extern void draw_callback2_add(void (*)(u8 *), void *);

/* moves pos toward target through vel, the same acceleration on both axes */
static __inline__ void move_003D9548(vu0_v4 *pos, vu0_v4 *target, f32 *vel, f32 acc, f32 max) {
    func_L01_00445208_003D7998(pos, target, vel, acc, acc, max);
}

/* Update of the Qwack-O-Blitzer's duck. It attacks its target (state 2), pecking within 0.75
   units and then picking the next one; flies to the rally point at `hero_duck_point` (state 3);
   and hovers around there (state 4). Under turned or spherical gravity it takes over the hero
   moby's orientation. */
void blitzer_duck_update_us(struct Moby *m) {
    BlitzerDuckVars *v = m->pvar;
    vu0_v4 a, b, c;
    f32 f;                          /* the distance, then the turn angle */
    f32 d4;
    f32 saved;                      /* the distance in state 2, the old speed in state 4 */
    f32 saved2;
    struct DamageRecord *r;
    struct Moby *t;
    struct Moby *n;
    struct Moby *h;

    if (qwack_duck_v5_tick_us(m) != 0) {
        return;
    }

    switch (m->state) {
    case 0:
        if (timer_tick_us(blitzer_duck_swarm_timer_us) == 0) {
            duck_v5_update((u8 *)m);
        } else {
            moby_set_state(m, 3, -1);
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 0);
            }
        }
        break;
    case 1:
        break;
    case 2:
        m->collision = 0;
        if (sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m)) {
            v->synced = 1;
            m->mode_flags |= 0x100;
            m->matrix[0] = hero_us.body_moby->matrix[0];
            m->matrix[1] = hero_us.body_moby->matrix[1];
            m->matrix[2] = hero_us.body_moby->matrix[2];
        }
        t = v->target;
        if (t != 0 && t->state != 0xFE && t->state != 0xFD) {
            a = t->position;
            r = moby_damage_record_us(v->target);
            if (r != 0) {
                vec_scale_us(&a, v->target->matrix + 2, r->aim_height);
                vec_add_ab(&a, &a, &v->target->position);
            }
            f = vec_distance_squared(&a, &m->position);
            move_003D9548(&m->position, &a, &v->speed, 0.00111111114f, 0.216666684f);
            saved = f;
            if (!(sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m))) {
                f32 *rot = &m->rotation.z;
                f = fast_atan2_us(a.x - m->position.x, a.y - m->position.y);
                angle_approach(rot, f, &v->turn, DEG_TO_RAD(0.25f), DEG_TO_RAD(0.25f), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, 0);
            }
            if (saved < 0.75f) {
                if (v->sound == 0) {
                    v->sound = 10;
                    moby_play_sound_us(3, 0, m);
                }
                v->count++;
                ball_damage_pushed(m, &m->position, 0x110000, 2.0f, (weapon_table_l01_us + item_weapon_rows_us[0x8F])->damage * 0.2f, 1.0f, 0, 1, 0);
                b = m->position;
                n = target_search_level(&b, DEG_TO_RAD(60.0f), 30.0f, -1.0f, -1.0f, 0);
                v->target = n;
                if (n != 0 && !(n->mode_flags & 2) && n->state != 0xFE && n->state != 0xFD && n->pclass != 0 && ((GravityTurnsCheckClass *)n->pclass)->type == 5) {
                    b = n->position;
                    r = moby_damage_record_us(v->target);
                    if (r != 0) {
                        vec_scale_us(&b, v->target->matrix + 2, r->aim_height);
                        vec_add_ab(&b, &b, &v->target->position);
                    }
                    if (coll_line_us(&m->position, &b, 2, m, 0) != 0) {
                        v->target = 0;
                        moby_set_state(m, 3, -1);
                        if (m->cur_seq != 3) {
                            moby_anim_blend_us(m, 3, 0, 0);
                        }
                    }
                } else {
                    v->target = 0;
                }
            }
        } else {
            v->target = 0;
            moby_set_state(m, 3, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 0);
            }
        }
        break;
    case 3:
        if (sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m)) {
            v->synced = 1;
            m->mode_flags |= 0x100;
            m->matrix[0] = hero_us.body_moby->matrix[0];
            m->matrix[1] = hero_us.body_moby->matrix[1];
            m->matrix[2] = hero_us.body_moby->matrix[2];
        }
        m->collision = 0;
        func_L01_00445208_003D7998(&m->position, &hero_duck_point_us, &v->speed,
                          rand_range_us(3.0f, 4.0f) * 0.000277777785f,
                          rand_range_us(2.0f, 3.0f) * 0.000277777785f,
                          rand_range_us(6.0f, 8.0f) * NTSC_FRAME_TIME);
        if (!(sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m))) {
            angle_approach(&m->rotation.z, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y), &v->turn, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
        }
        {
            f32 t3 = moby_anim_frame_number(m);
            if (m->prev_seq == 2 && t3 >= 9.0f && m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 0);
            }
        }
        if (vec_distance_xy_us(&m->position, &hero_duck_point_us) < 0.5f) {
            moby_set_state(m, 4, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 0);
            }
        }
        break;
    case 4:
        if (sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m)) {
            v->synced = 1;
            m->mode_flags |= 0x100;
            m->matrix[0] = hero_us.body_moby->matrix[0];
            m->matrix[1] = hero_us.body_moby->matrix[1];
            m->matrix[2] = hero_us.body_moby->matrix[2];
        }
        m->collision = 0;
        d4 = vec_distance_squared(&m->position, hero_position_us);
        if (d4 > 50.0f) {
            move_003D9548(&m->position, &hero_duck_point_us, &v->speed, 0.00111111114f, 0.166666672f);
        } else if (d4 > 20.0f && d4 < 50.0f) {
            a = m->position;
            saved = v->speed;
            move_003D9548(&a, &hero_duck_point_us, &v->speed, 0.00111111114f, 0.166666672f);
            vec_sub_ba(&b, &a, &m->position);
            vec_set_length_us(&b, &b, 0.2f);
            vec_add_ab(&c, &b, &m->position);
            if (coll_line_us(&m->position, &c, 0, m, 0) != 0) {
                v->speed = saved;
            } else {
                m->position = a;
            }
        } else {
            a = m->position;
            saved2 = v->speed;
            func_L01_00445208_003D7998(&a, &hero_duck_point_us, &v->speed,
                              rand_range_us(0.5f, 1.0f) * 0.000277777785f,
                              rand_range_us(0.5f, 1.0f) * 0.000277777785f,
                              rand_range_us(3.0f, 6.0f) * NTSC_FRAME_TIME);
            vec_sub_ba(&b, &a, &m->position);
            vec_set_length_us(&b, &b, 0.2f);
            vec_add_ab(&c, &b, &m->position);
            if (coll_line_us(&m->position, &c, 0, m, 0) != 0) {
                v->speed = saved2;
            } else {
                m->position = a;
            }
        }
        if (!(sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m))) {
            h = v->home;
            if (h != 0 && h->state != 0xFE && h->state != 0xFD) {
                angle_approach(&m->rotation.z, fast_atan2_us(h->position.x - m->position.x, h->position.y - m->position.y), &v->turn, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
            } else if (vec_distance_us(&m->position, &hero_duck_point_us) < 0.1f) {
                vec_add_ab(&a, &m->position, (u8 *)hero_moby[0] + 0xC0);
                angle_approach(&m->rotation.z, fast_atan2_us(a.x - m->position.x, a.y - m->position.y), &v->turn, (DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME, 0);
            } else {
                angle_approach(&m->rotation.z, fast_atan2_us(hero_duck_point_us.x - m->position.x, hero_duck_point_us.y - m->position.y), &v->turn, DEG_TO_RAD(0.25f), DEG_TO_RAD(0.25f), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, 0);
            }
        }
        break;
    case 5:
        break;
    }

    if (!(sphere_gravity_mode() || ((s32 (*)(void *))gravity_turns_check)(m)) && v != 0 && v->synced != 0) {
        v->synced = 0;
        m->mode_flags &= ~0x100;
        m->matrix[0] = hero_us.body_moby->matrix[0];
        m->matrix[1] = hero_us.body_moby->matrix[1];
        m->matrix[2] = hero_us.body_moby->matrix[2];
    }
    draw_callback2_add((void (*)(u8 *))qwack_duck_v5_glow_draw, m);
}
/* localdecomp:end func_L01_003D7998 */
