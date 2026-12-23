#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L20_003F1A78 */
#include "vu0.h"

typedef struct HomingMissileVars {
    vu0_v4 v0;
    vu0_v4 v10;
    s32 i20;
    s32 i24;
    s32 snd;
    u8 *target;
    vu0_v4 hist[4];
} HomingMissileVars;

typedef struct HomingMissileHeroView {
    u8 pad0[0xD0];
    vu0_v4 vD0;
    u8 padE0[0x19E0 - 0xE0];
    u8 *p19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    u8 *p25C0;
} HomingMissileHeroView;

extern u8 sound_slots_base[];
extern HomingMissileHeroView hero;
extern vu0_v4 final_boss_zero_vector __attribute__((section(".sdata")));
extern u8 *ember_texture_list_final_boss __attribute__((section(".data")));
extern u8 *final_boss_coll_hit_moby[];
extern vu0_v4 final_boss_coll_hit_point;
extern void tyhrranoid_missile_trail_draw(void *);

extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void moby_list_coll_off(void);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void moby_remove(void *);
extern void draw_callback_add(void (*)(void *), void *);

/* Line collision test for the missile, ignoring the moby at +0xB8, with the damage record
   attached. If something is hit and the moby in `final_boss_coll_hit_moby`[0] has class 0x186D and is not in
   state 2 or 5, that moby is put into state 4. Returns non-zero on a hit. */
