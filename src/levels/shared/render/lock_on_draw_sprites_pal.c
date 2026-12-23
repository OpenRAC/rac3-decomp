#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/render/lock_on_draw_sprites_pal.h"

/* localdecomp:start func_L01_0033D2B8 */
extern f32 counter_spin_rate_degrees;
extern f32 rand_angle(void);
extern f32 angle_add(f32, f32);
extern void quat_from_axis_rotation(u8 *, s32, f32);
extern void joint_layer_hook(u8 *, s32, u8 *);

/* Spins a moby about its vertical axis at a rate set in degrees per second, while turning one of
   its joints the opposite way at twice that rate. */
void moby_counter_spin_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 step;

    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        moby[0x63] = 0x20;
        *(f32 *)(vars + 0x40) = rand_angle();
        joint_layer_hook(moby, 1, vars);
        break;
    case 1:
        step = counter_spin_rate_degrees * 0.01745329238474369f * 0.020000001415610313f;
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), step);
        *(f32 *)(vars + 0x40) = angle_add(*(f32 *)(vars + 0x40), step * -2.0f);
        quat_from_axis_rotation(vars + 0x10, 2, *(f32 *)(vars + 0x40));
        break;
    }
}
/* localdecomp:end func_L01_0033D2B8 */

/* localdecomp:start func_L01_0033D390 */
/* Does nothing. */
void func_L01_0033D390(void) {

}
/* localdecomp:end func_L01_0033D390 */

/* localdecomp:start func_L01_0033D398 */
#include "vu0.h"

typedef int u128_0033D398 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0xAA - 0x21];
    u16 xAA;
} ArcWeaponMoby;

typedef struct {
    u8 pad0[0x360];
    s32 w360;
    u8 pad364[0xAC0 - 0x364];
    u8 *target;
    u8 padAC4[0xC00 - 0xAC4];
    f32 fC00;
    u8 padC04[0x1210 - 0xC04];
    s32 w1210;
    u8 pad1214[0x25C4 - 0x1214];
    s32 w25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 b25ED;
} ArcWeaponHero;

typedef struct {
    u128_0033D398 x0;
    void *source;
    s32 flags;
    u8 x18;
    u8 x19;
    u16 oclass;
    f32 amount;
    s32 x20;
    u8 pad24[0xC];
} ArcWeaponDamage;

typedef struct {
    u8 pad0[0x8C];
    s32 w8C;
    u8 pad90[0x10];
} E_0033D398;

typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0xF0 - 0x70];
} ArcWeaponRow;

