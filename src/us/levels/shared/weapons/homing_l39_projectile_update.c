#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00528C08 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ ProjectileTrailEmberView *pclass;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 pad30;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u8 pad32[0x68 - 0x32];
    /* 0x68 */ VehicleShotUpdateVars *pvar;
    /* 0x6C */ u8 pad6C[0xAA - 0x6C];
    /* 0xAA */ u16 oclass;
    /* 0xAC */ u8 padAC[0xF4 - 0xAC];
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
} HomingShotMoby;
__asm__(".extern D_L39_0024CF1C, 16");
__asm__(".extern D_L39_002412AC, 16");
extern struct MpHero *mp_local_player_us;
extern s32 frame_count_mp_us;
extern struct CollResult coll_result_mp_us;
__asm__(".extern D_001D5A10_sda_00528C08, 4");
__asm__(".extern D_L39_0024AB88, 4");
__asm__(".extern D_L39_0024AB8C, 4");
__asm__(".extern D_L39_0024AB90_00528C08, 4");
extern s32 *D_001D5A10_sda_00528C08;
extern f32 homing_l39_turn_damping_us;
extern f32 homing_l39_turn_accel_us;
extern f32 D_L39_0024AB90_00528C08;
extern void vehicle_shot_l18_draw_glow(u8 *);
extern void draw_callback_add(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_spring_step(f32, f32, f32, f32, f32, f32 *);
extern f32 vec_length_xy_us(void *);
extern f32 vec_length_us(void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void projectile_trail_ember_us(HomingShotMoby *, void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void vec_set_length_us(void *, void *, f32);
extern void explosion_spawn_lod_mp(struct Moby *, void *, void *, f32, f32);
extern void moby_remove_us(void *);
extern s32 timer_tick_us(void *);

/* Steps a projectile moby: eases its scale, turns it toward its target with angle steps, moves it
 * along a direction vector, tests the path with coll_line and, on a hit, bounces the effect via
 * `explosion_spawn_lod_mp` and removes itself, or removes itself when its timer ends. */
void homing_l39_projectile_update_us(struct Moby *o) {
    VehicleShotUpdateVars *m;
    vu0_q ray[2];
    vu0_v4 v;
    HomingShotDamageInfo s;
    vu0_v4 w;
    s32 hit;
    s32 a;
    struct Moby *t;
    struct Moby *tgt;
    struct Moby *t2;
    vu0_q *src;
    vu0_v4 *pw;
    vu0_q *pos;
    f32 k;

    if (o == 0 || (m = o->pvar) == 0) {
        return;
    }
    o->scale += (o->pclass->scale - o->scale) * 0.05f;
    m->length += (1.0f - m->length) * 0.1f;
    draw_callback_add(vehicle_shot_l18_draw_glow, o);
    vec_sub_ba(&v, &m->unk_10, &o->position);
    o->rotation.z = angle_spring_step(o->rotation.z, fast_atan2_us(v.x, v.y),
                               homing_l39_turn_accel_us, homing_l39_turn_damping_us, D_L39_0024AB90_00528C08, &m->unk_3C);
    o->rotation.y = angle_spring_step(o->rotation.y, -fast_atan2_us(vec_length_xy_us(&v), v.z),
                               homing_l39_turn_accel_us, homing_l39_turn_damping_us, D_L39_0024AB90_00528C08, &m->unk_40);
    vec_sub_ab(&v, &m->unk_10, &m->pos);
    if (vec_length_us(&v) < 6.0f) {
        m->unk_44 *= vec_length_us(&v) / 6.0f;
    } else {
        m->unk_44 += 0.1f;
    }
    dir_from_angles_us(&ray[1], m->length, o->rotation.z, -o->rotation.y);
    if (o->in_view != 0 && (*D_001D5A10_sda_00528C08 < 3 || (frame_count_mp_us & 1))) {
        projectile_trail_ember_us(o, &ray[1]);
    }
    pos = &o->position;
    ray[0] = *(vu0_q *)&o->position;
    vec_add_ab(&m->pos, &m->pos, &ray[1]);
    *(vu0_q *)&o->position = m->pos;
    if (((vu0_v4 *) &o->position)->x < 0.0f || ((vu0_v4 *) &o->position)->y < 0.0f || ((vu0_v4 *) &o->position)->z < 0.0f) {
        moby_remove_us(o);
        return;
    }
    s.moby = o;
    s.unk_14 = 0x1030001;
    s.damage = m->damage;
    s.unk_20 = 1;
    s.unk_00 = ray[1];
    set_vector_length_xy_us(&s, &s, 1.0f);
    ((vu0_v4 *) &s.unk_00)->z = 1.0f;
    ((vu0_v4 *) &s.unk_00)->w = 5627.9248f;
    s.unk_18 = 3;
    s.unk_19 = 3;
    s.oclass = o->oclass;
    s.unk_28 = m->unk_60;
    a = -1;
    tgt = m->moby;
    if (mp_local_player_us != 0) {
        a = mp_local_player_us->team;
    }
    player_moby_lists_coll_on(a);
    hit = coll_line_us(ray, pos, 0, tgt, (s32)&s);
    player_moby_lists_coll_off();
    if (hit != 0) {
        t = coll_result_mp_us.moby;
        if ((t != 0 && t != m->moby && t->oclass != 0x15A5) || coll_result_mp_us.count > 0) {
            src = &*(vu0_q *)&coll_result_mp_us.pos;
            *(vu0_q *)&o->position = *src;
            dir_from_angles_us(&ray[1], m->length, o->rotation.z, -o->rotation.y);
            pw = &w;
            vec_reflect((f32 *)pw, (f32 *)&ray[1], (f32 *)&*(vu0_q *)&coll_result_mp_us.normal);
            vec_set_length_us(pw, pw, 0.0333333351f);
            k = 1.5f;
            t2 = coll_result_mp_us.moby;
            if (t2 != 0 && t2 != m->moby && t2->oclass != 0x15A5) {
                k = 2.5f;
            }
            explosion_spawn_lod_mp(m->moby, pw, pos, k, m->damage);
            moby_remove_us(o);
            return;
        }
    }
    if (timer_tick_us(m->unk_34) != 0) {
        moby_remove_us(o);
    }
}
/* localdecomp:end func_L39_00528C08 */
