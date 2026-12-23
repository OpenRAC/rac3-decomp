#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0035C098 (src/levels/shared/L01_0035BF48.c). */
#include "common.h"
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
typedef struct {
    s128 velocity;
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
typedef struct { u8 pad[0x2F]; u8 player; } Hero_0035C098;
typedef struct { u8 pad; u8 flag; u8 rest[0xEE]; } N60BulletWeaponRow;
typedef struct { u8 pad[0x18]; u8 *hit; S_38C110v position; S_38C110v normal; S_38C110v extra; } N60CollisionResult;
typedef struct { s128 data; s32 gun; u8 pad[4]; u8 kind, flag; u16 cls; u8 tail[0x14]; } N60DamageInfo;
extern Hero_0035C098 item_weapon_rows_us;
extern N60BulletWeaponRow weapon_table_l01_us[];
extern N60CollisionResult coll_result_us;
void n60_bullet_update_us(u8 *m) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void n60_bullet_remove(char *);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void func_003886E8(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 func_003BF5E0(void *);
    extern void func_L01_0034BF98(void *, s32, void *);
    extern void func_003CF790(void *, s32, void *, void *, f32);
    extern void n60_bullet_glance_us(void *);
    extern void vec_reflect(void *, void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
        s32, s32, s32, s32, s32, s32, s32, s32);
    extern s32 func_003894E8(void *, f32);
    extern void draw_callback_add(void (*)(u8 *), void *);
    extern void n60_bullet_draw(u8 *);
    extern void n60_bullet_ember_trail(void *, void *, void *);
    extern void n60_bullet_sprite_trail_us(void *, void *, void *);
    S_38C110v old, temp;
    union { N60DamageInfo damage; S_38C110v current; } shared;
    N60BulletVars *v = *(N60BulletVars **)(m + 0x68);
    u8 *hit;
    if (hero_ground_carry_check()) vec_copy_unless_flag(m + 0x10, m + 0x10);
    switch (m[0x20]) {
    case 0:
        *(s128 *)&old = *(s128 *)(m + 0x10);
        projectile_curve_update(v->shadow, v, 0);
        vec_add_ab(m + 0x10, v, m + 0x10);
        if (*(f32 *)(m+0x10) < 2.0f || *(f32 *)(m+0x10) > 1021.0f ||
            *(f32 *)(m+0x14) < 2.0f || *(f32 *)(m+0x14) > 1021.0f ||
            *(f32 *)(m+0x18) < 2.0f || *(f32 *)(m+0x18) > 1021.0f) n60_bullet_remove((char *)m);
        v->bounces++;
        if (func_003CE740(&old, m+0x10, 0, m, 0)) {
            if (((N60BulletWeaponRow *)((s32)item_weapon_rows_us.player * 0xF0 + (s32)weapon_table_l01_us))->flag == 0) {
                *(s128 *)(m+0x10) = *(s128 *)&coll_result_us.position;
                m[0x20] = 1;
                *(s128 *)&temp = v->velocity;
                func_003886E8(&temp, &temp, 0.5f);
                temp.w = 5627.9248046875f;
                damage_info_fill(&shared.damage, m, v->life, v->damage, &temp);
                shared.damage.gun = v->gun;
                shared.damage.flag = 1;
                shared.damage.cls = *(u16 *)(m+0xAA);
                shared.damage.kind = 0;
                hit = coll_result_us.hit;
                if (hit && (*(s16 *)(hit+0xAA) == 0x18BE || *(s16 *)(hit+0xAA) == 0 || hit == (u8 *)v->gun)) goto contact_done;
                if (hit) {
                    func_003CF790(&coll_result_us.position, 0, m, &shared.damage, 1.0f);
                } else {
                    func_003CF790(&coll_result_us.position, 0, m, &shared.damage, 0.6f);
                }
                goto collision_end;
            } else {
                m[0x20] = 1;
                *(s128 *)&temp = v->velocity;
                func_003886E8(&temp, &temp, 0.5f);
                temp.w = 5627.9248046875f;
                damage_info_fill(&shared.damage, m, v->life, v->damage, &temp);
                shared.damage.gun = v->gun;
                shared.damage.flag = 1;
                shared.damage.cls = *(u16 *)(m+0xAA);
                shared.damage.kind = 0;
                {
                u8 *hit2 = coll_result_us.hit;
                if (hit2 && (*(s16 *)(hit2+0xAA) == 0x18BE || *(s16 *)(hit2+0xAA) == 0 || hit2 == (u8 *)v->gun)) goto contact_done;
                if (hit2 && ((*(u8 **)(hit2+0x24) && (*(u8 **)(hit2+0x24))[0x46] == 5) || func_003BF5E0(hit2) ||
                    (coll_result_us.hit && *(u8 **)(coll_result_us.hit+0x24) && (*(u8 **)(coll_result_us.hit+0x24))[0x46] == 0x16) ||
                    *(s16 *)(coll_result_us.hit+0xAA) == 0x61C)) {
                    func_L01_0034BF98(coll_result_us.hit, 0x2F, m);
                    func_003CF790(&coll_result_us.position, 0, m, &shared.damage, 1.0f);
                    goto collision_end;
                }
                goto bounce;
                }
            }
        bounce:
            *(s128 *)(m+0x10) = *(s128 *)&coll_result_us.position;
            n60_bullet_glance_us(m+0x10);
            vec_reflect(v, v, &coll_result_us.extra);
        contact_done:
            vec_add_ab(m + 0x10, v, m + 0x10);
            m[0x20] = 0;
        }
    collision_end:
        if (((N60BulletWeaponRow *)((s32)item_weapon_rows_us.player * 0xF0 + (s32)weapon_table_l01_us))->flag == 0 && v->bounces >= 31) {
            n60_bullet_glance_us(m+0x10);
            n60_bullet_remove((char *)m);
        }
        if (((N60BulletWeaponRow *)((s32)item_weapon_rows_us.player * 0xF0 + (s32)weapon_table_l01_us))->flag != 0 && v->bounces >= 46) {
            n60_bullet_glance_us(m+0x10);
            n60_bullet_remove((char *)m);
        }
        break;
    case 1:
        func_00388830(v, v, -0.1f);
        vec_add_ba(&temp, m + 0x10, v);
        if (((N60BulletWeaponRow *)((s32)item_weapon_rows_us.player * 0xF0 + (s32)weapon_table_l01_us))->flag == 0) {
            func_L01_0032FE90(&temp,0,5,2,2,2,0,0,0.14f,0.0f,0.0f,0.0f,
                0,1,0,0,1,0,0x01010000,0,0x00399EF7,0x93F7,0x00409FFF,0x90FF,
                0x9FFF,0x003094FF,0x7F205F7F,0x28005F7F,0x0030DFFF,1);
        }
        n60_bullet_remove((char *)m);
        break;
    }
    *(s128 *)&temp = *(s128 *)(m+0x10);
    temp.w = 0.5f;
    if (func_003894E8(&temp, 96.0f) > 0) {
        draw_callback_add(n60_bullet_draw, m);
        if (v->tracer) {
            *(s128 *)&shared.current = *(s128 *)(m+0x10);
            n60_bullet_ember_trail(m, &shared.current, &old);
        } else {
            *(s128 *)&shared.current = *(s128 *)(m+0x10);
            n60_bullet_sprite_trail_us(m, &shared.current, &old);
        }
    }
}
/* localdecomp:end func_L01_0035B390 */