extern E_0033D398 weapon_arcs_0033D398[];
extern vu0_v4 D_L01_001E18A0 __attribute__((section(".sdata")));
extern u8 arc_weapon_muzzle_position;
extern vu0_v4 camera_position;
extern ArcWeaponHero hero;
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 arc_weapon_timer;
__asm__(".extern D_L01_001DCFDC, 4");
extern u8 D_001425D2[];
extern ArcWeaponRow weapon_table_l01[];
extern void moby_point_position(void *, s32, void *);
extern void hero_change_state(s32, s32);
extern f32 vec_distance(void *, void *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void hero_fire_anim(s32);
extern s32 timer_tick(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void damage_queue(void *, void *);
extern void weapon_arc_start(void *, void *, s32);
extern void weapon_arcs_update(void *);
extern void draw_callback_add(void *, void *);
extern void func_L01_0033D780(void *);

/* Per-frame update of the moby for weapon item 18. Draws a reticle on the hero's target; on the
   fire button waits a short delay, queues the weapon row's damage on the target and starts three
   energy arcs to it, then waits out a cooldown. */
void arc_weapon_update(ArcWeaponMoby *weapon) {
    vu0_v4 direction;
    vu0_v4 muzzle_pos;
    vu0_v4 target_pos;
    ArcWeaponDamage damage;
    s32 i;
    f32 distance_fraction;

    *(u128_0033D398 *)&direction = 0;
    if (weapon->b20 == 0) {
        for (i = 2; i >= 0; i--) {
            weapon_arcs_0033D398[i].w8C = 0;
        }
        weapon->b20 = 1;
    }
    moby_point_position(weapon, 1, &D_L01_001E18A0);
    moby_point_position(weapon, 0, &arc_weapon_muzzle_position);
    if (hero.w25C4 == 1) {
        hero_change_state(0x1D, 1);
    }
    moby_point_position(weapon, 0, &muzzle_pos);
    switch (weapon->b20) {
    case 0:
        weapon->b20 = 1;
        /* fall through */
    case 1:
        if (hero.b25ED == 0) {
            if (hero.target != 0) {
                distance_fraction = vec_distance(&camera_position, hero.target + 0x10) / 50.0f;
                *(u128_0033D398 *)&target_pos = *(u128_0033D398 *)(hero.target + 0x10);
                reticle_marker_add(0, weapon, 0xFF0FFF0F, &target_pos, 0x26, -1, 4, fabs_asm(0.9f - distance_fraction * 0.65f), 0.0f, 90.0f, 0.5f,
                                  0.5f, 40.0f, 40.0f);
                __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(direction) : "m"(*(vu0_v4 *)(hero.target + 0x10)), "m"(muzzle_pos) : "vf1", "vf2");
            }
            if ((*(s32 *)(hero_pad + 0x1A4) & hero.w1210) != 0 && hero.target != 0) {
                if (hero.w360 != 0) {
                    arc_weapon_timer = 10;
                } else {
                    arc_weapon_timer = 3;
                }
                weapon->b20 = 2;
                hero_fire_anim(-1);
            }
        }
        break;
    case 2:
        if (timer_tick(&arc_weapon_timer) != 0) {
            damage.flags = 0x10000;
            damage.x20 = 1;
            *(u128_0033D398 *)&damage = *(u128_0033D398 *)&direction;
            damage.amount = (weapon_table_l01 + D_001425D2[0])->f6C;
            damage.source = weapon;
            hero.fC00 = 0.0f;
            set_vector_length_xy(&damage, &damage, 1.0f);
            ((f32 *)&damage)[2] = 1.0f;
            ((f32 *)&damage)[3] = 5627.9248f;
            damage.x19 = 2;
            damage.oclass = weapon->xAA;
            damage.x18 = 3;
            damage_queue(hero.target, &damage);
            weapon->b20 = 3;
            if (hero.w360 != 0) {
                arc_weapon_timer = 12;
                weapon_arc_start(weapon, hero.target, 6);
                weapon_arc_start(weapon, hero.target, 6);
                weapon_arc_start(weapon, hero.target, 6);
            } else {
                arc_weapon_timer = 2;
                weapon_arc_start(weapon, hero.target, 2);
                weapon_arc_start(weapon, hero.target, 2);
                weapon_arc_start(weapon, hero.target, 2);
            }
            hero.target = 0;
        }
        break;
    case 3:
        if (timer_tick(&arc_weapon_timer) != 0) {
            hero.fC00 = 1.0f;
            arc_weapon_timer = 6;
            weapon->b20 = 4;
        }
        break;
    case 4:
        if (timer_tick(&arc_weapon_timer) != 0) {
            weapon->b20 = 1;
        }
        break;
    }
    weapon_arcs_update(weapon);
    draw_callback_add(func_L01_0033D780, weapon);
}
/* localdecomp:end func_L01_0033D398 */

/* localdecomp:start func_L01_0033D780 */
extern f32 arc_weapon_glow_phase;
__asm__(".extern D_L01_001DD010, 4");
extern u8 arc_weapon_muzzle_position;
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern s32 colour_lerp(f32, s32, s32);
extern void func_L01_0033DED0(void *);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);

/* Draw callback for the weapon: pulses a three-layer glow at its muzzle point and draws its
   energy arcs. */
void func_L01_0033D780(void *weapon) {
    f32 wave;
    f32 pulse;
    f32 mid_size;
    f32 outer_size;
    f32 inner_size;
    s32 mid_color;
    s32 inner_color;
    s32 outer_color;

    arc_weapon_glow_phase = angle_add(arc_weapon_glow_phase, 0.15f);
    wave = fast_cos(arc_weapon_glow_phase);
    pulse = (wave + 1.0f) * 0.5f;
    inner_size = pulse * 0.0625f + 0.0625f;
    outer_size = pulse * 0.19999999f + 0.15f;
    mid_size = pulse * 0.125f + 0.125f;
    mid_color = colour_lerp(pulse, 0x2F007F00, 0x3F007F00);
    inner_color = colour_lerp(pulse, 0x2F7F7F7F, 0x5F7F7F7F);
    outer_color = colour_lerp(pulse, 0x10003F00, 0x10003F00);
    func_L01_0033DED0(weapon);
    fx_billboard(&arc_weapon_muzzle_position, 0x31, mid_color, 1, mid_size, 0.125f, 0.0f);
    fx_billboard(&arc_weapon_muzzle_position, 0x31, inner_color, 1, inner_size, 0.124f, 0.0f);
    fx_billboard(&arc_weapon_muzzle_position, 0xB, outer_color, 1, outer_size, 0.123f, 0.0f);
}
/* localdecomp:end func_L01_0033D780 */

