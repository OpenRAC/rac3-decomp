#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/gameplay/n60_bullet_spawn.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;

typedef struct {
    s32 a[12];
} AgentPodList;

/* localdecomp:start func_L01_0035BF48 */
typedef struct {
    s128 velocity;  /* 0x00: u a frame */
    f32 roll;       /* 0x10: a random start; n60_bullet_draw turns it */
    s32 age;        /* 0x14 */
    s32 gun;        /* 0x18: the attacker */
    f32 damage;     /* 0x1C */
    s32 life;       /* 0x20: frames */
    s32 tracer;     /* 0x24: draws the tracer */
    f32 flown;      /* 0x28: u */
    s32 curve_slot; /* 0x2C */
} N60BulletVars;

extern u8 *moby_spawn(s32 class, s32 vars_size);
extern f32 rand_angle(void);
extern f32 vec_length(void *);
extern void aim_bend_to_point(void *out, void *from, f32 speed, f32 range, f32 max_angle);
extern s32 projectile_curve_acquire(u8 *moby, s32 a1, f32 x, f32 y, f32 z);
extern void moby_sounds_stop(u8 *moby, s32 a1);
extern u8 hero[];

/* n60_bullet_spawn: an N60 Storm bullet (class 0x1851) at pos with velocity, the row's damage
   and the gun as attacker; in the aiming camera modes it bends toward the aim point. */
u8 *n60_bullet_spawn(s32 gun, s128 *pos, s128 *velocity, f32 damage, s32 life, s32 tracer, f32 size)
{
    u8 *bullet = moby_spawn(0x1851, 0x80);
    N60BulletVars *vars;

    if (bullet != 0) {
        bullet[0x20] = 0;
        *(u16 *)(bullet + 0x32) = 0xFF;
        bullet[0x30] = 0xFF;
        vars = *(N60BulletVars **)(bullet + 0x68);
        *(s128 *)(bullet + 0x10) = *pos;
        vars->velocity = *velocity;
        vars->life = life;
        vars->gun = gun;
        vars->roll = rand_angle();
        vars->damage = damage;
        vars->tracer = tracer;
        vars->age = 0;
        vars->flown = 0.0f;
        /* the hero's camera mode: not the follow camera */
        if (*(s32 *)(hero + 0x16B0) != 0) {
            /* within 35 u, turned at most 80 degrees */
            aim_bend_to_point(vars, pos, vec_length(vars), 35.0f, 1.3962634f);
        }
        vars->curve_slot = projectile_curve_acquire(bullet, 0, size, 1.0f, 1.0f);
        *(s32 *)(bullet + 0x98) = 0;
        *(u16 *)(bullet + 0x34) = (*(u16 *)(bullet + 0x34) | 0x41) & ~0x1000;
        moby_sounds_stop(bullet, 1);
    }
    return bullet;
}
/* localdecomp:end func_L01_0035BF48 */

/* localdecomp:start func_L01_0035C098 */
#include "vu0.h"
typedef struct { u8 pad[0x2F]; u8 player; } Hero_0035C098;
typedef struct { u8 pad; u8 flag; u8 rest[0xEE]; } N60BulletWeaponRow;
typedef struct { u8 pad[0x18]; u8 *hit; S_38C110v position; S_38C110v normal; S_38C110v extra; } N60CollisionResult;
typedef struct { s128 data; s32 gun; u8 pad[4]; u8 kind, flag; u16 cls; u8 tail[0x14]; } N60DamageInfo;
extern Hero_0035C098 item_weapon_rows;
extern N60BulletWeaponRow weapon_table_l01[];
extern N60CollisionResult coll_result;
/* Updates an N60 Storm bullet. In flight it moves, ends on leaving the level or after too many
   frames, and damages what it hits; from the gun's second level it also shocks enemies and
   crates and ricochets off everything else. It then queues the bullet and its trail for drawing
   when in view. */
