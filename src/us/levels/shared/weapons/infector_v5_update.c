#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/pad.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_00389F58 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_0[0x50];
    /* 0x50 */ f32 rate;
    /* 0x54 */ u8 pad_54[0xF0 - 0x54];
} Row_38B280;

typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                /* 0x80 */
    u8 pad_90[0x1D8 - 0x90];
    s32 unk_1D8;                  /* 0x1D8 */
    u8 pad_1DC[0x6F0 - 0x1DC];
    vu0_v4 aim;                /* 0x6F0 */
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 unk_1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 mode;                  /* 0x16B0 */
    u8 pad_16B4[0x25C0 - 0x16B4];
    u8 *camera;                /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 unk_25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 unk_2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aiming_fire_wait;      /* 0x28BC */
} Hero_38B280;
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern u8 infector_weapon_row_us[];
extern s32 D_L01_001D673C_00389F58;
extern s32 D_L01_001E1F94_00389F58;
extern f32 D_L01_001DDF30_00389F58;
__asm__(".extern D_L01_001DDF30_00389F58, 4");
extern f32 D_L01_001DDF34_00389F58;
__asm__(".extern D_L01_001DDF34_00389F58, 4");
extern f32 D_L01_001DDF38_00389F58;
__asm__(".extern D_L01_001DDF38_00389F58, 4");
extern f32 D_L01_001DDF3C_00389F58;
__asm__(".extern D_L01_001DDF3C_00389F58, 4");
extern f32 D_L01_001DDF40_00389F58[2];
__asm__(".extern D_L01_001DDF40_00389F58, 8");
extern Skip D_L01_001DDF50_00389F58;
extern u8 D_L01_002B3D60_00389F58[];
extern Row_38B280 D_L01_002C5640_00389F58[];
extern u8 D_L01_001D66B0_00389F58[8];
extern u8 *D_L01_002212BC_00389F58[];

