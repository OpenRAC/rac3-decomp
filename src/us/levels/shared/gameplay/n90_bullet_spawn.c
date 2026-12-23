#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00385228 (src/levels/shared/L01_0037EFC8.c). */
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "structs/weapon.h"
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
#include "vu0.h"
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern void target_mark_draw(void *, void *, s32);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
typedef struct {
    s32 w[0x2900 / 4];
} GsBufferAddresses;
extern GsBufferAddresses hero_us;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern void aim_bend_to_point(void *out, void *from, f32 speed, f32 range, f32 max_angle);
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/weapon.h"
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00384068 */
#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_00385228 __attribute__((mode(TI)));
typedef struct {
    s32 index;          /* 0x00 */
    u8 pad_4[0xC];
    s32 unk_10;
    s32 a14;
    s32 a18;
    void *target;       /* 0x1C */
    f32 vel[3];         /* 0x20 */
    f32 speed;          /* 0x2C */
    s32 shadow;         /* 0x30 */
    s32 ticks;          /* 0x34 */
    f32 inv_ticks;      /* 0x38 */
    s32 unk_3C;
    f32 unk_40;
} Vars_00385228;
typedef struct {
    u8 pad_0[0x10];
    Q_00385228 position;
    u8 state;
    u8 pad_21[3];
    u8 *pclass;
    u8 pad_28[4];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 draw_dist;
    u16 h34;
    u8 pad_36[0x68 - 0x36];
    u8 *pvar;
    u8 pad_6C[0xAA - 0x6C];
    s16 oclass;
    u8 pad_AC[0xB8 - 0xAC];
    void *owner;
    u8 pad_BC[0xD0 - 0xBC];
    Q_00385228 d0;
} Moby_00385228;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern Q_00385228 hero_position_us;
extern f32 n90_bullet_scale_us;
extern s32 n90_tail_next_slot_us, shock_cannon_ribbon_end_width;
__asm__(".extern D_L01_001DDDD0, 4");
__asm__(".extern D_L01_001DDDD4, 4");
__asm__(".extern D_L01_001DDDD8, 4");
extern void func_00388830(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern void target_mark_draw(void *, void *, s32);
extern void aim_bend_to_point(void *, void *, f32, f32, f32);
extern u8 *func_0037E0B8(void *);
extern s32 entity_slot_is_held(s32, s32);
extern void func_003BD360(void *);
extern s32 projectile_curve_acquire(void *, f32, f32, f32, s32);
extern void n90_bullet_tail_record_us(void *);
extern void draw_callback_add(void *, void *);
extern void func_003C26C8(void *);
Moby_00385228 *n90_bullet_spawn_us(Q_00385228 *position, Moby_00385228 *owner, Moby_00385228 *target)
{
    Q_00385228 temp;
    Moby_00385228 *moby = (Moby_00385228 *)func_003BCFB0(0x1881, 0x80);
    Vars_00385228 *vars;
    f32 speed;
    s32 ticks;
    GsBufferAddresses *h;
    u8 *hit;
    if (moby) {
        vars = (Vars_00385228 *)moby->pvar;
        moby->b30 = 255;
        moby->h34 = 0x100;
        moby->draw_dist = 255;
        moby->b31 = 1;
        moby->owner = owner;
        moby->state = 0;
        vars->unk_3C = 0;
        h = &hero_us;
        speed = (weapon_table_l01_us + item_weapon_rows_us[0x2F])->shot_speed * 0.0166666675f;
        if (((s16 *)h->w)[0x2874 / 2] == 1) {
            func_00388830(vars->vel, &owner->d0, -speed);
            moby->position = *position;
        } else if (target) {
            target_mark_draw(&temp, target, 0);
            vec_sub_ab(vars->vel, &temp, position);
            func_00388830(vars->vel, vars->vel, speed);
            moby->position = *position;
        } else {
            if (h->w[0x16B0 / 4]) {
                aim_bend_to_point(vars->vel, position, speed, 35.0f, 1.3962634f);
            } else {
                func_00388830(vars->vel, &h->w[0x6F0 / 4], speed);
            }
            moby->position = *position;
        }
        ticks = (s32)(30.0f / speed) + 30;
        vars->speed = speed;
        vars->ticks = ticks;
        vars->inv_ticks = 1.0f / ticks;
        moby->scale = *(f32 *)(moby->pclass + 0x24) * n90_bullet_scale_us;
        moby->state = 0;
        vars->target = target;
        if (target) {
            hit = func_0037E0B8(target);
            if (hit) *(u16 *)(hit + 0x1E) |= 0x80;
        }
        vars->unk_40 = 1.0f;
        vars->a14 = *(s16 *)(owner->pvar + 0x5A);
        vars->a18 = owner->oclass;
        if (!entity_slot_is_held(vars->a18, vars->a14)) {
            func_003BD360(moby);
            return 0;
        }
        vars->unk_10 = 0;
        shock_cannon_ribbon_end_width = 0;
        if ((u32)n90_tail_next_slot_us >= 16) n90_tail_next_slot_us = 0;
        vars->index = n90_tail_next_slot_us;
        n90_tail_next_slot_us = n90_tail_next_slot_us + 1;
        if (n90_tail_next_slot_us >= 16) n90_tail_next_slot_us = 0;
        temp = moby->position;
        moby->position = hero_position_us;
        vars->shadow = projectile_curve_acquire(moby, 1.0f, 1.0f, 1.0f, 0);
        moby->position = temp;
        draw_callback_add(n90_bullet_tail_record_us, moby);
        func_003C26C8(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_00384068 */
