#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"
extern u8 item_weapon_rows_us[];
#include "vu0.h"
extern void vec_rotate_axis_us(void *, void *, void *, f32);
#include "vu0.h"
extern void moby_point_position_us(s32, s32, void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct Pad *hero_pad_us;
extern u8 item_flags_us[];
#include "vu0.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L01_0036E360 */
#include "vu0.h"
typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          /* 0x10 */
    f32 timer;                 /* 0x20 */
    s32 has_landing;                   /* 0x24 */
    s32 unk_28;                   /* 0x28 */
    s32 rumble;                /* 0x2C */
} NitroVars;
extern struct Hero hero_us;
extern s32 level_current_us;
extern u8 D_L01_001DB030;
extern s32 level_custom_gravity_us;
extern s32 D_L01_001E1DA8_0036E360;
extern f32 nitro_max_range_us;
__asm__(".extern D_L01_001DD940, 4");
extern f32 nitro_min_range_us;
__asm__(".extern D_L01_001DD944, 4");
extern f32 nitro_lob_gravity_us;
__asm__(".extern D_L01_001DD948, 4");
extern f32 nitro_lob_speed_us;
__asm__(".extern D_L01_001DD94C, 4");
extern ShockBlasterUpdateSkip disc_blade_barrel_offset_a;
extern ShockBlasterUpdateSkip D_L01_001DD968;
extern u8 nitro_rumble_pattern_us[];
extern struct WeaponRow weapon_table_l01_us[];

/* Update for the Nitro Launcher. Picks a target (lock-on or aim assist), works out the lob
   velocity and where it would land, and lobs a charge when fire is held and the cooldown is over.
   */
