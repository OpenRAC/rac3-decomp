#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00548E60 */
#include "vu0.h"
extern void fast_subtract_rotations_cf(void *);
extern void vec_scale(void *, void *, f32);
extern s32 rand_below_mp(s32);
extern struct RocketLauncherSmokeParticle *particle_spawn_smoke(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/*
 * While the launcher's counter is running, counts it down and puffs smoke and flashes out of the
 * muzzle.
 */
void rocket_launcher_smoke_fx_mp(struct Moby *launcher) {
    vu0_v4 pos;
    vu0_v4 muzzle_offset;
    vu0_v4 smoke_velocity;
    s32 i;
    s32 j;
    s32 spin;
    s32 life;
    f32 size;

    if (launcher->class_byte == 0) {
        return;
    }
    fast_subtract_rotations_cf(&launcher->class_byte);
    vec_scale(&pos, &launcher->matrix[1], 0.1f);
    vec_add_ba(&pos, &pos, &launcher->position);
    vec_scale(&muzzle_offset, launcher->matrix, 0.275f);
    vec_add_ab(&pos, &pos, &muzzle_offset);
    vec_scale(&smoke_velocity, &launcher->matrix[1], 0.120000005f);
    for (i = 0; i < 4; i++) {
        struct RocketLauncherSmokeParticle *particle;
        spin = rand_below_mp(0x10);
        if (rand_below_mp(2) != 0) {
            spin = -spin;
        }
        particle = particle_spawn_smoke(&pos, 0.04f, 1.0f, 0.9f, spin, &smoke_velocity, 52500.0f, 0x7F204080, 0);
        if (particle != 0) {
            struct RocketLauncherSmokeParticleData *particle_data = (u8 *)particle + 0x20;
            particle->life = 7;
            particle->unk_09 = ((launcher->draw_dist >> 5) << 4) + 4;
            particle_data->unk_04 = 2;
            particle_data->unk_0A = 0x7F;
            particle_data->life = particle->life;
        }
    }
    spin = 0x10;
    size = 15750.001f;
    life = 2;
    for (j = 0; j < 3; j++) {
        struct RocketLauncherSmokeParticle *particle;
        particle = particle_spawn_smoke(&pos, 0.02f, 1.0f, 1.0f, spin, &smoke_velocity, size, 0x7FFFFFFF, 0);
        if (particle != 0) {
            struct RocketLauncherSmokeParticleData *particle_data = (u8 *)particle + 0x20;
            particle->unk_09 = ((launcher->draw_dist >> 5) << 4) + 4;
            particle->life = life;
            particle->unk_08 = rand_below_mp(0xFF);
            particle_data->unk_04 = 2;
            particle_data->unk_0A = 0x7F;
            particle_data->life = particle->life;
        }
        spin = -spin;
        life <<= 1;
        size -= 3150.0f;
    }
}
/* localdecomp:end func_L39_00548E60 */

/* localdecomp:start func_L39_005490D0 */
#include "vu0.h"

extern f32 rocket_ember_cone_angle;
__asm__(".extern D_L39_0024AFE0, 4");
extern f32 rocket_ember_spawn_jitter;
__asm__(".extern D_L39_0024AFE4, 4");
extern s32 rocket_ember_alpha;
__asm__(".extern D_L39_0024AFE8, 4");
extern s32 rocket_ember_colour;
__asm__(".extern D_L39_0024AFEC, 4");
extern s32 rocket_ember_life;
__asm__(".extern D_L39_0024AFF0, 4");
extern f32 rocket_ember_drag;
__asm__(".extern D_L39_0024AFF4, 4");
extern f32 rocket_ember_min_speed;
__asm__(".extern D_L39_0024AFF8, 4");
extern f32 rocket_ember_max_speed;
__asm__(".extern D_L39_0024AFFC, 4");
extern f32 rocket_ember_min_size;
__asm__(".extern D_L39_0024B000, 4");
extern f32 rocket_ember_max_size;
__asm__(".extern D_L39_0024B004, 4");
extern f32 rocket_ember_size_step;
__asm__(".extern D_L39_0024B008, 4");

extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern struct RocketLauncherFireParticle *particle_spawn_fire_streak(void *, void *);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u8 *ratchet;
} RocketLauncherFireFxVarsView;


