#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
typedef struct {
    vu0_q velocity;
    f32 roll;
    s32 bounces;
    s32 gun;
    f32 damage;
    s32 life;
    s32 tracer;
    f32 flown;
    s32 shadow;
} N60BulletVars;

/* localdecomp:start func_L01_0035B390 */
#include "vu0.h"
extern struct ItemWeaponRows item_weapon_rows_us;
extern struct WeaponRow weapon_table_l01_us[];
extern struct CollResult coll_result_us;
/* Updates an N60 Storm bullet. In flight it moves, ends on leaving the level or after too many
   frames, and damages what it hits; from the gun's second level it also shocks enemies and crates
   and ricochets off everything else. It then queues the bullet and its trail for drawing when in
   view. */
void n60_bullet_update_us(struct Moby *m) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void n60_bullet_remove(char *);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void vec_scale_us(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern void weapon_shock_mod_us(void *, s32, void *);
    extern void ball_damage_us(void *, s32, void *, void *, f32);
    extern void n60_bullet_glance_us(void *);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
        s32, s32, s32, s32, s32, s32, s32, s32);
    extern s32 sphere_frustum_classify_us(void *, f32);
    extern void draw_callback_add(void (*)(u8 *), void *);
    extern void n60_bullet_draw(u8 *);
    extern void n60_bullet_ember_trail_us(void *, void *, void *);
    extern void n60_bullet_sprite_trail_us(void *, void *, void *);
    vu0_v4 old, temp;
    union { N60DamageInfo damage; vu0_v4 current; } shared;
    struct N60BulletVars *v = m->pvar;
    struct Moby *hit;
    if (hero_ground_carry_check()) vec_copy_unless_flag(&m->position, &m->position);
    switch (m->state) {
    case 0:
        old = m->position;
        projectile_curve_update(v->curve_slot, v, 0);
        vec_add_ab(&m->position, v, &m->position);
        if (m->position.x < 2.0f || m->position.x > 1021.0f ||
            m->position.y < 2.0f || m->position.y > 1021.0f ||
            m->position.z < 2.0f || m->position.z > 1021.0f) n60_bullet_remove((char *)m);
        v->age++;
        if (coll_line_us(&old, &m->position, 0, m, 0)) {
            if (((struct WeaponRow *)(item_weapon_rows_us.player * 0xF0 + (s32)weapon_table_l01_us))->level == 0) {
                *(vu0_q *)&m->position = *(vu0_q *)&coll_result_us.pos;
                m->state = 1;
                temp = v->velocity;
                vec_scale_us(&temp, &temp, 0.5f);
                temp.w = 5627.9248046875f;
                damage_info_fill(&shared.damage, m, v->life, v->damage, &temp);
                shared.damage.gun = v->gun;
                shared.damage.flag = 1;
                shared.damage.cls = m->oclass;
                shared.damage.kind = 0;
                hit = coll_result_us.moby;
                if (hit && (hit->oclass == 0x18BE || hit->oclass == 0 || (u8 *)hit == (u8 *)v->gun)) goto contact_done;
                if (hit) {
                    ball_damage_us(&coll_result_us.pos, 0, m, &shared.damage, 1.0f);
                } else {
                    ball_damage_us(&coll_result_us.pos, 0, m, &shared.damage, 0.6f);
                }
                goto collision_end;
            } else {
                m->state = 1;
                temp = v->velocity;
                vec_scale_us(&temp, &temp, 0.5f);
                temp.w = 5627.9248046875f;
                damage_info_fill(&shared.damage, m, v->life, v->damage, &temp);
                shared.damage.gun = v->gun;
                shared.damage.flag = 1;
                shared.damage.cls = (u16)m->oclass;
                shared.damage.kind = 0;
                {
                struct Moby *hit2 = (u8 *)coll_result_us.moby;
                if (hit2 && (hit2->oclass == 0x18BE || hit2->oclass == 0 || hit2 == (u8 *)v->gun)) goto contact_done;
                if (hit2 && (((u8 *)hit2->pclass && hit2->pclass->kind == 5) || moby_is_class_500_to_540_us(hit2) ||
                    ((u8 *)coll_result_us.moby && ((struct Moby *)coll_result_us.moby)->pclass && (*(u8 **)&((struct Moby *)(u8 *)coll_result_us.moby)->pclass)[0x46] == 0x16) ||
                    *(s16 *)&((struct Moby *)(u8 *)coll_result_us.moby)->oclass == 0x61C)) {
                    weapon_shock_mod_us((u8 *)coll_result_us.moby, 0x2F, m);
                    ball_damage_us(&coll_result_us.pos, 0, m, &shared.damage, 1.0f);
                    goto collision_end;
                }
                goto bounce;
                }
            }
        bounce:
            *(vu0_q *)&m->position = *(vu0_q *)&coll_result_us.pos;
            n60_bullet_glance_us(&m->position);
            vec_reflect(v, v, &coll_result_us.normal);
        contact_done:
            vec_add_ab(&m->position, v, &m->position);
            m->state = 0;
        }
    collision_end:
        if (((struct WeaponRow *)((s32)item_weapon_rows_us.player * 0xF0 + (s32)weapon_table_l01_us))->level == 0 && v->age >= 31) {
            n60_bullet_glance_us(&m->position);
            n60_bullet_remove((char *)m);
        }
        if (((struct WeaponRow *)((s32)item_weapon_rows_us.player * 0xF0 + (s32)weapon_table_l01_us))->level != 0 && v->age >= 46) {
            n60_bullet_glance_us(&m->position);
            n60_bullet_remove((char *)m);
        }
        break;
    case 1:
        vec_set_length_us(v, v, -0.1f);
        vec_add_ba(&temp, &m->position, v);
        if (((struct WeaponRow *)((s32)item_weapon_rows_us.player * 0xF0 + (s32)weapon_table_l01_us))->level == 0) {
            explosion_spawn_us(&temp,0,5,2,2,2,0,0,0.14f,0.0f,0.0f,0.0f,
                0,1,0,0,1,0,0x01010000,0,0x00399EF7,0x93F7,0x00409FFF,0x90FF,
                0x9FFF,0x003094FF,0x7F205F7F,0x28005F7F,0x0030DFFF,1);
        }
        n60_bullet_remove((char *)m);
        break;
    }
    *(vu0_q *)&temp = *(vu0_q *)&m->position;
    temp.w = 0.5f;
    if (sphere_frustum_classify_us(&temp, 96.0f) > 0) {
        draw_callback_add(n60_bullet_draw, m);
        if (v->tracer) {
            *(vu0_q *)&shared.current = *(vu0_q *)&m->position;
            n60_bullet_ember_trail_us(m, &shared.current, &old);
        } else {
            *(vu0_q *)&shared.current = *(vu0_q *)&m->position;
            n60_bullet_sprite_trail_us(m, &shared.current, &old);
        }
    }
}
/* localdecomp:end func_L01_0035B390 */
