#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/weapon.h"
#include "structs/enemy.h"
extern void mat4_from_mat3_us(void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);


/* localdecomp:start func_L01_0039E5D8 */


extern s32 gravity_cylinder_mode;
__asm__(".extern D_L01_001D6740, 16");
extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern s32 D_L01_001D67B0;
__asm__(".extern D_L01_001D67B0, 16");
extern s32 D_L01_001D67B0_001D67B0 __attribute__((section(".sdata")));
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern struct Hero hero_us;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");

extern u8 *moby_spawn_us(s32, s32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void duck_list_add(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void skill_point_award(s32);
extern void moby_killed_us(void *, s32, s32);
extern void moby_remove_us(void *);
extern void moby_update_bounds_us(void *);

/* Turns an enemy into a Qwack-O-Ray V4 duck: spawns the duck (class 0x189B) at the enemy's
   position, initializes it, removes the enemy and returns the duck, or 0 when no moby slot is
   free. */
u8 *qwack_duck_v4_spawn_us(struct Moby *o) {
    struct Moby *obj;
    struct QwackDuckV4Vars *p;
    struct DamageRecord *t;
    f32 tmp[16] __attribute__((aligned(16)));
    f32 f;

    obj = moby_spawn_us(0x189B, 0xC0);
    if (obj != 0) {
        obj->update_dist = 0x7F;
        obj->draw_dist = 0x7F;
        obj->in_view = 1;
        p = obj->pvar;
        obj->anim_speed = rand_range_us(0.85f, 1.15f);
        obj->mode_flags |= 0x20;
        moby_set_colour(obj, 0x40, 0x10, 0x10);
        *(vu0_q *)&obj->position = *(vu0_q *)&o->position;
        if (gravity_cylinder_mode != 0 || level_custom_gravity_us != 0) {
            mat4_from_mat3_us(&tmp, &o->matrix[0]);
            matrix_to_angles_us(&tmp, &obj->rotation);
        } else {
            qzero(&obj->rotation);
            obj->rotation.z = fast_atan2_us(obj->position.x - hero_us.pos.x, obj->position.y - hero_us.pos.y);
        }
        obj->state = 1;
        p->unk_76 = 0;
        p->unk_74 = rand_int_us(120, 300);
        p->timer_90 = 0x258;
        p->unk_94 = 15;
        p->unk_7C = 0;
        p->counter = 0;
        if (((struct WeaponRow *)(item_weapon_rows_us[0x8F] * 0xF0 + (u32)weapon_table_l01_us))->level >= 4) {
            p->unk_A4 = 1;
        } else {
            p->unk_A4 = 0;
        }
        if (level_custom_gravity_us != 0) {
            obj->state = 0xA;
        } else {
            obj->state = 4;
        }
        p->unk_00 = &p->unk_04[44];
        p->unk_39 = 1;
        obj->collision = obj->pclass->collision;
        duck_list_add(obj);
        p->timer_A8 = (rand_int_us(100, 350));
        f = 1.0f;
        if (((struct WeaponRow *)(item_weapon_rows_us[0x8F] * 0xF0 + (u32)weapon_table_l01_us))->level != 0) {
            f = 4.0f;
        }
        p->unk_88 = f;
        p->unk_80 = -1;
        t = moby_damage_record_us(o);
        if (t != 0) {
            t->weapon = 0x8F;
        }
        if (level_current_us == 5 && o->oclass == 0x19DB) {
            D_L01_001D67B0_001D67B0 = D_L01_001D67B0 + 1;
            if (D_L01_001D67B0_001D67B0 >= 0xF) {
                skill_point_award(7);
            }
        }
        if ((obj->mode_flags & 0x1000) != 0) {
            moby_killed_us(o, 0, 3);
        }
        if (t != 0 && t->life_state == 1) {
            t->life_state = 2;
        } else {
            moby_remove_us(o);
        }
        moby_update_bounds_us(obj);
    }
    return obj;
}
/* localdecomp:end func_L01_0039E5D8 */
