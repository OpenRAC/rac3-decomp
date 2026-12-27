#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/render/lock_on_draw_sprites_pal.h"
#include "pvars/shared_moby.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0033D2B8 */
extern f32 counter_spin_rate_degrees;
extern f32 rand_angle(void);
extern f32 angle_add(f32, f32);
extern void quat_from_axis_rotation(u8 *, s32, f32);
extern void joint_layer_hook(struct Moby *, s32, struct MobyCounterSpinVars *);

/* Spins a moby about its vertical axis at a rate set in degrees per second, while turning one of
   its joints the opposite way at twice that rate. */
void moby_counter_spin_update(struct Moby *moby) {
    struct MobyCounterSpinVars *vars = moby->pvar;
    f32 step;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->metal_dist = 0x20;
        vars->layer.rotation.x = rand_angle();
        joint_layer_hook(moby, 1, vars);
        break;
    case 1:
        step = counter_spin_rate_degrees * 0.01745329238474369f * 0.020000001415610313f;
        moby->rotation.z = angle_add(moby->rotation.z, step);
        vars->layer.rotation.x = angle_add(vars->layer.rotation.x, step * -2.0f);
        quat_from_axis_rotation(&vars->layer.layer.transform, 2, vars->layer.rotation.x);
        break;
    }
}
/* localdecomp:end func_L01_0033D2B8 */

/* localdecomp:start func_L01_0033D390 */
/* Does nothing. */
void moby_empty_update_5(void) {

}
/* localdecomp:end func_L01_0033D390 */

/* localdecomp:start func_L01_0033D398 */
#include "vu0.h"


typedef struct {
    vu0_q unk_00;
    void *source;
    s32 flags;
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    f32 amount;
    s32 unk_20;
    u8 pad24[0xC];
} ArcWeaponDamage;


extern struct WeaponArcs weapon_arcs_0033D398[];
extern vu0_v4 D_L01_001E18A0 __attribute__((section(".sdata")));
extern u8 arc_weapon_muzzle_position;
extern vu0_v4 camera_position;
extern struct Hero hero;
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 arc_weapon_timer;
__asm__(".extern D_L01_001DCFDC, 4");
extern u8 D_001425D2[];
extern struct WeaponRow weapon_table_l01[];
extern void moby_point_position(void *, s32, void *);
extern void hero_change_state(s32, s32);
extern f32 vec_distance(void *, void *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void hero_fire_anim(s32);
extern s32 timer_tick(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void damage_queue(void *, void *);
extern void weapon_arc_start(void *, struct Moby *, s32);
extern void weapon_arcs_update(void *);
extern void draw_callback_add(void *, void *);
extern void arc_weapon_muzzle_draw(void *);

/* Per-frame update of the moby for weapon item 18. Draws a reticle on the hero's target; on the
   fire button waits a short delay, queues the weapon row's damage on the target and starts three
   energy arcs to it, then waits out a cooldown. */
void arc_weapon_update(struct Moby *weapon) {
    vu0_v4 direction;
    vu0_v4 muzzle_pos;
    vu0_v4 target_pos;
    ArcWeaponDamage damage;
    s32 i;
    f32 distance_fraction;

    *(vu0_q *)&direction = 0;
    if (weapon->state == 0) {
        for (i = 2; i >= 0; i--) {
            weapon_arcs_0033D398[i].weapon = 0;
        }
        weapon->state = 1;
    }
    moby_point_position(weapon, 1, &D_L01_001E18A0);
    moby_point_position(weapon, 0, &arc_weapon_muzzle_position);
    if (hero.state == 1) {
        hero_change_state(0x1D, 1);
    }
    moby_point_position(weapon, 0, &muzzle_pos);
    switch (weapon->state) {
    case 0:
        weapon->state = 1;
        /* fall through */
    case 1:
        if (hero.no_firing == 0) {
            if (hero.arc_target != 0) {
                distance_fraction = vec_distance(&camera_position, &hero.arc_target->position) / 50.0f;
                target_pos = hero.arc_target->position;
                reticle_marker_add(0, weapon, 0xFF0FFF0F, &target_pos, 0x26, -1, 4, fabs_asm(0.9f - distance_fraction * 0.65f), 0.0f, 90.0f, 0.5f,
                                  0.5f, 40.0f, 40.0f);
                __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(direction) : "m"(hero.arc_target->position), "m"(muzzle_pos) : "vf1", "vf2");
            }
            if ((hero_pad->pressed & hero.item_slots[0].fire_button) != 0 && hero.arc_target != 0) {
                if (hero.ground_frames != 0) {
                    arc_weapon_timer = 10;
                } else {
                    arc_weapon_timer = 3;
                }
                weapon->state = 2;
                hero_fire_anim(-1);
            }
        }
        break;
    case 2:
        if (timer_tick(&arc_weapon_timer) != 0) {
            damage.flags = 0x10000;
            damage.unk_20 = 1;
            *(vu0_q *)&damage = *(vu0_q *)&direction;
            damage.amount = (weapon_table_l01 + D_001425D2[0])->damage;
            damage.source = weapon;
            hero.anim_rate = 0.0f;
            set_vector_length_xy(&damage, &damage, 1.0f);
            ((vu0_v4 *) &damage)->z = 1.0f;
            ((vu0_v4 *) &damage)->w = 5627.9248f;
            damage.unk_19 = 2;
            damage.oclass = *(u16 *)&weapon->oclass;
            damage.unk_18 = 3;
            damage_queue(hero.arc_target, &damage);
            weapon->state = 3;
            if (hero.ground_frames != 0) {
                arc_weapon_timer = 12;
                weapon_arc_start(weapon, hero.arc_target, 6);
                weapon_arc_start(weapon, hero.arc_target, 6);
                weapon_arc_start(weapon, hero.arc_target, 6);
            } else {
                arc_weapon_timer = 2;
                weapon_arc_start(weapon, hero.arc_target, 2);
                weapon_arc_start(weapon, hero.arc_target, 2);
                weapon_arc_start(weapon, hero.arc_target, 2);
            }
            hero.arc_target = 0;
        }
        break;
    case 3:
        if (timer_tick(&arc_weapon_timer) != 0) {
            hero.anim_rate = 1.0f;
            arc_weapon_timer = 6;
            weapon->state = 4;
        }
        break;
    case 4:
        if (timer_tick(&arc_weapon_timer) != 0) {
            weapon->state = 1;
        }
        break;
    }
    weapon_arcs_update(weapon);
    draw_callback_add(arc_weapon_muzzle_draw, weapon);
}
/* localdecomp:end func_L01_0033D398 */

/* localdecomp:start func_L01_0033D780 */
extern f32 arc_weapon_glow_phase;
__asm__(".extern D_L01_001DD010, 4");
extern f32 fast_cos(f32);
extern s32 colour_lerp(f32, s32, s32);
extern void electric_arcs_draw_l01(void *);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);