void nitro_update_us(struct Moby *m)
{
    extern void moby_point_position_us(s32, s32, void *);
    extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern f32 vec_distance_us(void *, void *);
    extern s32 timer_tick_us(void *);
    extern struct Moby *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
    extern void nitro_arc(void *, void *, void *, void *, f32, f32, f32, f32);
    extern s32 throw_landing_find_us(f32, void *, void *, void *, void *, void *, s32, s32);
    extern void hero_fire_stop(void);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *, s32);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void moby_185a_spawn_us(void *, void *, void *, s32, s32);
    extern void moby_play_sound_us(s32, s32, void *);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern void timer_tick_seconds(void *);
    extern void draw_callback_add(void *, void *);
    extern void nitro_marker_draw();
    NitroVars *vars = *(NitroVars **)&m->pvar;
    struct Moby *target;
    vu0_v4 pos;
    union { ShockBlasterUpdateSkip skip; vu0_v4 dir; } u;
    s32 at;
    s32 at2;
    s32 can_fire;
    u8 kind;

    moby_point_position_us((s32)m, 0, &pos);
    if (m->prev_seq == m->cur_seq && (m->anim_flags & 2))
        moby_anim_blend_flags((u8 *)m, 1, 0, 2, 0);
    target = 0;
    if ((weapon_table_l01_us + item_weapon_rows_us[0x77])->level >= 2)
        item_flags_us[0x77] |= 0x20;
    if (hero_us.lockon_target != 0 && ((u8 *)hero_us.lockon_target)[0x20] != 0xFE &&
        ((u8 *)hero_us.lockon_target)[0x20] != 0xFD) {
        struct DamageRecord *health = moby_damage_record_us(hero_us.lockon_target);
        if (health != 0 && 0.0f < health->health &&
            vec_distance_us((u8 *)hero_us.lockon_target + 0x10, &m->position) < nitro_max_range_us)
            target = hero_us.lockon_target;
    }
    kind = (weapon_table_l01_us + item_weapon_rows_us[0x77])->level;
    if (kind == 2)
        *(s16 *)&m->bangles = 3;
    else if (kind == 1)
        *(s16 *)&m->bangles = kind;
    else if (kind >= 3)
        *(s16 *)&m->bangles = 7;
    can_fire = 1;
    if (hero_us.state == 0x1D || hero_us.state == 1) {
        if (timer_tick_us(&hero_us.aim_fire_delay) == 0)
            can_fire = 0;
    } else {
        hero_us.aim_fire_delay = 0x28;
        if (target == 0) {
            u.skip = disc_blade_barrel_offset_a;
            target = gun_aim_target(&pos, &hero_us.aim_matrix[3], 0.39269909262657166f, 1.5707963705062866f,
                                       11.100000381469727f, 0.0f, &at, 0, 0, 0, 0.0f, 0, &u.skip, 1, -1, 0);
        }
    }
    if (D_L01_001DB030 != 0 && level_current_us == 5) {
        u.skip = D_L01_001DD968;
        target = gun_aim_target(&pos, &hero_us.aim_matrix[3], 0.8726646304130554f, 1.0471975803375244f,
                                   30.0f, 0.0f, &at2, 0, 0, 0, 0.0f, 0, &u.skip, 1, -1, 0);
        nitro_max_range_us = 30.0f;
        nitro_lob_speed_us = 20.0f;
    } else if (level_custom_gravity_us != 0) {
        nitro_max_range_us = 6.0f;
        nitro_lob_speed_us = 12.5f;
    } else {
        nitro_max_range_us = 12.0f;
        nitro_lob_speed_us = 12.5f;
    }
    nitro_arc(&u.dir, &pos, target, 0, nitro_min_range_us, nitro_max_range_us,
                      nitro_lob_speed_us * 0.0166666675f, nitro_lob_gravity_us * 0.000277777785f);
    vars->has_landing = throw_landing_find_us(0.00361111108f, &pos, &u.dir, vars, vars->landing, m, 0, 0);
    switch (m->state) {
    case 0:
        m->state = 1;
        vars->rumble = -1;
        vars->timer = 0.0f;
        vars->unk_28 = 0;
    case 1:
        if ((*(NitroHero *)&hero_us).unk_1D8 >= 0x15)
            hero_fire_stop();
        if (can_fire && vars->timer == 0.0f && hero_us.no_firing == 0 &&
            (hero_pad_us->held & hero_us.item_slots[0].fire_button) &&
            hero_us.item_slots[0].ticks >= 0x17) {
            if (ammo_use(-1, 1)) {
                D_L01_001E1DA8_0036E360 = 1;
                hero_fire_anim_us(-1);
                vars->rumble = rumble_start(nitro_rumble_pattern_us, 0);
                moby_anim_blend_flags((u8 *)m, 2, 0, 2, 0);
                if (target != 0 && target->oclass == 0x1A13 && D_L01_001DB030 != 0) {
                    vec_sub_ab(&u.dir, &target->position, &pos);
                    vec_set_length_us(&u.dir, &u.dir, 0.583333373f);
                    vec_rotate_axis_us(&u.dir, &u.dir, &hero_us.body_moby->matrix[1], -0.15707963705062866f);
                }
                if (D_L01_001DB030 == 0) {
                    if (vec_length_us(&u.dir) > 0.5f)
                        vec_set_length_us(&u.dir, &u.dir, 0.366666675f);
                }
                moby_185a_spawn_us(&pos, &u.dir, m, 0, 0);
                moby_play_sound_us(0, 0, m);
                vars->timer = 1.0f / (weapon_table_l01_us + item_weapon_rows_us[0x77])->shots_per_second;
            } else if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) || D_L01_001E1DA8_0036E360 == 1) {
                moby_play_sound_us(1, 0, m);
                D_L01_001E1DA8_0036E360 = 0;
            }
            if (!((hero_pad_us->held & hero_us.item_slots[0].fire_button) && ammo_get(-1) &&
                  hero_us.firing != 0) && vars->rumble >= 0) {
                rumble_stop(vars->rumble, 0);
                vars->rumble = -1;
            }
        }
        break;
    }
    timer_tick_seconds(&vars->timer);
    draw_callback_add(nitro_marker_draw, m);
}
/* localdecomp:end func_L01_0036E360 */