extern void moby_point_position_us(void *, s32, void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 timer_tick_us(void *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
extern void lob_velocity(void *out, void *in, void *target, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 throw_landing_find_us(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void hero_fire_stop(void);
extern s32 ammo_use(s32, s32);
extern void hero_fire_anim_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rumble_start(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void infecto_bomb_spawn_us(void *, void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 ammo_get(s32);
extern void rumble_stop(s32, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below_us(s32);
extern void gravity_up(void *, void *);
extern f32 rand_range_us(f32, f32);
extern s32 random_next_us(void);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern s32 timer_tick_seconds(void *);
extern void draw_callback_add(void *, void *);
extern void infector_v5_marker_draw(u8 *);

/* The Infector's V5 update: entry 0 to fire, 1 for no ammo. */
void infector_v5_update_us(InfectorGunMoby *inf)
{
    InfectorGunVars *vars = inf->vars;
    u8 *target = 0;
    vu0_v4 from;
    union { Skip skip; vu0_v4 pos; } u;
    vu0_v4 spot;
    vu0_v4 up;
    vu0_v4 at;
    s32 can_fire;
    s32 life;
    struct Particle *p;

    moby_point_position_us(inf, 0, &from);
    if (hero_us.lockon_target != 0 && ((u8 *)hero_us.lockon_target)[0x20] != 0xFE &&
        ((u8 *)hero_us.lockon_target)[0x20] != 0xFD) {
        struct DamageRecord *health = moby_damage_record_us(hero_us.lockon_target);
        if (health != 0 && 0.0f < health->health)
            target = hero_us.lockon_target;
    }
    can_fire = 1;
    if (hero_us.state == 0x1D || hero_us.state == 1) {
        if (timer_tick_us(&hero_us.aim_fire_delay) == 0)
            can_fire = 0;
    } else {
        hero_us.aim_fire_delay = 40;
        if (target == 0) {
            u.skip = D_L01_001DDF50_00389F58;
            target = gun_aim_target(&from, &hero_us.aim_matrix[3], 0.39269909262657166f, 0.7853981852531433f,
                                       11.100000381469727f, 0.0f, &at, 0, 0, 0, 0.0f, 0, &u.skip, 1, -1, 0);
        }
    }
    if (D_L01_001D673C_00389F58 != 0) {
        D_L01_001DDF30_00389F58 = 7.800000190734863f;
        D_L01_001DDF34_00389F58 = 9.999999747378752e-06f;
        D_L01_001DDF38_00389F58 = 12.0f;
        D_L01_001DDF3C_00389F58 = 10.0f;
    } else {
        D_L01_001DDF30_00389F58 = 12.0f;
        D_L01_001DDF34_00389F58 = 9.999999747378752e-06f;
        D_L01_001DDF38_00389F58 = 12.0f;
        D_L01_001DDF3C_00389F58 = 15.0f;
    }
    lob_velocity(&u.pos, &from, target, 0, D_L01_001DDF34_00389F58, D_L01_001DDF30_00389F58,
                      D_L01_001DDF3C_00389F58 * 0.0166666675f, D_L01_001DDF38_00389F58 * 0.000277777785f);
    vars->unk_24 = throw_landing_find_us(D_L01_001DDF38_00389F58 * 0.000277777785f, &from, &u.pos, vars, vars->landing,
                                  inf, 0, 0);
    if (inf->prev_seq == inf->cur_seq && (inf->anim_flags & 2))
        moby_anim_blend_flags((u8 *)inf, 1, 0, 2, 0);
    if (hero_us.gun_points_up != 0)
        vec_scale_us(&u.pos, inf->forward, -0.241666675f);
    switch (inf->phase) {
    case 0:
        inf->phase = 1;
        vars->rumble = -1;
        vars->timer = 0.0f;
    case 1:
        if ((*(Hero_38B280 *)&hero_us).unk_1D8 >= 21)
            hero_fire_stop();
        if (vars->timer == 0.0f && hero_us.no_firing == 0 &&
            (hero_pad_us->held & hero_us.item_slots[0].fire_button) && can_fire &&
            hero_us.item_slots[0].ticks >= 23) {
            if (ammo_use(-1, 1)) {
                D_L01_001E1F94_00389F58 = 1;
                hero_fire_anim_us(-1);
                moby_anim_blend_us(inf, 2, 0, 0);
                vars->rumble = rumble_start(D_L01_002B3D60_00389F58, 0);
                if (vec_length_us(&u.pos) > 0.5f)
                    vec_set_length_us(&u.pos, &u.pos, 0.366666675f);
                infecto_bomb_spawn_us(inf, &from, &u.pos);
                moby_play_sound_us(0, 0, inf);
                vars->timer = 1.0f / (D_L01_002C5640_00389F58 + infector_weapon_row_us[0])->rate;
            } else if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) || D_L01_001E1F94_00389F58 == 1) {
                moby_play_sound_us(1, 0, inf);
                D_L01_001E1F94_00389F58 = 0;
            }
            if (!((hero_pad_us->held & hero_us.item_slots[0].fire_button) && ammo_get(-1) &&
                  hero_us.firing != 0) && vars->rumble >= 0) {
                rumble_stop(vars->rumble, 0);
                vars->rumble = -1;
            }
            inf->phase = 1;
        }
        break;
    }
    if (hero_us.no_firing == 0) {
        vec_rotate_by_matrix_us(&spot, D_L01_001DDF40_00389F58, inf->matrix);
        vec_add_ab(&spot, &spot, &inf->pos);
        life = rand_int_us(10, 20);
        p = particle_spawn_sprite_us(&spot, D_L01_001D66B0_00389F58, life, 0x5A182, rand_int_us(1, 4), 0x30, 0, 52500.0f,
                              157500.0f, 0.000138888892f, 0);
        if (p != 0) {
            p->blend = rand_below_us(2) ? 0x48 : 0x44;
            p->texture = D_L01_002212BC_00389F58[0][0];
        }
        gravity_up(&hero_us.pos, &up);
        vec_set_length_us(&up, &up, rand_range_us(0.004999999888241291f, 0.014999999664723873f));
        spot.x += rand_range_us(-0.07500000298023224f, 0.07500000298023224f);
        spot.y += rand_range_us(-0.07500000298023224f, 0.07500000298023224f);
        spot.z += rand_range_us(-0.07500000298023224f, 0.07500000298023224f);
        if (random_next_us() % 12 == 0)
            particle_spawn_spark_us(&spot, &up, 0x4005A182, -1.0f, 0.0f);
    }
    timer_tick_seconds(&vars->timer);
    draw_callback_add(infector_v5_marker_draw, inf);
}
/* localdecomp:end func_L01_00389F58 */