/* Draw callback for the weapon: pulses a three-layer glow at its muzzle point and draws its
   energy arcs. */
void arc_weapon_muzzle_draw(void *weapon) {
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
    electric_arcs_draw_l01(weapon);
    fx_billboard(&arc_weapon_muzzle_position, 0x31, mid_color, 1, mid_size, 0.125f, 0.0f);
    fx_billboard(&arc_weapon_muzzle_position, 0x31, inner_color, 1, inner_size, 0.124f, 0.0f);
    fx_billboard(&arc_weapon_muzzle_position, 0xB, outer_color, 1, outer_size, 0.123f, 0.0f);
}
/* localdecomp:end func_L01_0033D780 */

/* localdecomp:start func_L01_0033D940 */
#include "vu0.h"


extern struct WeaponArcs weapon_arcs_0033D940[];
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 *moby_damage_record(void *);
extern void moby_gravity_up(void *, void *, s32);
extern void vec_scale(void *, void *, f32);

/* Starts an energy arc in the first of three free slots, from the weapon (key) to the target
   (parent), reaching it after the given number of frames. Orbit angles, spin speeds and radii
   are random; the end point is the target's position, raised when it has a damage record. */
void weapon_arc_start(void *weapon, struct Moby *target, s32 travel_frames) {
    s32 i;
    vu0_v4 up;
    struct WeaponArcs *arcs = weapon_arcs_0033D940;

    for (i = 0; i < 3; i++) {
        struct WeaponArcs *arc = &arcs[i];
        struct DamageRecord *damage_record;
        vu0_v4 *zero = (vu0_v4 *)&arc_weapon_muzzle_position;

        if (arc->weapon != 0) {
            continue;
        }
        arc->weapon = weapon;
        arc->start = *zero;
        arc->unk_40 = rand_range(-3.1415927f, 3.1415927f);
        arc->unk_44 = rand_range(-3.1415927f, 3.1415927f);
        arc->unk_48 = rand_range(-3.1415927f, 3.1415927f);
        arc->unk_64 = rand_range(-3.1415927f, 3.1415927f);
        arc->unk_68 = rand_range(-3.1415927f, 3.1415927f);
        arc->unk_6C = rand_range(-3.1415927f, 3.1415927f);
        arc->unk_4C = rand_range_signed(0.001f, 0.005f);
        arc->unk_50 = rand_range_signed(0.001f, 0.005f);
        arc->unk_54 = rand_range_signed(0.001f, 0.005f);
        arc->unk_70 = rand_range_signed(0.001f, 0.005f);
        arc->unk_74 = rand_range_signed(0.001f, 0.005f);
        arc->unk_78 = rand_range_signed(0.001f, 0.005f);
        arc->unk_58 = rand_range(3.25f, 4.75f) * 0.5f;
        arc->unk_5C = rand_range(3.25f, 4.75f) * 0.5f;
        arc->unk_60 = rand_range(3.25f, 4.75f) * 0.5f;
        arc->unk_7C = rand_range(3.25f, 4.75f) * 0.5f;
        arc->unk_80 = rand_range(3.25f, 4.75f) * 0.5f;
        arc->unk_84 = rand_range(3.25f, 4.75f) * 0.5f;
        arc->timer = travel_frames;
        qzero((&arc->start_offset));
        arc->duration = travel_frames;
        qzero((&arc->end_offset));
        arc->linger_frames = 0xC;
        arc->target = target;
        arc->arrived = 0;
        damage_record = moby_damage_record(target);
        if (damage_record != 0) {
            moby_gravity_up(target, &up, 1);
            vec_scale(&up, &up, damage_record->aim_height);
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(arc->pos) : "m"(up), "m"(target->position) : "vf1", "vf2");
        } else {
            arc->pos = target->position;
        }
        return;
    }
}
/* localdecomp:end func_L01_0033D940 */