static __inline__ s32 collide_003F1A78(u8 *missile, void *previous_pos, void *info) {
    void *skip_moby;
    s32 hit;

    skip_moby = *(void **)(missile + 0xB8);
    moby_list_coll_on();
    hit = coll_line(previous_pos, missile + 0x10, 0, (s32)skip_moby, (s32)info);
    if (hit != 0) {
        u8 *hit_moby = final_boss_coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    moby_list_coll_off();
    return hit;
}

/* Update for a homing missile. It plays a loop sound and leaves an ember and a short trail;
   after 60 frames it steers toward its target, and it explodes with area damage when it hits
   something or is 351 frames old. */
void homing_missile_update(u8 *moby) {
    f32 joint_pos[4] __attribute__((aligned(16)));
    vu0_v4 dir;
    vu0_v4 v;
    vu0_v4 off;
    u8 damage_info[0x30];
    HomingMissileVars *pvars;
    u8 *sound_slot;
    u8 *target;
    u8 *held_gadget;
    u8 *ember;
    s32 n;
    s32 i;
    s32 hit;
    vu0_v4 *hist_entry;

    pvars = *(HomingMissileVars **)(moby + 0x68);
    if (pvars->snd == -1 || (sound_slot = sound_slots_base + (pvars->snd << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
        pvars->snd = moby_play_sound(1, 4, moby);
    }
    if (*(u16 *)(moby + 0x96) >= 0x15F) {
        if (pvars->snd != -1) {
            sound_slot = sound_slots_base + (pvars->snd << 7);
            if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                sound_stop(pvars->snd);
            }
        }
        pvars->snd = -1;
        moby_play_sound(0, 0, moby);
        explosion_spawn(moby + 0x10, 1.0f, 0, 6, 6, 6, 6, 10, 0, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    moby_point_position(moby, 0, joint_pos);
    n = rand_below(0x28);
    ember = particle_spawn_ember(joint_pos, &final_boss_zero_vector, 0x11, 0x60, 0x101010, n,
                           252000.02f, rand_range(500.0f, 1500.0f), 1.0f, 0.0f, 0.0f);
    if (ember != 0) {
        ember[2] = *ember_texture_list_final_boss;
        ember[3] = 0x44;
    }
    if (*(u16 *)(moby + 0x96) >= 0x3D) {
        target = pvars->target;
        if (target == hero.p25C0) {
            vec_sub_ab(&dir, &hero.vD0, moby + 0x10);
        } else {
            vec_sub_ab(&dir, target + 0x10, moby + 0x10);
        }
        held_gadget = hero.p19E0;
        if (held_gadget != 0 && *(s16 *)(held_gadget + 0xAA) == 0x1A17 && pvars->target == hero.p25C0
            && 0.20000002f < *(f32 *)(*(u8 **)(*(u8 **)(held_gadget + 0x68) + 0x6D0) + 0x138)) {
            vec_set_length(&off, held_gadget + 0xC0, (f32)rand_int(0xF, 0x1E));
            vec_add_ba(&v, &off, &hero.vD0);
            vec_sub_ab(&dir, &v, moby + 0x10);
        }
        v = pvars->v10;
        math_lerp_vec4(&pvars->v10, &v, &dir, 0.01f);
    }
    /* i20 is the speed mode: speed is limited to 2 a frame, and held at 1.2 when it is 1. */
    if (*(u16 *)(moby + 0x96) >= 0x3D && pvars->i20 != 0) {
        dir = pvars->v0;
        v = pvars->v10;
        math_lerp_vec4(pvars, &dir, &v, 0.005f);
        if (vec_length(pvars) > 2.0000002f) {
            vec_set_length(pvars, pvars, 2.0000002f);
        }
        if (pvars->i20 == 1) {
            vec_set_length(pvars, pvars, 1.2f);
        }
    }
    dir = *(vu0_v4 *)(moby + 0x10);
    vec_rotate_axis(pvars, pvars, &pvars->v10, 0.13962635f);
    *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(pvars), pvars->v0.z);
    *(f32 *)(moby + 0xF8) = fast_atan2(pvars->v0.x, pvars->v0.y);
    *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.13962635f);
    vec_add_ba(moby + 0x10, moby + 0x10, pvars);
    vec_set_length(&v, pvars, 1.0f);
    damage_info_fill(damage_info, moby, 1, 45.0f, &v);
    damage_info[0x18] = 1;
    damage_info[0x19] = 1;
    *(u16 *)(damage_info + 0x1A) = *(u16 *)(moby + 0xAA);
    hit = collide_003F1A78(moby, &dir, damage_info);
    if (hit != 0) {
        u8 *b = final_boss_coll_hit_moby[0];
        if (b == 0 || (u16)(*(u16 *)(b + 0xAA) - 0x199A) >= 3) {
            if (pvars->snd != -1) {
                sound_slot = sound_slots_base + (pvars->snd << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    sound_stop(pvars->snd);
                }
            }
            pvars->snd = -1;
            moby_play_sound(0, 0, moby);
            explosion_spawn(&final_boss_coll_hit_point, 1.0f, 0, 6, 6, 6, 6, 10, 0, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            ball_damage_pushed(moby, &final_boss_coll_hit_point, 1, 0, 1, 0, 2.0f, 45.0f, 1.0f);
            moby_remove(moby);
            return;
        }
    }
    off = *(vu0_v4 *)joint_pos;
    for (i = 3, hist_entry = &pvars->hist[2]; i > 0; i--, hist_entry--) {
        hist_entry[1] = hist_entry[0];
    }
    pvars->hist[0] = off;
    pvars->i24++;
    if (pvars->i24 >= 4) {
        draw_callback_add(tyhrranoid_missile_trail_draw, moby);
    }
    *(u16 *)(moby + 0x96) += 1;
}
/* localdecomp:end func_L20_003F1A78 */

/* localdecomp:start func_L20_003F21A8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003F21A8;

extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_lights_from_hero(u8 *);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern s32 rand_below(s32);

/* Spawns a homing missile (class 0x1D85) at pos with starting velocity dir, its z shifted by a
   random 0.035 to 0.44 either way, aimed at target; one in 30 gets speed mode 1, the rest -1.
   Returns the moby, or 0 if none was free. */
u8 *homing_missile_spawn(u8 *parent, V_003F21A8 pos, V_003F21A8 dir, u8 *target) {
    V_003F21A8 tmp;
    u8 *pvars;
    s32 speed_mode;
    u8 *missile;
    V_003F21A8 *dir_ptr = &dir;

    missile = moby_spawn(0x1D85, 0x70);
    if (missile != 0) {
        moby_follow_parent(missile, parent);
        *(V_003F21A8 *)(missile + 0x10) = pos;
        moby_lights_from_hero(missile);
        pvars = *(u8 **)(missile + 0x68);
        *(V_003F21A8 *)pvars = dir;
        *(V_003F21A8 *)(pvars + 0x10) = dir;
        *(f32 *)(pvars + 8) = angle_add(*(f32 *)(pvars + 8), rand_range_signed(2.0f, 25.0f) * 0.017453292f);
        *(f32 *)(missile + 0xF4) = -fast_atan2(vec_length_xy(dir_ptr), dir_ptr->z);
        *(f32 *)(missile + 0xF8) = fast_atan2(dir_ptr->x, dir_ptr->y);
        *(u8 **)(pvars + 0x2C) = target;
        if (rand_below(30) == 0) {
            speed_mode = 1;
            *(s32 *)(pvars + 0x20) = speed_mode;
        } else {
            rand_below(2);
            speed_mode = -1;
            *(s32 *)(pvars + 0x20) = speed_mode;
        }
    }
    return missile;
}
/* localdecomp:end func_L20_003F21A8 */

/* localdecomp:start func_L20_003F22C0 */
typedef struct {
    vu0_v4 vel;
    f32 gravity, radius;
    s32 id;
    u8 pad1C[4];
    f32 angle0, angle1;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    s16 h34, h36, h38, h3A;
    s32 i3C;
    s16 timer, hits;
    u8 pad44[8];
    f32 scale;
    u8 pad50[0xC70-0x50];
    vu0_v4 vectors[12];
    f32 rates[12];
    u8 padD60[0x10];
    vu0_v4 base;
} EnergyOrbVars;
typedef struct {
    u8 pad0[0x10]; vu0_v4 pos;
    u8 state; u8 pad21[0x47];
    EnergyOrbVars *s;
    u8 pad6C[0x29]; u8 phase;
    u8 pad96[0x22]; s32 collision;
    u8 padBC[0x3C]; f32 angle;
} EnergyOrbMoby;
typedef struct { u8 pad0[0xD0]; u8 active; u8 padD1[0xB]; void *owner; } EnergyOrbSoundSlot;
extern vu0_v4 final_boss_zero_vector __attribute__((section(".sdata")));
extern u8 *ember_texture_list_final_boss __attribute__((section(".data")));
__asm__(".extern D_L20_002202B4, 16");
extern u8 sound_slots_base[];
extern vu0_v4 final_boss_coll_hit_point;
extern vu0_v4 hero_beam_target_block;
extern vu0_v4 final_boss_camera_position;
extern s32 final_boss_orb_ribbon_end_frames;
__asm__(".extern D_L20_001DF404, 4");
/* Update for a flying energy orb with two crackling ribbons, probably lightning. In state 0 it
   flies under gravity until it hits something; in state 1 it explodes, damages everything within
   its radius and removes itself. It also runs the timing of the ribbon strikes and registers its
   draw callbacks. */
void energy_orb_update(EnergyOrbMoby *moby) {
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern void sound_stop(s32);
    extern s32 explosion_l04_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
    extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void moby_remove(void *);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern f32 rand_angle(void);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void energy_orb_ribbons_reset(void *);
    extern s32 timer_tick_short(s16 *);
    extern void draw_callback_add(void (*)(void *), void *);
    extern void homing_missile_camera_distance_ease(void *);
    extern void energy_orb_glow_draw(void *);
    extern void energy_orb_ribbons_draw(void *);
    extern void energy_orb_ribbons_step(void *);
    EnergyOrbVars *pvars = moby->s;
    vu0_v4 old, delta;
    vu0_v4 *position = &moby->pos;
    u8 *ember;
    s32 random;
    f32 ember_size;
    s32 i;
    EnergyOrbSoundSlot *sound_slot;
    random = rand_below(40);
    ember_size = rand_range(500.0f, 1500.0f);
    ember = particle_spawn_ember(position, &final_boss_zero_vector, 33, 127, 0x101010, random,
        672000.0f, ember_size, 1.0f, 0.0f, 0.0f);
    if (ember) {
        u8 color = ember_texture_list_final_boss[0];
        ember[3] = 0x44;
        ember[2] = color;
    }
    if (pvars->id == -1 || (sound_slot = (EnergyOrbSoundSlot *)(sound_slots_base + (pvars->id << 7)))->owner != moby || !sound_slot->active) {
        pvars->id = moby_play_sound(0, 4, moby);
    }
    switch (moby->state) {
    case 0:
        old = moby->pos;
        vec_add_ab(&moby->pos, &moby->pos, &pvars->vel);
        pvars->vel.z -= pvars->gravity;
        if (coll_line(&old, &moby->pos, 0, moby->collision, 0)) {
            moby->pos = final_boss_coll_hit_point;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (pvars->id != -1) {
            sound_slot = (EnergyOrbSoundSlot *)(sound_slots_base + (pvars->id << 7));
            if (sound_slot->owner == moby && sound_slot->active) sound_stop(pvars->id);
        }
        pvars->id = -1;
        moby_play_sound(1, 0, moby);
        explosion_l04_spawn(&moby->pos, 1.0f, 0, 25, 20, 20, 20, 45, 1, 1, 0, 0, 0, 20.0f);
        ball_damage_pushed(moby, &moby->pos, 1, 0, 1, 0, 2.0f, pvars->radius, 1.0f);
        moby_remove(moby);
        return;
    }
    pvars->angle0 = angle_add(pvars->angle0, 0.034906588f);
    pvars->angle1 = angle_add(pvars->angle1, 0.10471976f);
    /* The sub-state times the ribbons: 0 sets up 12 ray directions, 2 waits for the next strike,
       1 is the strike itself. */
    switch (moby->phase) {
    case 0:
        pvars->base = hero_beam_target_block;
        for (i = 0; i < 12; i++) {
            pvars->rates[i] = rand_range(0.017453294f, 0.05235988f);
            pvars->scale = 2.0f;
            old.x = fast_cos(moby->angle);
            old.y = fast_sin(moby->angle);
            old.z = 0.0f;
            vec_sub_ba(&delta, &final_boss_camera_position, &moby->pos);
            vec_set_length(&delta, &delta, 1.0f);
            vec3_cross(&pvars->vectors[i], &old, &delta);
            vec_set_length(&pvars->vectors[i], &pvars->vectors[i], pvars->scale);
            vec_rotate_axis(&pvars->vectors[i], &pvars->vectors[i], &delta, rand_angle());
        }
        energy_orb_ribbons_reset(moby);
        pvars->timer = (pvars->i3C * 5 + 2) / 6;
        moby->phase = 2;
        pvars->f2C = 2.5f;
        pvars->h38 = 1;
        pvars->h3A = 1;
        break;
    case 2:
        if (timer_tick_short(&pvars->timer)) {
            moby->phase = 1;
            pvars->timer = (pvars->h34 * 5 + 2) / 6;
            energy_orb_ribbons_reset(moby);
        }
        break;
    case 1:
        if (timer_tick_short(&pvars->timer)) {
            if (pvars->h36) {
                moby->phase = 2;
                pvars->timer = 4;
            } else pvars->timer = 4;
        } else if (pvars->hits == 0) {
            energy_orb_ribbons_reset(moby);
        }
        break;
    }
    draw_callback_add(homing_missile_camera_distance_ease, moby);
    draw_callback_add(energy_orb_glow_draw, moby);
    if (pvars->hits) {
        energy_orb_ribbons_step(moby);
        if (pvars->hits > final_boss_orb_ribbon_end_frames) draw_callback_add(energy_orb_ribbons_draw, moby);
    }
}
/* localdecomp:end func_L20_003F22C0 */

/* localdecomp:start func_L20_003F27E8 */
typedef int q_003F27E8 __attribute__((mode(TI)));

typedef struct EnergyOrbSpawnVars {
    q_003F27E8 q0;
    f32 f10;
    f32 f14;
} EnergyOrbSpawnVars;

typedef struct EnergyOrbSpawnMoby {
    u8 pad0[0x10];
    q_003F27E8 q10;
    u8 pad20[4];
    u8 *p24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0x32];
    EnergyOrbSpawnVars *p68;
    u8 pad6C[0x2C];
    s32 i98;
    u8 pad9C[0x24];
    u8 vC0[0x30];
    u8 vF0[0x10];
} EnergyOrbSpawnMoby;

extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void vec_random_direction_length(void *, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_colour_packed(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Spawns an energy orb (class 0x1D8D) at position a1 with velocity a2, gravity x and damage
   radius y, following parent a0. Returns the moby, or 0 if none was free. */
EnergyOrbSpawnMoby *energy_orb_spawn(u8 *parent, q_003F27E8 *position, q_003F27E8 *velocity, f32 gravity, f32 radius) {
    EnergyOrbSpawnMoby *orb = (EnergyOrbSpawnMoby *)moby_spawn(0x1D8D, 0xD90);
    EnergyOrbSpawnVars *pvars;
    if (orb != 0) {
        moby_follow_parent((u8 *)orb, parent);
        orb->q10 = *position;
        vec_random_direction_length(orb->vF0, -3.1415927f, 3.1415927f);
        mat3_from_euler_vu0(orb->vC0, orb->vF0);
        orb->i98 = 0;
        orb->h34 = (orb->h34 | 0x41) & ~0x1000;
        moby_sounds_stop(orb, 1);
        orb->h34 |= 0x100;
        pvars = orb->p68;
        pvars->q0 = *velocity;
        pvars->f10 = gravity;
        pvars->f14 = radius;
        orb->f2C = *(f32 *)(orb->p24 + 0x24) * 0.6f;
        moby_set_colour_packed(orb, 0x800000C0);
        moby_set_state(orb, 0, -1);
    }
    return orb;
}
/* localdecomp:end func_L20_003F27E8 */

/* localdecomp:start func_L20_003F2918 */
/* from `twin_lightning_bolt_spawn` (same level) */
typedef struct {
    vu0_v4 p[32];
    vu0_v4 q[32];
    vu0_v4 grid[4][4];
    vu0_v4 gvel[4][4];
    f32 ang[3];
} EnergyOrbRibbon;

typedef struct {
    u8 pad0[0x28];
    s32 total;
    u8 pad2C[0x42 - 0x2C];
    s16 timer;
    u8 pad44[4];
    u8 idx[4];
    u8 pad4C[4];
    EnergyOrbRibbon r[2];
} EnergyOrbRibbonVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    void *pvar;
    u8 pad6C[0xF0 - 0x6C];
    f32 rot[3];
} EnergyOrbRibbonMoby;

extern s32 energy_orb_strike_min_frames;
extern s32 energy_orb_strike_max_frames;
extern f32 energy_orb_ribbon_jitter;
extern f32 energy_orb_ribbon_jitter_speed;
extern s32 energy_orb_spark_start_colour;
extern s32 energy_orb_spark_end_colour;
extern f32 energy_orb_spark_size;
extern s32 energy_orb_spark_texture_a;
extern s32 energy_orb_spark_texture_b;
__asm__(".extern D_L20_001DF3F8, 4");
__asm__(".extern D_L20_001DF3FC, 4");
__asm__(".extern D_L20_001DF3D0, 4");
__asm__(".extern D_L20_001DF3D4, 4");
__asm__(".extern D_L20_001DF3DC, 4");
__asm__(".extern D_L20_001DF3E0, 4");
__asm__(".extern D_L20_001DF3E8, 4");
__asm__(".extern D_L20_001DF3F0, 4");
__asm__(".extern D_L20_001DF3F4, 4");
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern s32 rand_below(s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one vector (d = s). */
static __inline__ void copy_003F2918(vu0_v4 *dst, vu0_v4 *src) {
    *dst = *src;
}

/* Rebuilds the orb's two ribbons for a new strike: picks how long it lasts, lays 32 jittered and
   smoothed points and velocities along a random line, and starts four side branches from each.
   If the orb is at least 4 units from the point `final_boss_camera_position` (probably the camera), it also
   throws particles from points on each ribbon. */
void energy_orb_ribbons_reset(void *moby_arg) {
    u8 *moby = moby_arg;
    vu0_v4 points[32];
    vu0_v4 velocities[32];
    EnergyOrbRibbonVars *pvars;
    s32 duration;
    f32 length;

    ((EnergyOrbRibbonMoby *)moby)->pos.w = 1.0f;
    pvars = ((EnergyOrbRibbonMoby *)moby)->pvar;
    duration = rand_int((energy_orb_strike_min_frames * 5 + 2) / 6, (energy_orb_strike_max_frames * 5 + 2) / 6);
    pvars->timer = duration;
    pvars->total = pvars->timer;
    length = rand_range(4.0f, 5.0f);
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            f32 f = (f32)i / 31.0f;

            f = (0.5f - f) * length;
            if (i < 3 || i > 28) {
                qzero(&points[i]);
                qzero(&velocities[i]);
            } else {
                vec_random_direction_length(&points[i], 0.0f, energy_orb_ribbon_jitter);
                vec_random_direction_length(&velocities[i], 0.0f, energy_orb_ribbon_jitter_speed * 0.020000001f);
            }
            points[i].w = 1.0f;
            points[i].y += f;
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003F2918(&pvars->r[0].p[i], &points[i]);
                copy_003F2918(&pvars->r[0].q[i], &velocities[i]);
            } else {
                vu0_v4 t;
                vec_add_ab(&t, &points[i - 1], &points[i]);
                vec_add_ab(&t, &t, &points[i + 1]);
                vec_scale(&pvars->r[0].p[i], &t, 0.333f);
                vec_add_ab(&t, &velocities[i - 1], &velocities[i]);
                vec_add_ab(&t, &t, &velocities[i + 1]);
                vec_scale(&pvars->r[0].q[i], &t, 0.333f);
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003F2918(&pvars->r[1].p[i], &points[i]);
                copy_003F2918(&pvars->r[1].q[i], &velocities[i]);
            } else {
                vu0_v4 t;
                vec_add_ab(&t, &points[i - 1], &points[i]);
                vec_add_ab(&t, &t, &points[i + 1]);
                vec_scale(&pvars->r[1].p[i], &t, 0.333f);
                vec_add_ab(&t, &velocities[i - 1], &velocities[i]);
                vec_add_ab(&t, &t, &velocities[i + 1]);
                vec_scale(&pvars->r[1].q[i], &t, 0.333f);
            }
        }
    }
    {
        s32 k = 0;

        while (k < 4) {
            vu0_v4 t0;
            s32 n;
            s32 j;

            vec_random_direction_length(&t0, energy_orb_ribbon_jitter, energy_orb_ribbon_jitter);
            n = (s32)rand_range((f32)k * 6.0f, (f32)(k + 1) * 6.0f) + 4;
            pvars->idx[k] = n;
            copy_003F2918(&pvars->r[0].grid[0][k], &pvars->r[0].p[n]);
            copy_003F2918(&pvars->r[0].gvel[0][k], &pvars->r[0].q[n]);
            for (j = 1; j < 4; j++) {
                vu0_v4 t1;
                vec_random_direction_length(&t1, 0.1f, 0.1f);
                vec_random_direction_length(&pvars->r[0].gvel[j][k], 0.0f, energy_orb_ribbon_jitter_speed * 0.020000001f);
                vec_add_ab(&pvars->r[0].grid[j][k], &pvars->r[0].grid[j - 1][k], &t0);
                vec_add_ab(&pvars->r[0].grid[j][k], &pvars->r[0].grid[j][k], &t1);
            }
            k++;
        }
    }
    {
        s32 k = 0;

        while (k < 4) {
            vu0_v4 t0;
            s32 n;
            s32 j;

            vec_random_direction_length(&t0, energy_orb_ribbon_jitter, energy_orb_ribbon_jitter);
            n = (s32)rand_range((f32)k * 6.0f, (f32)(k + 1) * 6.0f) + 4;
            pvars->idx[k] = n;
            copy_003F2918(&pvars->r[1].grid[0][k], &pvars->r[1].p[n]);
            copy_003F2918(&pvars->r[1].gvel[0][k], &pvars->r[1].q[n]);
            for (j = 1; j < 4; j++) {
                vu0_v4 t1;
                vec_random_direction_length(&t1, 0.1f, 0.1f);
                vec_random_direction_length(&pvars->r[1].gvel[j][k], 0.0f, energy_orb_ribbon_jitter_speed * 0.020000001f);
                vec_add_ab(&pvars->r[1].grid[j][k], &pvars->r[1].grid[j - 1][k], &t0);
                vec_add_ab(&pvars->r[1].grid[j][k], &pvars->r[1].grid[j][k], &t1);
            }
            k++;
        }
    }
    {
        f32 d = vec_distance_xy(moby + 0x10, &final_boss_camera_position);

        if (d >= 4.0f) {
            vu0_v4 m[4];
            vu0_v4 out;
            vu0_v4 vel;

            pvars->r[0].ang[2] = ((EnergyOrbRibbonMoby *)moby)->rot[2];
            pvars->r[0].ang[1] = ((EnergyOrbRibbonMoby *)moby)->rot[1];
            pvars->r[0].ang[1] += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
            pvars->r[0].ang[0] = rand_angle();
            matrix_from_angles(m, pvars->r[0].ang);
            copy_003F2918(&m[3], &((EnergyOrbRibbonMoby *)moby)->pos);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 c;

                    vec4_transform(&out, &pvars->r[0].p[i], m);
                    copy_003F2918(&vel, &pvars->r[0].q[i]);
                    vel.w = energy_orb_spark_size;
                    c = rand_below(2) ? energy_orb_spark_texture_a : energy_orb_spark_texture_b;
                    particle_spawn_three_phase(&out, &vel, &vel, energy_orb_spark_start_colour, energy_orb_spark_end_colour, i >> 1, 0xF,
                        ((rand_below(10) + 20) * 5 + 2) / 6, c);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 c;

                    vec4_transform(&out, &pvars->r[0].grid[3][i], m);
                    copy_003F2918(&vel, &pvars->r[0].gvel[3][i]);
                    vel.w = energy_orb_spark_size;
                    c = rand_below(2) ? energy_orb_spark_texture_a : energy_orb_spark_texture_b;
                    particle_spawn_three_phase(&out, &vel, &vel, energy_orb_spark_start_colour, energy_orb_spark_end_colour, pvars->idx[i] >> 1, 0xF,
                        ((rand_below(10) + 20) * 5 + 2) / 6, energy_orb_spark_texture_b);
                }
            }
        }
    }
    {
        f32 d = vec_distance_xy(moby + 0x10, &final_boss_camera_position);

        if (d >= 4.0f) {
            vu0_v4 m[4];
            vu0_v4 out;
            vu0_v4 vel;

            pvars->r[1].ang[2] = ((EnergyOrbRibbonMoby *)moby)->rot[2];
            pvars->r[1].ang[1] = ((EnergyOrbRibbonMoby *)moby)->rot[1];
            pvars->r[1].ang[1] += rand_range_signed(0.0f, 30.0f) * 0.017453292f;
            pvars->r[1].ang[0] = rand_angle();
            matrix_from_angles(m, pvars->r[1].ang);
            copy_003F2918(&m[3], &((EnergyOrbRibbonMoby *)moby)->pos);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 c;

                    vec4_transform(&out, &pvars->r[1].p[i], m);
                    copy_003F2918(&vel, &pvars->r[1].q[i]);
                    vel.w = energy_orb_spark_size;
                    c = rand_below(2) ? energy_orb_spark_texture_a : energy_orb_spark_texture_b;
                    particle_spawn_three_phase(&out, &vel, &vel, energy_orb_spark_start_colour, energy_orb_spark_end_colour, i >> 1, 0xF,
                        ((rand_below(10) + 20) * 5 + 2) / 6, c);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 c;

                    vec4_transform(&out, &pvars->r[1].grid[3][i], m);
                    copy_003F2918(&vel, &pvars->r[1].gvel[3][i]);
                    vel.w = energy_orb_spark_size;
                    c = rand_below(2) ? energy_orb_spark_texture_a : energy_orb_spark_texture_b;
                    particle_spawn_three_phase(&out, &vel, &vel, energy_orb_spark_start_colour, energy_orb_spark_end_colour, pvars->idx[i] >> 1, 0xF,
                        ((rand_below(10) + 20) * 5 + 2) / 6, energy_orb_spark_texture_b);
                }
            }
        }
    }
}
/* localdecomp:end func_L20_003F2918 */
