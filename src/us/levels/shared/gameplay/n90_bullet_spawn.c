#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern void target_mark_draw(void *, void *, s32);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
typedef struct {
    s32 w[0x2900 / 4];
} GsBufferAddresses;
extern struct Hero hero_us;
extern void aim_bend_to_point(void *out, void *from, f32 speed, f32 range, f32 max_angle);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_00384068 */
#include "vu0.h"
#include "structs/weapon.h"
typedef struct {
    s32 index;          /* 0x00 */
    u8 pad_4[0xC];
    s32 unk_10;
    s32 slot;
    s32 oclass;
    void *target;       /* 0x1C */
    f32 vel[3];         /* 0x20 */
    f32 speed;          /* 0x2C */
    s32 shadow;         /* 0x30 */
    s32 ticks;          /* 0x34 */
    f32 inv_ticks;      /* 0x38 */
    s32 unk_3C;
    f32 unk_40;
} Vars;
extern vu0_q hero_position_us;
extern f32 n90_bullet_scale_us;
extern s32 n90_tail_next_slot_us, shock_cannon_ribbon_end_width;
__asm__(".extern D_L01_001DDDD0, 4");
__asm__(".extern D_L01_001DDDD4, 4");
__asm__(".extern D_L01_001DDDD8, 4");
extern void vec_set_length_us(void *, void *, f32);
extern void aim_bend_to_point(void *, void *, f32, f32, f32);
extern u8 *moby_damage_record_us(void *);
extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove_us(void *);
extern s32 projectile_curve_acquire(void *, f32, f32, f32, s32);
extern void n90_bullet_tail_record_us(void *);
extern void draw_callback_add(void *, void *);
extern void moby_update_bounds_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1E];
    /* 0x1E */ u16 unk_1E;
} N90BulletSpawnHit;

/* Spawns an N90 bullet (class 0x1881) from position, aimed along the owner, at the target or
   along the hero's aim, and gives it a slot for its tail. Returns the bullet, or 0 if none could
   be spawned or the owner's entity slot is not held. */
struct Moby *n90_bullet_spawn_us(vu0_q *position, struct Moby *owner, struct Moby *target)
{
    vu0_q temp;
    struct Moby *moby = (struct Moby *)moby_spawn_us(0x1881, 0x80);
    Vars *vars;
    f32 speed;
    s32 ticks;
    GsBufferAddresses *h;
    N90BulletSpawnHit *hit;
    if (moby) {
        vars = (Vars *)*(u8 **)&moby->pvar;
        moby->update_dist = 255;
        moby->mode_flags = 0x100;
        moby->draw_dist = 255;
        moby->in_view = 1;
        *(void **)&moby->parent = owner;
        moby->state = 0;
        vars->unk_3C = 0;
        h = &hero_us;
        speed = (weapon_table_l01_us + item_weapon_rows_us[0x2F])->shot_speed * 0.0166666675f;
        if (((s16 *)h->w)[0x2874 / 2] == 1) {
            vec_set_length_us(vars->vel, &*(vu0_q *)&owner->matrix[1], -speed);
            *(vu0_q *)&moby->position = *position;
        } else if (target) {
            target_mark_draw(&temp, target, 0);
            vec_sub_ab(vars->vel, &temp, position);
            vec_set_length_us(vars->vel, vars->vel, speed);
            *(vu0_q *)&moby->position = *position;
        } else {
            if (h->w[0x16B0 / 4]) {
                aim_bend_to_point(vars->vel, position, speed, 35.0f, 1.3962634f);
            } else {
                vec_set_length_us(vars->vel, &h->w[0x6F0 / 4], speed);
            }
            *(vu0_q *)&moby->position = *position;
        }
        ticks = (s32)(30.0f / speed) + 30;
        vars->speed = speed;
        vars->ticks = ticks;
        vars->inv_ticks = 1.0f / ticks;
        moby->scale = ((struct MobyClass *)*(u8 **)&moby->pclass)->scale * n90_bullet_scale_us;
        moby->state = 0;
        vars->target = target;
        if (target) {
            hit = moby_damage_record_us(target);
            if (hit) hit->unk_1E |= 0x80;
        }
        vars->unk_40 = 1.0f;
        vars->slot = ((struct N90BulletSpawnVars *)*(u8 **)&owner->pvar)->slot;
        vars->oclass = owner->oclass;
        if (!entity_slot_is_held(vars->oclass, vars->slot)) {
            moby_remove_us(moby);
            return 0;
        }
        vars->unk_10 = 0;
        shock_cannon_ribbon_end_width = 0;
        if ((u32)n90_tail_next_slot_us >= 16) n90_tail_next_slot_us = 0;
        vars->index = n90_tail_next_slot_us;
        n90_tail_next_slot_us = n90_tail_next_slot_us + 1;
        if (n90_tail_next_slot_us >= 16) n90_tail_next_slot_us = 0;
        temp = *(vu0_q *)&moby->position;
        *(vu0_q *)&moby->position = hero_position_us;
        vars->shadow = projectile_curve_acquire(moby, 1.0f, 1.0f, 1.0f, 0);
        *(vu0_q *)&moby->position = temp;
        draw_callback_add(n90_bullet_tail_record_us, moby);
        moby_update_bounds_us(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_00384068 */