/* localdecomp:start func_L01_0033D940 */
#include "vu0.h"

typedef struct {
    f32 start_offset[4];
    f32 end_offset[4];
    vu0_v4 start;
    vu0_v4 pos;
    f32 start_angle[3];
    f32 start_spin[3];
    f32 start_radius[3];
    f32 end_angle[3];
    f32 end_spin[3];
    f32 end_radius[3];
    s32 linger_frames;
    void *weapon;
    void *target;
    s32 timer;
    s32 duration;
    s32 arrived;
} WeaponArc;

extern WeaponArc weapon_arcs_0033D940[];
extern u8 arc_weapon_muzzle_position;
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 *moby_damage_record(void *);
extern void moby_gravity_up(void *, void *, s32);
extern void vec_scale(void *, void *, f32);

/* Starts an energy arc in the first of three free slots, from the weapon (key) to the target
   (parent), reaching it after the given number of frames. Orbit angles, spin speeds and radii
   are random; the end point is the target's position, raised when it has a damage record. */
void weapon_arc_start(void *weapon, void *target, s32 travel_frames) {
    s32 i;
    vu0_v4 up;
    WeaponArc *arcs = weapon_arcs_0033D940;

    for (i = 0; i < 3; i++) {
        WeaponArc *arc = &arcs[i];
        f32 *damage_record;
        vu0_v4 *zero = (vu0_v4 *)&arc_weapon_muzzle_position;

        if (arc->weapon != 0) {
            continue;
        }
        arc->weapon = weapon;
        arc->start = *zero;
        arc->start_angle[0] = rand_range(-3.1415927f, 3.1415927f);
        arc->start_angle[1] = rand_range(-3.1415927f, 3.1415927f);
        arc->start_angle[2] = rand_range(-3.1415927f, 3.1415927f);
        arc->end_angle[0] = rand_range(-3.1415927f, 3.1415927f);
        arc->end_angle[1] = rand_range(-3.1415927f, 3.1415927f);
        arc->end_angle[2] = rand_range(-3.1415927f, 3.1415927f);
        arc->start_spin[0] = rand_range_signed(0.001f, 0.005f);
        arc->start_spin[1] = rand_range_signed(0.001f, 0.005f);
        arc->start_spin[2] = rand_range_signed(0.001f, 0.005f);
        arc->end_spin[0] = rand_range_signed(0.001f, 0.005f);
        arc->end_spin[1] = rand_range_signed(0.001f, 0.005f);
        arc->end_spin[2] = rand_range_signed(0.001f, 0.005f);
        arc->start_radius[0] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->start_radius[1] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->start_radius[2] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->end_radius[0] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->end_radius[1] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->end_radius[2] = rand_range(3.25f, 4.75f) * 0.5f;
        arc->timer = travel_frames;
        qzero(arc->start_offset);
        arc->duration = travel_frames;
        qzero(arc->end_offset);
        arc->linger_frames = 0xC;
        arc->target = target;
        arc->arrived = 0;
        damage_record = moby_damage_record(target);
        if (damage_record != 0) {
            moby_gravity_up(target, &up, 1);
            vec_scale(&up, &up, damage_record[4]);
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(arc->pos) : "m"(up), "m"(*(vu0_v4 *)((u8 *)target + 0x10)) : "vf1", "vf2");
        } else {
            arc->pos = *(vu0_v4 *)((u8 *)target + 0x10);
        }
        return;
    }
}
/* localdecomp:end func_L01_0033D940 */

/* localdecomp:start func_L01_0033DBE8 */
#include "vu0.h"

typedef struct {
    f32 start_offset[4];
    f32 end_offset[4];
    vu0_v4 start;
    vu0_v4 pos;
    f32 start_angle[3];
    f32 start_spin[3];
    f32 start_radius[3];
    f32 end_angle[3];
    f32 end_spin[3];
    f32 end_radius[3];
    s32 linger_frames;
    void *weapon;
    void *target;
    s32 timer;
    s32 duration;
    s32 arrived;
} Ent_0033DBE8;

