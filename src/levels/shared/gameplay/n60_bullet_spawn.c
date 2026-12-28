#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/gameplay/n60_bullet_spawn.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_0035BF48 */
typedef struct {
    vu0_q velocity;  /* 0x00: u a frame */
    f32 roll;       /* 0x10: a random start; n60_bullet_draw turns it */
    s32 age;        /* 0x14 */
    s32 gun;        /* 0x18: the attacker */
    f32 damage;     /* 0x1C */
    s32 life;       /* 0x20: frames */
    s32 tracer;     /* 0x24: draws the tracer */
    f32 flown;      /* 0x28: u */
    s32 curve_slot; /* 0x2C */
} N60BulletVars;

extern struct Moby *moby_spawn(s32 class, s32 vars_size);
extern f32 rand_angle(void);
extern f32 vec_length(void *);
extern void aim_bend_to_point(void *out, void *from, f32 speed, f32 range, f32 max_angle);
extern s32 projectile_curve_acquire(struct Moby *moby, s32 a1, f32 x, f32 y, f32 z);
extern void moby_sounds_stop(struct Moby *moby, s32 a1);
extern struct Hero hero;

/*
 * An N60 Storm bullet (class 0x1851) at pos with velocity, the row's damage and the gun as
 * attacker; in the aiming camera modes it bends toward the aim point.
 */
struct Moby *n60_bullet_spawn(s32 gun, vu0_q *pos, vu0_q *velocity, f32 damage, s32 life, s32 tracer, f32 size)
{
    struct Moby *bullet = moby_spawn(0x1851, 0x80);
    struct N60BulletVars *vars;