void n60_bullet_update(u8 *bullet) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void n60_bullet_remove(char *);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 moby_is_class_500_to_540(void *);
    extern void func_L01_0034C9F0(void *, s32, void *);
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
    S_38C110v previous_position, scratch;
    union { N60DamageInfo damage; S_38C110v current; } shared;
    N60BulletVars *vars = *(N60BulletVars **)(bullet + 0x68);
    u8 *struck;
    if (hero_ground_carry_check()) vec_copy_unless_flag(bullet + 0x10, bullet + 0x10);
    switch (bullet[0x20]) {
    case 0:
        *(s128 *)&previous_position = *(s128 *)(bullet + 0x10);
        projectile_curve_update(vars->curve_slot, vars, 0);
        vec_add_ab(bullet + 0x10, vars, bullet + 0x10);
        if (*(f32 *)(bullet+0x10) < 2.0f || *(f32 *)(bullet+0x10) > 1021.0f ||
            *(f32 *)(bullet+0x14) < 2.0f || *(f32 *)(bullet+0x14) > 1021.0f ||
            *(f32 *)(bullet+0x18) < 2.0f || *(f32 *)(bullet+0x18) > 1021.0f) n60_bullet_remove((char *)bullet);
        vars->age++;
        if (coll_line(&previous_position, bullet+0x10, 0, bullet, 0)) {
            if (((N60BulletWeaponRow *)((s32)item_weapon_rows.player * 0xF0 + (s32)weapon_table_l01))->flag == 0) {
                *(s128 *)(bullet+0x10) = *(s128 *)&coll_result.position;
                bullet[0x20] = 1;
                *(s128 *)&scratch = vars->velocity;
                vec_scale(&scratch, &scratch, 0.5f);
                /* The damage push is half the bullet's velocity. */
                scratch.w = 5627.9248046875f;
                damage_info_fill(&shared.damage, bullet, vars->life, vars->damage, &scratch);
                shared.damage.gun = vars->gun;
                shared.damage.flag = 1;
                shared.damage.cls = *(u16 *)(bullet+0xAA);
                shared.damage.kind = 0;
                struck = coll_result.hit;
                if (struck && (*(s16 *)(struck+0xAA) == 0x18BE || *(s16 *)(struck+0xAA) == 0 || struck == (u8 *)vars->gun)) goto contact_done;
                if (struck) {
                    ball_damage(&coll_result.position, 0, bullet, &shared.damage, 1.0f);
                } else {
                    ball_damage(&coll_result.position, 0, bullet, &shared.damage, 0.6f);
                }
                goto collision_end;
            } else {
                bullet[0x20] = 1;
                *(s128 *)&scratch = vars->velocity;
                vec_scale(&scratch, &scratch, 0.5f);
                scratch.w = 5627.9248046875f;
                damage_info_fill(&shared.damage, bullet, vars->life, vars->damage, &scratch);
                shared.damage.gun = vars->gun;
                shared.damage.flag = 1;
                shared.damage.cls = *(u16 *)(bullet+0xAA);
                shared.damage.kind = 0;
                {
                u8 *struck_upgraded = coll_result.hit;
                if (struck_upgraded && (*(s16 *)(struck_upgraded+0xAA) == 0x18BE || *(s16 *)(struck_upgraded+0xAA) == 0 || struck_upgraded == (u8 *)vars->gun)) goto contact_done;
                if (struck_upgraded && ((*(u8 **)(struck_upgraded+0x24) && (*(u8 **)(struck_upgraded+0x24))[0x46] == 5) || moby_is_class_500_to_540(struck_upgraded) ||
                    (coll_result.hit && *(u8 **)(coll_result.hit+0x24) && (*(u8 **)(coll_result.hit+0x24))[0x46] == 0x16) ||
                    *(s16 *)(coll_result.hit+0xAA) == 0x61C)) {
                    func_L01_0034C9F0(coll_result.hit, 0x2F, bullet);
                    ball_damage(&coll_result.position, 0, bullet, &shared.damage, 1.0f);
                    goto collision_end;
                }
                goto bounce;
                }
            }
        bounce:
            *(s128 *)(bullet+0x10) = *(s128 *)&coll_result.position;
            n60_bullet_glance(bullet+0x10);
            vec_reflect(vars, vars, &coll_result.extra);
        contact_done:
            vec_add_ab(bullet + 0x10, vars, bullet + 0x10);
            bullet[0x20] = 0;
        }
    collision_end:
        if (((N60BulletWeaponRow *)((s32)item_weapon_rows.player * 0xF0 + (s32)weapon_table_l01))->flag == 0 && vars->age >= 26) {
            n60_bullet_glance(bullet+0x10);
            n60_bullet_remove((char *)bullet);
        }
        if (((N60BulletWeaponRow *)((s32)item_weapon_rows.player * 0xF0 + (s32)weapon_table_l01))->flag != 0 && vars->age >= 38) {
            n60_bullet_glance(bullet+0x10);
            n60_bullet_remove((char *)bullet);
        }
        break;
    case 1:
        vec_set_length(vars, vars, -0.1f);
        vec_add_ba(&scratch, bullet + 0x10, vars);
        if (((N60BulletWeaponRow *)((s32)item_weapon_rows.player * 0xF0 + (s32)weapon_table_l01))->flag == 0) {
            explosion_spawn(&scratch,0,5,2,2,2,0,0,0.14f,0.0f,0.0f,0.0f,
                0,1,0,0,1,0,0x01010000,0,0x00399EF7,0x93F7,0x00409FFF,0x90FF,
                0x9FFF,0x003094FF,0x7F205F7F,0x28005F7F,0x0030DFFF,1);
        }
        n60_bullet_remove((char *)bullet);
        break;
    }
    *(s128 *)&scratch = *(s128 *)(bullet+0x10);
    scratch.w = 0.5f;
    if (sphere_frustum_classify(&scratch, 96.0f) > 0) {
        draw_callback_add(n60_bullet_draw, bullet);
        if (vars->tracer) {
            *(s128 *)&shared.current = *(s128 *)(bullet+0x10);
            n60_bullet_ember_trail(bullet, &shared.current, &previous_position);
        } else {
            *(s128 *)&shared.current = *(s128 *)(bullet+0x10);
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
void n60_bullet_remove(char *bullet)
{
    char *vars = *(char **)(bullet + 104);
    if (vars != 0) {
        projectile_curve_release(*(int *)(vars + 44));
    }
    moby_remove(bullet);
}
/* localdecomp:end func_L01_0035C6B0 */