/*
 * Spawns the effects of the launcher firing: flame streaks and embers along the hero's aim, and
 * starts the 5-frame muzzle smoke.
 */
void rocket_launcher_fire_fx_mp(struct Moby *launcher) {
    vu0_v4 spin_quat;
    vu0_v4 dir;
    vu0_v4 aim_dir;
    vu0_v4 muzzle_pos;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    vu0_v4 hero_drift;
    struct MpHero *ratchet;
    struct RocketLauncherFireParticle *particle;
    s32 i;
    f32 spread_angle;
    s32 life;
    s32 spin;
    f32 ember_size;
    vu0_v4 *c;
    s32 colour;

    ratchet = ((RocketLauncherFireFxVarsView *)launcher->pvar)->ratchet;
    if (ratchet == 0) {
        return;
    }
    *(vu0_q *)&aim_dir = 0;
    aim_dir.x = 0.3f;
    aim_dir.y = -1.0f;
    aim_dir.w = 1.0f;
    colour = 0x307F7F7F;
    vec_rotate_by_matrix(&aim_dir, &aim_dir, launcher->matrix);
    spread_angle = 0.0f;
    vec_add_ab(&muzzle_pos, &launcher->position, &aim_dir);
    launcher->class_byte = 5;
    vec_rotate_axis(&aim_dir, &ratchet->unk_380, &ratchet->unk_390, 0.34906584f);
    dir = aim_dir;
    for (i = 19; i >= 0; i--) {
        spread_angle = angle_add(spread_angle, rand_range_mp(0.0f, 0.62831855f));
        vec_scale(&velocity, &dir, rand_range_mp(0.120000005f, 0.36f));
        particle = particle_spawn_fire_streak(&muzzle_pos, &velocity);
        if (particle != 0) {
            c = (vu0_v4 *)((u8 *)particle + 0x30);
            vec_scale(&velocity, &dir, 0.75f);
            vec_add_ab(&particle->unk_10, &muzzle_pos, &velocity);
            particle->muzzle_pos = muzzle_pos;
            c->w = 2.0f;
            particle->unk_10.w = 0.05f;
            particle->muzzle_pos.w = 0.5f;
            particle->colour_4 = colour;
            particle->colour_C = colour;
        }
        if (fabs_asm(spread_angle) > 1e-5f) {
            quaternion_from_axis_angle(&spin_quat, &ratchet->unk_380, spread_angle);
            quat_rotate_vec(&dir, &aim_dir, &spin_quat);
        }
    }
    vec_rotate_axis(&aim_dir, &ratchet->unk_380, &ratchet->unk_390, rocket_ember_cone_angle * 0.017453292f);
    spread_angle = 0.0f;
    dir = aim_dir;
    qzero(&hero_drift);
    if (ratchet->unk_2D0 != 0) {
        vec_scale(&hero_drift, &ratchet->outside_push, 1.7f);
    }
    for (i = 0; i < 20; i++) {
        spread_angle = angle_add(spread_angle, rand_range_mp(0.0f, 0.62831855f));
        vec_scale(&velocity, &dir, rand_range_mp(rocket_ember_min_speed * 0.020000001f, rocket_ember_max_speed * 0.020000001f));
        vec_add_ab(&velocity, &velocity, &hero_drift);
        life = (rocket_ember_life * 5 + 2) / 6;
        spin = rand_range_signed_mp(1.0f, 2.0f);
        spawn_pos.x = muzzle_pos.x + rand_range_signed_mp(0.0f, rocket_ember_spawn_jitter);
        spawn_pos.y = muzzle_pos.y + rand_range_signed_mp(0.0f, rocket_ember_spawn_jitter);
        spawn_pos.z = muzzle_pos.z + rand_range_signed_mp(0.0f, rocket_ember_spawn_jitter);
        ember_size = rand_range_mp(rocket_ember_min_size, rocket_ember_max_size);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        particle_spawn_ember(&spawn_pos, &velocity, life, rocket_ember_alpha, rocket_ember_colour, spin,
                          ember_size * 210000.0f, rocket_ember_size_step, rocket_ember_drag, 0.0f, 0.0f);
        if (fabs_asm(spread_angle) > 1e-5f) {
            quaternion_from_axis_angle(&spin_quat, &ratchet->unk_380, spread_angle);
            quat_rotate_vec(&dir, &aim_dir, &spin_quat);
        }
    }
}
/* localdecomp:end func_L39_005490D0 */