    if (bullet != 0) {
        bullet->state = 0;
        bullet->draw_dist = 0xFF;
        bullet->update_dist = 0xFF;
        vars = bullet->pvar;
        *(vu0_q *)&bullet->position = *pos;
        *(vu0_q *)&vars->velocity = *velocity;
        vars->life = life;
        vars->gun = gun;
        vars->roll = rand_angle();
        vars->damage = damage;
        vars->tracer = tracer;
        vars->age = 0;
        vars->flown = 0.0f;
        /* the hero's camera mode: not the follow camera */
        if (hero.look_cam_mode != 0) {
            /* within 35 u, turned at most 80 degrees */
            aim_bend_to_point(vars, pos, vec_length(vars), 35.0f, DEG_TO_RAD(80.0f));
        }
        vars->curve_slot = projectile_curve_acquire(bullet, 0, size, 1.0f, 1.0f);
        bullet->collision = 0;
        bullet->mode_flags = (bullet->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(bullet, 1);
    }
    return bullet;
}
/* localdecomp:end func_L01_0035BF48 */

/* localdecomp:start func_L01_0035C098 */
#include "vu0.h"
extern struct ItemWeaponRows item_weapon_rows;
extern struct WeaponRow weapon_table_l01[];
extern struct CollResult coll_result;
/* Updates an N60 Storm bullet. In flight it moves, ends on leaving the level or after too many
   frames, and damages what it hits; from the gun's second level it also shocks enemies and
   crates and ricochets off everything else. It then queues the bullet and its trail for drawing
   when in view. */
void n60_bullet_update(struct Moby *bullet) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void n60_bullet_remove(struct Moby *);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 moby_is_class_500_to_540(void *);
    extern void weapon_shock_mod(void *, s32, void *);
    extern void ball_damage(void *, s32, void *, void *, f32);
    extern void n60_bullet_glance(void *);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
        s32, s32, s32, s32, s32, s32, s32, s32);
    extern s32 sphere_frustum_classify(void *, f32);
    extern void draw_callback_add(void (*)(u8 *), void *);
    extern void n60_bullet_draw(u8 *);
    extern void n60_bullet_ember_trail(void *, void *, void *);
    extern void n60_bullet_sprite_trail(void *, void *, void *);
    vu0_v4 previous_position, scratch;
    union { N60DamageInfo damage; vu0_v4 current; } shared;
    struct N60BulletVars *vars = bullet->pvar;
    struct Moby *struck;
    if (hero_ground_carry_check()) vec_copy_unless_flag(&bullet->position, &bullet->position);
    switch (bullet->state) {
    case 0:
        previous_position = bullet->position;
        projectile_curve_update(vars->curve_slot, vars, 0);
        vec_add_ab(&bullet->position, vars, &bullet->position);
        if (bullet->position.x < 2.0f || bullet->position.x > 1021.0f ||
            bullet->position.y < 2.0f || bullet->position.y > 1021.0f ||
            bullet->position.z < 2.0f || bullet->position.z > 1021.0f) n60_bullet_remove(bullet);
        vars->age++;
        if (coll_line(&previous_position, &bullet->position, 0, bullet, 0)) {
            if (((struct WeaponRow *)(item_weapon_rows.player * 0xF0 + (s32)weapon_table_l01))->level == 0) {
                *(vu0_q *)&bullet->position = *(vu0_q *)&coll_result.pos;
                bullet->state = 1;
                scratch = vars->velocity;
                vec_scale(&scratch, &scratch, 0.5f);
                /* The damage push is half the bullet's velocity. */
                scratch.w = 5627.9248046875f;
                damage_info_fill(&shared.damage, bullet, vars->life, vars->damage, &scratch);
                shared.damage.gun = vars->gun;
                shared.damage.flag = 1;
                shared.damage.cls = bullet->oclass;
                shared.damage.kind = 0;
                struck = coll_result.moby;
                if (struck && (struck->oclass == 0x18BE || struck->oclass == 0 || struck == vars->gun)) goto contact_done;
                if (struck) {
                    ball_damage(&coll_result.pos, 0, bullet, &shared.damage, 1.0f);
                } else {
                    ball_damage(&coll_result.pos, 0, bullet, &shared.damage, 0.6f);
                }
                goto collision_end;
            } else {
                bullet->state = 1;
                scratch = vars->velocity;
                vec_scale(&scratch, &scratch, 0.5f);
                scratch.w = 5627.9248046875f;
                damage_info_fill(&shared.damage, bullet, vars->life, vars->damage, &scratch);
                shared.damage.gun = vars->gun;
                shared.damage.flag = 1;
                shared.damage.cls = bullet->oclass;
                shared.damage.kind = 0;
                {
                struct Moby *struck_upgraded = coll_result.moby;
                if (struck_upgraded && (struck_upgraded->oclass == 0x18BE || struck_upgraded->oclass == 0 || struck_upgraded == vars->gun)) goto contact_done;
                if (struck_upgraded && (((u8 *)struck_upgraded->pclass && struck_upgraded->pclass->kind == 5) || moby_is_class_500_to_540(struck_upgraded) ||
                    ((u8 *)coll_result.moby && coll_result.moby->pclass && (*(u8 **)&coll_result.moby->pclass)[0x46] == 0x16) ||
                    coll_result.moby->oclass == 0x61C)) {
                    weapon_shock_mod(coll_result.moby, 0x2F, bullet);
                    ball_damage(&coll_result.pos, 0, bullet, &shared.damage, 1.0f);
                    goto collision_end;
                }
                goto bounce;
                }
            }
        bounce:
            *(vu0_q *)&bullet->position = *(vu0_q *)&coll_result.pos;
            n60_bullet_glance(&bullet->position);
            vec_reflect(vars, vars, &coll_result.normal);
        contact_done:
            vec_add_ab(&bullet->position, vars, &bullet->position);
            bullet->state = 0;
        }
    collision_end:
        if (((struct WeaponRow *)(item_weapon_rows.player * 0xF0 + (s32)weapon_table_l01))->level == 0 && vars->age >= 26) {
            n60_bullet_glance(&bullet->position);
            n60_bullet_remove(bullet);
        }
        if (((struct WeaponRow *)(item_weapon_rows.player * 0xF0 + (s32)weapon_table_l01))->level != 0 && vars->age >= 38) {
            n60_bullet_glance(&bullet->position);
            n60_bullet_remove(bullet);
        }
        break;
    case 1:
        vec_set_length(vars, vars, -0.1f);
        vec_add_ba(&scratch, &bullet->position, vars);
        if (((struct WeaponRow *)(item_weapon_rows.player * 0xF0 + (s32)weapon_table_l01))->level == 0) {
            explosion_spawn(&scratch,0,5,2,2,2,0,0,0.14f,0.0f,0.0f,0.0f,
                0,1,0,0,1,0,0x01010000,0,0x00399EF7,0x93F7,0x00409FFF,0x90FF,
                0x9FFF,0x003094FF,0x7F205F7F,0x28005F7F,0x0030DFFF,1);
        }
        n60_bullet_remove(bullet);
        break;
    }
    scratch = bullet->position;
    scratch.w = 0.5f;
    if (sphere_frustum_classify(&scratch, 96.0f) > 0) {
        draw_callback_add(n60_bullet_draw, bullet);
        if (vars->tracer) {
            shared.current = bullet->position;
            n60_bullet_ember_trail(bullet, &shared.current, &previous_position);
        } else {
            shared.current = bullet->position;
            n60_bullet_sprite_trail(bullet, &shared.current, &previous_position);
        }
    }
}
/* localdecomp:end func_L01_0035C098 */

/* localdecomp:start func_L01_0035C6B0 */
extern void projectile_curve_release(int);
extern void moby_remove(void *);
/* Removes an N60 Storm bullet, first freeing the curve slot that bends its velocity with the
   level's gravity. */
void n60_bullet_remove(struct Moby *bullet)
{
    struct N60BulletVars *vars = bullet->pvar;
    if (vars != 0) {
        projectile_curve_release(vars->curve_slot);
    }
    moby_remove(bullet);
}
/* localdecomp:end func_L01_0035C6B0 */