extern Ent_0033DBE8 weapon_arcs_0033DBE8[];
extern u8 arc_weapon_muzzle_position_0033DBE8;
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 *moby_damage_record(void *);
extern void moby_gravity_up_0033DBE8(void *, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern s32 timer_tick(void *);

/* Advances the weapon's energy arcs: keeps their start on the muzzle, spins their two orbit
   offsets (twice as fast while still traveling) and moves their end toward the target. An arc
   that has arrived lingers for a few frames and then frees its slot. */
void weapon_arcs_update(void *weapon) {
    s32 i;
    vu0_v4 up;
    vu0_v4 *zero = (vu0_v4 *)&arc_weapon_muzzle_position_0033DBE8;
    Ent_0033DBE8 *arcs = weapon_arcs_0033DBE8;

    for (i = 0; i < 3; i++) {
        Ent_0033DBE8 *arc = &arcs[i];

        if (arc->weapon != weapon) {
            continue;
        }
        arc->start = *zero;
        if (arc->timer != 0) {
            arc->start_angle[0] = angle_add(arc->start_angle[0], arc->start_spin[0] * 100.0f);
            arc->start_angle[1] = angle_add(arc->start_angle[1], arc->start_spin[1] * 100.0f);
            arc->start_angle[2] = angle_add(arc->start_angle[2], arc->start_spin[2] * 100.0f);
            arc->end_angle[0] = angle_add(arc->end_angle[0], arc->end_spin[0] * 100.0f);
            arc->end_angle[1] = angle_add(arc->end_angle[1], arc->end_spin[1] * 100.0f);
            arc->end_angle[2] = angle_add(arc->end_angle[2], arc->end_spin[2] * 100.0f);
        } else {
            arc->start_angle[0] = angle_add(arc->start_angle[0], arc->start_spin[0] * 50.0f);
            arc->start_angle[1] = angle_add(arc->start_angle[1], arc->start_spin[1] * 50.0f);
            arc->start_angle[2] = angle_add(arc->start_angle[2], arc->start_spin[2] * 50.0f);
            arc->end_angle[0] = angle_add(arc->end_angle[0], arc->end_spin[0] * 50.0f);
            arc->end_angle[1] = angle_add(arc->end_angle[1], arc->end_spin[1] * 50.0f);
            arc->end_angle[2] = angle_add(arc->end_angle[2], arc->end_spin[2] * 50.0f);
        }
        arc->start_offset[0] = fast_cos(arc->start_angle[0]) * arc->start_radius[0];
        arc->start_offset[1] = fast_sin(arc->start_angle[1]) * arc->start_radius[1];
        arc->start_offset[2] = -fast_sin(arc->start_angle[2]) * arc->start_radius[2];
        arc->end_offset[0] = fast_cos(arc->end_angle[0]) * arc->end_radius[0];
        arc->end_offset[1] = fast_sin(arc->end_angle[1]) * arc->end_radius[1];
        arc->end_offset[2] = -fast_sin(arc->end_angle[2]) * arc->end_radius[2];
        if (arc->target != 0) {
            f32 *damage_record = moby_damage_record(arc->target);

            if (damage_record != 0) {
                moby_gravity_up_0033DBE8(arc->target, &up, 1);
                vec_scale(&up, &up, damage_record[4]);
                __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(arc->pos) : "m"(up), "m"(*(vu0_v4 *)((u8 *)arc->target + 0x10)) : "vf1", "vf2");
            } else {
                arc->pos = *(vu0_v4 *)((u8 *)arc->target + 0x10);
            }
            vec3_lerp(&arc->pos, &arc->start, &arc->pos, 1.0f - (f32)arc->timer / (f32)arc->duration);
        }
        if (timer_tick(&arc->timer)) {
            if (arc->arrived == 0) {
                arc->arrived = 1;
            }
            if (timer_tick(&arc->linger_frames)) {
                arc->weapon = 0;
            }
        }
    }
}
/* localdecomp:end func_L01_0033DBE8 */

/* localdecomp:start func_L01_0033DED0 */
typedef struct {
    u8 pad0[0x30];
    u8 head[0x5C];
    void *weapon;
    u8 pad8[4];
    s32 arrived;
    u8 pad9[8];
} Ent_0033DED0;

extern Ent_0033DED0 weapon_arcs[];
extern void func_L01_0033E0C8(void *a, Ent_0033DED0 *b);
extern void fx_billboard(void *o, s32 a1, s32 a2, s32 a3, f32 f12, f32 f13, f32 f14);
extern f32 rand_range(f32 a, f32 b);

/* Draws every energy arc belonging to the weapon, with a flickering three-layer glow at the head
   of each one that has not arrived yet. */
void func_L01_0033DED0(void *weapon) {
    s32 i;

    for (i = 0; i < 3; i++) {
        Ent_0033DED0 *arc = &weapon_arcs[i];

        if (arc->weapon == weapon) {
            func_L01_0033E0C8(weapon, arc);
            if (arc->arrived == 0) {
                fx_billboard(arc->head, 0x31, 0x3F007F00, 1, rand_range(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                fx_billboard(arc->head, 0x31, 0x5F7F7F7F, 1, rand_range(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                fx_billboard(arc->head, 0xB, 0x10003F00, 1, rand_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_0033DED0 */