/* localdecomp:start func_L39_00549510 */
#include "vu0.h"

extern u8 hero_value_decode_table[];
extern u8 *coll_query_moby_list[];
extern struct CollResult coll_result;
extern RocketDynamicLight point_lights[];
extern struct MpWeaponTable mp_weapon_table[];
extern u8 rocket_rumble_pattern_mp[];

extern void mp_player_find_by_moby(struct Moby *, u8 **);
extern s32 timer_tick_seconds(void *);
extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
extern void mp_hero_target_apply(struct MpHero *);
extern s32 pulse_color_step(f32, f32 *, s32 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void *hero_aim_target_mp(void *, s32, s32, f32, f32, f32, f32, f32, s32);
extern u8 *moby_damage_record(void *);
extern s32 hero_camera_option_active_mp(void *);
extern s32 timer_tick(void *);
extern f32 vec_distance(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern s32 gadget_event_take(void *, s32, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern s32 moby_is_class_type_9_mp(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void rocket_launcher_fire_mp(struct Moby *, void *);
extern void hero_fire_anim_start_mp(void *, s32);
extern s32 rumble_start(void *, void *);
extern s32 hero_weapon_upgraded_mp(struct MpHero *, s32);
extern void rumble_stop(s32, void *);
extern void moby_point_position(void *, s32, void *);
extern s32 point_light_add_mp(void *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern void light_remove(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale;
} RocketLauncherSmokeFxMpDamageRecord;


/* Decodes the scrambled byte at field through the key table `hero_value_decode_table`; here it reads the
   hero's state. */
static __inline__ s32 decode_00549510(u8 *field) {
    u32 buf[2];
    u8 *out;
    s32 i;
    if (*field == 0) {
        return 0;
    } else {
        s32 n = *field;
        s32 m = n + 1;
        s32 k = ((s32)field - n) & 7;
        out = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *out++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)field;
        buf[1] ^= buf[0];
        return buf[1];
    }
}

/* Stores the target's height offset (+0x10 of its damage record, 0.1 without one) at pvars+0x28. */
static __inline__ void radius_00549510(struct RocketLauncherVars *pvars, u8 *target) {
    RocketLauncherSmokeFxMpDamageRecord *damage_record = moby_damage_record(target);
    if (damage_record == 0) {
        pvars->scale = 0.1f;
    } else {
        pvars->scale = damage_record->scale;
    }
}

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ struct MpWeaponTable *cfgAt_00549510(s32 weapon_id) {
    return &mp_weapon_table[weapon_id];
}

/* Sets the color and position of dynamic light slot; radius is stored as the position's w,
   probably the radius. */
static __inline__ void light_00549510(s32 slot, void *pos, f32 radius, f32 red, f32 green, f32 blue) {
    RocketDynamicLight *light = &point_lights[slot];
    light->pos = *(vu0_v4 *)pos;
    light->pos.w = radius;
    light->r = red;
    light->g = green;
    light->b = blue;
}

/* Queues a reticle marker at pos, only for the local player. */
static __inline__ void sprite_00549510(struct MpHero *ratchet, u8 *launcher, u32 colour, void *pos, s32 texture, f32 scale) {
    if (ratchet->is_local != 0) {
        reticle_marker_add(ratchet->local_player, launcher, colour, pos, texture, -1, 4, scale, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* the target search of `hero_aim_target_mp` with its last argument 0 */
static __inline__ u8 *aim_00549510(u8 *g, vu0_v4 *from, vu0_v4 *dir, f32 a, f32 b, f32 r, f32 c, f32 d) {
    return hero_aim_target_mp(g, (s32)from, (s32)dir, a, b, r, c, d, 0);
}

/* Per-frame update of the held homing rocket launcher: finds the hero, picks and locks a target
   and draws the reticle, fires a rocket (with effects, rumble and reload timer) when the shot
   event arrives, and runs the muzzle light. */
void rocket_launcher_update_mp(struct Moby *launcher) {
    struct RocketLauncherVars *pvars;
    struct MpHero *ratchet;
    u8 *target;
    u8 *locked_target;
    u8 *damage_record;
    struct Moby *locked_moby;
    s32 ratchet_state;
    s32 i;
    s32 shot_event;
    s32 n;
    f32 lock_strength;
    f32 range_fraction;
    f32 light_r;
    f32 light_b;
    f32 light_g;
    struct MpWeaponTable *weapon_row;
    vu0_v4 *aim_ptr;

    pvars = launcher->pvar;
    if (launcher->state == 0) {
        mp_player_find_by_moby(launcher, (u8 **)&pvars->ratchet);
        launcher->state = 1;
        pvars->slot = -1;
        pvars->timer_34 = 4;
        pvars->unk_3C = -1;
        pvars->timer_2E = 0;
        pvars->unk_20 = 0;
        pvars->target = 0;
        pvars->unk_38 = 0;
    }
    ratchet = pvars->ratchet;
    if (ratchet == 0) {
        return;
    }
    rocket_launcher_smoke_fx_mp(launcher);
    timer_tick_seconds(&pvars->timer_10);
    ratchet_state = decode_00549510(&ratchet->state);
    /* State 1 (probably the first-person look) switches the hero to state 0x1D. */
    if ((ratchet_state ^ 1) == 0) {
        (*(void (**)(void *, s32, s32, s32, s32))((u8 *)ratchet->vtable + 0x34))(ratchet, 0x1D, 0, 0, 1);
    }
    {
    vu0_v4 reticle_pos;
    vu0_v4 aim_dir;
    vu0_v4 aim_origin;
    RocketShotData shot_data;
    vu0_v4 muzzle_pos;
    vu0_v4 light_offset;
    vu0_v4 height_offset;
    if (launcher->prev_seq == launcher->cur_seq) {
        if (launcher->anim_flags & 2) {
            moby_anim_blend_flags(launcher, 1, 0, 2, 0);
        }
    }
    if (ratchet->lockon_target != 0) {
        ratchet->hand_gun_target = ratchet->lockon_target;
    }
    if (ratchet->is_local == 0) {
        mp_hero_target_apply(ratchet);
    }
    pvars->lock_strength = 0.0f;
    target = 0;
    if (ratchet->look_cam_mode != 0) {
        if (ratchet->is_local != 0) {
            if (pvars->unk_38 == 0) {
                pvars->unk_20 = 0;
                pvars->timer_34 = 4;
            }
            pvars->unk_38 = 1;
            lock_strength = (ratchet->look_cam_weight - 0.85f) / 0.14999998f;
            if (lock_strength > 1.0f) {
                lock_strength = 1.0f;
            } else if (lock_strength < 0.0f) {
                lock_strength = 0.0f;
            }
            pvars->lock_strength = lock_strength;
            if (lock_strength != 0.0f) {
                sprite_00549510(ratchet, launcher, pulse_color_step(150.0f, (f32 *)ratchet->unk_1338, (s32 *)ratchet->unk_133C, 1), 0, 0x27, 0.7f);
                target = (u8 *)ratchet->unk_122C;
            } else {
                sprite_00549510(ratchet, launcher, pulse_color_step(150.0f, (f32 *)ratchet->unk_1338, (s32 *)ratchet->unk_133C, 0), 0, 0x27, 0.7f);
                target = 0;
            }
        }
    } else if (ratchet->is_local != 0) {
        pvars->unk_38 = 0;
        if (ratchet->wading != 0) {
            vec_scale(&aim_dir, &launcher->matrix[1], -1.0f);
        } else {
            aim_dir = ratchet->aim_dir;
        }
        vec_scale(&aim_origin, &ratchet->body_moby->matrix[2], 0.75f);
        vec_add_ab(&aim_origin, &ratchet->position, &aim_origin);
        aim_ptr = &aim_dir;
        target = aim_00549510(ratchet, &aim_origin, aim_ptr, 0.31415927f, 0.29670596f, 75.0f, 0.31415927f, 0.31415927f);
        pvars->lock_strength = 0.5f;
    }
    if (ratchet->wading != 0) {
        vec_scale(&aim_dir, &launcher->matrix[1], -1.0f);
        target = 0;
    }
    if ((u8 *)(void *)pvars->unk_20 != 0) {
        damage_record = moby_damage_record(pvars->unk_20);
        locked_moby = pvars->unk_20;
        if (locked_moby == 0 || locked_moby->state == 0xFE || locked_moby->state == 0xFD || (damage_record != 0 && *(f32 *)damage_record <= 0.0f) ||
            locked_moby->in_view == 0 || (ratchet->wading != 0 && hero_camera_option_active_mp(ratchet) == 0)) {
            pvars->unk_20 = 0;
            pvars->timer_34 = 4;
        } else if (target != (u8 *)(void *)pvars->unk_20) {
            if (timer_tick(&pvars->timer_24) != 0) {
                pvars->unk_20 = 0;
                pvars->timer_34 = 4;
            }
        } else {
            pvars->timer_24 = 4;
            range_fraction = vec_distance(ratchet->own_camera, target + 0x10) / 150.0f;
            radius_00549510(pvars, target);
            vec_scale(&reticle_pos, target + 0xE0, pvars->scale);
            vec_add_ab(&reticle_pos, target + 0x10, &reticle_pos);
            sprite_00549510(ratchet, launcher, colour_lerp(0xFF0FFFFF, 0xFF0F0FFF, pvars->lock_strength), &reticle_pos, 0x26, fabs_asm(0.9f - range_fraction * 0.65f));
            *(u8 * *)&ratchet->hand_gun_target = target;
        }
    } else if (ratchet->is_local != 0 && target == (u8 *)(void *)pvars->target) {
        if (timer_tick(&pvars->timer_34) != 0) {
            pvars->unk_20 = target;
            pvars->timer_24 = 4;
            radius_00549510(pvars, target);
        }
    } else {
        pvars->timer_34 = 4;
    }
    pvars->target = target;
    locked_target = pvars->unk_20;
    shot_event = gadget_event_take(ratchet->owned_items, 0, 1, (s32)&shot_data);
    if (shot_event == 8) {
        if (launcher->cur_seq == 0) {
            moby_anim_blend(launcher, 1, 0, 3);
        }
        pvars->unk_48 = 1;
        if (locked_target == 0) {
            vec_scale(&muzzle_pos, &launcher->matrix[1], -1.0f);
            vec_add_ab(&muzzle_pos, &muzzle_pos, &launcher->position);
            vec_scale(&light_offset, launcher->matrix, 0.275f);
            vec_add_ab(&muzzle_pos, &muzzle_pos, &light_offset);
            n = ball_damage(&muzzle_pos, 1, (void *)ratchet->body_moby, 0, 1.0f);
            if (n != 0) {
                for (i = 0; i < n; i++) {
                    struct Moby *m = coll_query_moby_list[i];
                    u8 *mi = moby_damage_record(m);
                    u8 *t;
                    if (m->in_view != 0 && m->draw_dist > 0 && m != 0 && m->state != 0xFE && m->state != 0xFD &&
                        m->oclass != 0xC87 && m->oclass != 0xECC && mi != 0 &&
                        (*(f32 *)mi > 0.0f || moby_is_class_type_9_mp(m) != 0)) {
                        t = (u8 *)m->pclass;
                        if (t == 0 || t[0x46] != 5) {
                            locked_target = (u8 *)coll_result.moby;
                            pvars->unk_20 = locked_target;
                            break;
                        }
                    }
                }
            }
        }
        moby_play_sound_mp(0, 0, launcher);
        pvars->timer_2E = 0xC;
        rocket_launcher_fire_fx_mp(launcher);
        rocket_launcher_fire_mp(launcher, &shot_data);
        hero_fire_anim_start_mp(ratchet, -1);
        moby_anim_blend(launcher, 2, 0, 0);
        pvars->unk_3C = rumble_start(rocket_rumble_pattern_mp, ratchet->pad);
        if (hero_weapon_upgraded_mp(ratchet, 4) != 0) {
            weapon_row = cfgAt_00549510(mp_weapon_table[4].mp_weapon_index2);
        } else {
            weapon_row = cfgAt_00549510(4);
        }
        pvars->timer_10 = 1.0f / weapon_row->rate;
    } else if (shot_event == 4) {
        if (pvars->unk_48 == 1) {
            moby_play_sound_mp(1, 0, launcher);
            pvars->unk_48 = 0;
        }
    }
    if ((shot_event != 8 || ratchet->firing == 0) && pvars->unk_3C >= 0) {
        rumble_stop(pvars->unk_3C, ratchet->pad);
        pvars->unk_3C = -1;
    }
    if (launcher->prev_seq != 2 && pvars->timer_2E > 0) {
        n = pvars->timer_2E;
        if (n > 10) {
            f32 t = (f32)(12 - n);
            light_r = t * 0.5f;
            light_b = t * 0.5f * 0.5f;
            light_g = t * 0.8f * 0.5f;
        } else {
            f32 t = (f32)n;
            light_r = t * 0.1f;
            light_g = t * 0.8f * 0.1f;
            light_b = t * 0.5f * 0.1f;
        }
        if (ratchet->wading != 0) {
            vec_scale(&light_offset, &launcher->matrix[1], -1.0f);
            moby_point_position(launcher, 0, &muzzle_pos);
        } else {
            light_offset = ratchet->aim_dir;
            moby_point_position(launcher, 0, &muzzle_pos);
        }
        vec_add_ba(&muzzle_pos, &muzzle_pos, &light_offset);
        vec_scale(&height_offset, &ratchet->body_moby->matrix[2], 0.3f);
        vec_add_ab(&muzzle_pos, &muzzle_pos, &height_offset);
        if (pvars->slot == -1) {
            pvars->slot = point_light_add_mp(&muzzle_pos, 8.0f, 0.0f, light_r, light_g, light_b);
        } else {
            light_00549510(pvars->slot, &muzzle_pos, 8.0f, light_r, light_g, light_b);
        }
        timer_tick_short(&pvars->timer_2E);
    } else if (pvars->slot != -1) {
        light_remove(pvars->slot);
        pvars->slot = -1;
        pvars->timer_2E = 0;
    }
    if (launcher->cur_seq == 2) {
        if (pvars->slot != -1) {
            light_remove(pvars->slot);
        }
        pvars->slot = -1;
        pvars->timer_2E = 0;
    }
    }
}
/* localdecomp:end func_L39_00549510 */
