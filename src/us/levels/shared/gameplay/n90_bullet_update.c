#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "structs/enemy.h"


#include "vu0.h"
#include "structs/weapon.h"
typedef vu0_v4 V_0037EFC8;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern struct { u8 pad[0x1A0]; u32 mask; } *D_001D52FC_sda;
#include "vu0.h"
#include "structs/weapon.h"
extern u8 *particle_type_textures_us[];
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
typedef vu0_v4 V_00382CF8;
extern void projectile_curve_update(s32, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec_copy_unless_flag(void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void vec_reflect(void *, void *, void *);
extern s32 fe_func_00382468(s32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void moby_remove_us(void *);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern f32 vec_length_us(void *pvar);
extern u8 *sparkle_textures_us[];
extern void fe_func_0038CE20(vu0_q *, vu0_q *, f32);
extern s32 fe_func_00382498(s32, s32);
#include "vu0.h"
#include "structs/weapon.h"
typedef vu0_v4 V_00384518;
#include "structs/weapon.h"
extern void fe_func_0038CE20(vu0_q *out, vu0_q *in, f32 scale);
extern s32 ball_damage_us(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "pvars/shared_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
extern s32 entity_slot_is_held(s32, s32);
extern void draw_callback_add(void *, void *);

/* localdecomp:start func_L01_00384338 */
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern struct CollResult D_L01_001EAA00_003854F8;
extern vu0_v4 D_L01_001E29C0_003854F8;
extern struct Hero D_001A4BE0_003854F8;
extern u8 D_L01_001D66B0_003854F8[8];
__asm__(".extern D_L01_001D66B0_003854F8, 16");

/* Update for an N90 bullet: homes on its target, damages what it hits and bounces off otherwise,
   and draws its glow and sparks. It is removed after 8 bounces or on leaving the level, and ends
   early on some mobys or when its timer runs out. */
void n90_bullet_update_us(struct Moby *m) {
    extern s32 entity_slot_is_held(s32, s32);
    extern void moby_remove_us(void *);
    extern void projectile_curve_release(s32);
    extern void projectile_curve_update(s32, void *, s32);
    extern void vec_copy_unless_flag(void *, void *);
    extern void gravity_direction_us(void *, void *, s32);
    extern s32 moby_is_dead(s32);
    extern f32 *moby_damage_record_us(s32);
    extern void moby_point_position_us(void *, s32, void *);
    extern f32 vec_length_us(void *);
    extern void fe_func_0038CE20(vu0_q *, vu0_q *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void n90_bullet_impact_us(void *, void *, s32, s32);
    extern void weapon_shock_mod_us(void *, s32, void *);
    extern s32 ball_damage_us(void *, f32, s32, void *, s32);
    extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern f32 rand_range_us(f32, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern s32 fe_func_00382468(s32);
    extern void particle_spawn_glare_us(void *, void *, s32, f32);
    extern s32 fe_func_0038CAD0(void *);
    extern void n90_bullet_fizzle_us();
    extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 rand_range_signed_us(f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void n90_bullet_remove(char *);
    extern void n90_bullet_tail_record_us(struct Moby *);
    vu0_v4 saved;
    vu0_v4 normal;
    N90BulletUpdateN90BulletVars *vars = m->pvar;
    vu0_v4 *pos;
    f32 len;
    f32 speed;

    if (!entity_slot_is_held(vars->class_id, vars->slot)) {
        moby_remove_us(m);
        projectile_curve_release(vars->shadow);
        return;
    }
    vec_copy_unless_flag(&m->position, &m->position);
    saved = m->position;
    gravity_direction_us(&m->position, &normal, 1);
    if (vars->target != 0) {
        if (vars->target[0x20] == 0xFE) {
            vars->target = 0;
        } else if (vars->target[0x20] == 0xFD) {
            vars->target = 0;
        } else if (moby_is_dead((s32)vars->target)) {
            vars->target = 0;
        } else {
            vu0_v4 dir;
            vu0_v4 lead;
            vu0_v4 point;
            struct DamageRecord *r;

            vec_sub_ba(&dir, vars->target + 0x10, &m->position);
            r = moby_damage_record_us((s32)vars->target);
            if (r != 0) {
                fe_func_0038CE20((vu0_q *)&lead, (vu0_q *)(vars->target + 0xE0), r->aim_height);
                if (((struct Moby *)vars->target)->oclass == 0x1AB8) {
                    moby_point_position_us(vars->target, 4, &point);
                    vec_sub_ab(&lead, &point, vars->target + 0x10);
                }
                vec_add_ab(&dir, &dir, &lead);
                len = vec_length_us(&dir);
            } else {
                len = vec_length_us(&dir);
            }
            if (len != 0.0f) {
                speed = vars->vel.w;
                fe_func_0038CE20((vu0_q *)&vars->vel, (vu0_q *)&dir, speed / len);
                vars->vel.w = speed;
            } else {
                vars->target = 0;
            }
        }
    }
    pos = &m->position;
    switch (m->state) {
    case 0: {
        HydraDirectDamage query;
        vu0_v4 eye;
        vu0_v4 spark;
        vu0_v4 spawn;
        struct Hero *hero;
        struct Particle *p;
        s32 n;
        s32 i;
        s32 j;
        s32 spin;
        f32 size;

        projectile_curve_update(vars->shadow, &vars->vel, 0);
        vec_add_ba(&m->position, &m->position, &vars->vel);
        query.owner = m->parent;
        query.flags = 0x10000;
        query.unk_20 = 1;
        query.damage = (weapon_table_l01_us + item_weapon_rows_us[0x2F])->damage;
        query.dir = *(vu0_q *)&vars->vel;
        vec_set_length_us(&query, &query, 1.0f);
        ((vu0_v4 *) &query.dir)->w = 5627.9248046875f;
        query.oclass = m->oclass;
        query.unk_18 = 1;
        query.unk_19 = 1;
        if (coll_line_us(&saved, pos, 0, (void *)D_001A4BE0_003854F8.body_moby, &query)) {
            if (D_L01_001EAA00_003854F8.moby == 0) {
                vars->hits++;
                vec_reflect(&vars->vel, &vars->vel, &D_L01_001EAA00_003854F8.normal);
                n90_bullet_impact_us(m, &D_L01_001EAA00_003854F8.pos, 0xF, 0);
            } else if (D_L01_001EAA00_003854F8.moby->oclass == 0x1F6) {
                m->state = 1;
                vars->target = 0;
                m->mode_flags |= 0x41;
                vars->ticks = 6;
                n90_bullet_impact_us(m, &D_L01_001EAA00_003854F8.pos, 0xA, 1);
                weapon_shock_mod_us(D_L01_001EAA00_003854F8.moby, 0x30, m->parent);
                ball_damage_us(&D_L01_001EAA00_003854F8.pos, 1.0f, 0, m, (s32)&query);
            } else if (D_L01_001EAA00_003854F8.moby->pclass != 0 && D_L01_001EAA00_003854F8.moby->pclass->kind == 5) {
                m->state = 1;
                vars->target = 0;
                m->mode_flags |= 0x41;
                vars->ticks = 6;
                n90_bullet_impact_us(m, &D_L01_001EAA00_003854F8.pos, 0xA, 1);
                weapon_shock_mod_us(D_L01_001EAA00_003854F8.moby, 0x30, m->parent);
                ball_damage_us(&D_L01_001EAA00_003854F8.pos, 1.0f, 0, m, (s32)&query);
            } else {
                vars->hits++;
                vec_reflect(&vars->vel, &vars->vel, &D_L01_001EAA00_003854F8.normal);
                n90_bullet_impact_us(m, &D_L01_001EAA00_003854F8.pos, 0xF, 0);
                ball_damage_us(&D_L01_001EAA00_003854F8.pos, 1.0f, 0, m, (s32)&query);
            }
            if (vars->hits < 2) {
                explosion_spawn_us(&D_L01_001EAA00_003854F8.pos, 0, 1, 1, 1, 1, 1, 0, 0.17f, 0.0f, 0.0f, 0.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x2040FF, 0x63FF, 0x307FFF, 0x20FF, 0x8FFF,
                                  0x2064FF, 0x7F3030FF, 0x280000FF, 0x1010FF, 0);
            }
            if (D_L01_001EAA00_003854F8.moby != (void *)D_001A4BE0_003854F8.body_moby) {
                vec_sub_ba(&eye, &D_L01_001E29C0_003854F8, &D_L01_001EAA00_003854F8.pos);
                vec_set_length_us(&eye, &eye, rand_range_us(0.1f, 0.2f));
                n = (vars->hits <= 1) ? 10 : 2;
                for (i = 0; i < n; i++) {
                    eye.x += rand_range_us(-0.05f, 0.05f);
                    eye.y += rand_range_us(-0.05f, 0.05f);
                    eye.z += rand_range_us(-0.05f, 0.05f);
                    spin = fe_func_00382498(0x19, 0x28);
                    particle_spawn_glare_us(&D_L01_001EAA00_003854F8.pos, &eye, spin, 0.004055555909872055f);
                }
            }
        } else if (fe_func_0038CAD0(&vars->ticks)) {
            n90_bullet_fizzle_us(m, pos);
            m->state = 1;
            vars->target = 0;
            m->mode_flags |= 0x41;
            vars->ticks = 6;
        }
        size = 210000.0f;
        spin = fe_func_00382468(0xFF);
        p = particle_spawn_flame(pos, D_L01_001D66B0_003854F8, 2, 0x1020FF, spin, 0x40, 0x10, size, size, 0.0f, 1);
        if (p != 0) {
            p->texture = *sparkle_textures_us[0];
        }
        spin = (spin + 0x80) % 255;
        p = particle_spawn_flame(pos, D_L01_001D66B0_003854F8, 2, 0x1020FF, spin, 0x40, 0x10, size, size, 0.0f, 1);
        if (p != 0) {
            p->texture = *sparkle_textures_us[0];
        }
        spin = (spin + 0x40) % 255;
        p = particle_spawn_flame(pos, D_L01_001D66B0_003854F8, 2, 0x4F4FFF, spin, 0x30, 0x10, 126000.0078125f, 126000.0078125f, 0.0f, 1);
        if (p != 0) {
            p->texture = *sparkle_textures_us[0];
        }
        vec_sub_ba(&eye, &m->position, &saved);
        fe_func_0038CE20((vu0_q *)&eye, (vu0_q *)&eye, 0.4f);
        spark = saved;
        for (j = 0; j < 2; j++) {
            struct Particle *q;
            spin = fe_func_00382468(0xFF);
            size = rand_range_us(0.2f, 0.6f);
            spawn.x = spark.x + rand_range_signed_us(0.0f, 0.05f);
            spawn.y = spark.y + rand_range_signed_us(0.0f, 0.05f);
            spawn.z = spark.z + rand_range_signed_us(0.0f, 0.05f);
            q = particle_spawn_flame(&spawn, D_L01_001D66B0_003854F8, 0xF, 0x4080FF, spin, 0x20, 0, size * 210000.0f,
                                  size * 0.2f * 210000.0f, 0.0f, 1);
            vec_add_ab(&spark, &spark, &eye);
            if (q != 0) {
                q->texture = particle_type_textures_us[91][0];
            }
        }
        draw_callback_add(n90_bullet_tail_record_us, m);
        break;
    }
    case 1:
        if (fe_func_0038CAD0(&vars->ticks)) {
            n90_bullet_remove((char *)m);
        }
        draw_callback_add(n90_bullet_tail_record_us, m);
        break;
    }
    if (m->position.x < 2.0f || m->position.x > 1021.0f || m->position.y < 2.0f || m->position.y > 1021.0f ||
        m->position.z < 2.0f || m->position.z > 1021.0f || vars->hits >= 8) {
        n90_bullet_remove((char *)m);
    }
}
/* localdecomp:end func_L01_00384338 */