/* localdecomp:start func_L01_0033DBE8 */
#include "vu0.h"


extern struct WeaponArcs weapon_arcs_0033DBE8[];
extern u8 arc_weapon_muzzle_position_0033DBE8;
extern f32 fast_sin(f32);
extern void moby_gravity_up_0033DBE8(void *, void *, s32);
extern void vec3_lerp(void *, void *, void *, f32);

/* Advances the weapon's energy arcs: keeps their start on the muzzle, spins their two orbit
   offsets (twice as fast while still traveling) and moves their end toward the target. An arc
   that has arrived lingers for a few frames and then frees its slot. */
void weapon_arcs_update(void *weapon) {
    s32 i;
    vu0_v4 up;
    vu0_v4 *zero = (vu0_v4 *)&arc_weapon_muzzle_position_0033DBE8;
    struct WeaponArcs *arcs = weapon_arcs_0033DBE8;

    for (i = 0; i < 3; i++) {
        struct WeaponArcs *arc = &arcs[i];

        if (arc->weapon != weapon) {
            continue;
        }
        arc->start = *zero;
        if (arc->timer != 0) {
            arc->unk_40 = angle_add(arc->unk_40, arc->unk_4C * 100.0f);
            arc->unk_44 = angle_add(arc->unk_44, arc->unk_50 * 100.0f);
            arc->unk_48 = angle_add(arc->unk_48, arc->unk_54 * 100.0f);
            arc->unk_64 = angle_add(arc->unk_64, arc->unk_70 * 100.0f);
            arc->unk_68 = angle_add(arc->unk_68, arc->unk_74 * 100.0f);
            arc->unk_6C = angle_add(arc->unk_6C, arc->unk_78 * 100.0f);
        } else {
            arc->unk_40 = angle_add(arc->unk_40, arc->unk_4C * 50.0f);
            arc->unk_44 = angle_add(arc->unk_44, arc->unk_50 * 50.0f);
            arc->unk_48 = angle_add(arc->unk_48, arc->unk_54 * 50.0f);
            arc->unk_64 = angle_add(arc->unk_64, arc->unk_70 * 50.0f);
            arc->unk_68 = angle_add(arc->unk_68, arc->unk_74 * 50.0f);
            arc->unk_6C = angle_add(arc->unk_6C, arc->unk_78 * 50.0f);
        }
        arc->start_offset = fast_cos(arc->unk_40) * arc->unk_58;
        arc->unk_04 = fast_sin(arc->unk_44) * arc->unk_5C;
        arc->unk_08 = -fast_sin(arc->unk_48) * arc->unk_60;
        arc->end_offset = fast_cos(arc->unk_64) * arc->unk_7C;
        arc->unk_14 = fast_sin(arc->unk_68) * arc->unk_80;
        arc->unk_18 = -fast_sin(arc->unk_6C) * arc->unk_84;
        if (arc->target != 0) {
            struct DamageRecord *damage_record = moby_damage_record(arc->target);

            if (damage_record != 0) {
                moby_gravity_up_0033DBE8(arc->target, &up, 1);
                vec_scale(&up, &up, damage_record->aim_height);
                __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(arc->pos) : "m"(up), "m"(((struct Moby *)arc->target)->position) : "vf1", "vf2");
            } else {
                arc->pos = ((struct Moby *)arc->target)->position;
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

extern struct WeaponArcs weapon_arcs[];
extern void electric_arc_draw_l01(void *a, struct WeaponArcs *b);
extern void fx_billboard(void *o, s32 a1, s32 a2, s32 a3, f32 f12, f32 f13, f32 f14);
extern f32 rand_range(f32 a, f32 b);

/* Draws every energy arc belonging to the weapon, with a flickering three-layer glow at the head
   of each one that has not arrived yet. */
void electric_arcs_draw_l01(void *weapon) {
    s32 i;

    for (i = 0; i < 3; i++) {
        struct WeaponArcs *arc = &weapon_arcs[i];

        if (arc->weapon == weapon) {
            electric_arc_draw_l01(weapon, arc);
            if (arc->timer == 0) {
                fx_billboard((&arc->pos), 0x31, 0x3F007F00, 1, rand_range(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                fx_billboard((&arc->pos), 0x31, 0x5F7F7F7F, 1, rand_range(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                fx_billboard((&arc->pos), 0xB, 0x10003F00, 1, rand_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_0033DED0 */
