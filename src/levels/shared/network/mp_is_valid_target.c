#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/network/mp_is_valid_target.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_network_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/network_types.h"
#include "structs/weapons_types.h"
#include "structs/mp_hero.h"
#include "structs/globals_network.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00524E00 */
typedef struct {
    u8 pad0[0x1C];
    s32 (*fn)(void *, s32);
} TargetGuberVTable;
typedef struct {
    u8 unk_00[3];
    u8 unk_03;
    u8 unk_04[0x14 - 4];
    TargetGuberVTable *vt;
    u8 unk_18[0x19E4 - 0x18];
    u8 unk_19E4;
    u8 unk_19E5;
    u8 unk_19E6;
    u8 unk_19E7[0x2530 - 0x19E7];
    u8 *unk_2530;
} TargetGuberView;

extern u8 hero_value_decode_table[];
extern void *moby_get_guber(void *);
extern struct DamageRecord *moby_damage_record(void *);

/* the 5-step byte decode of an obfuscated u32, as in matched `weapon_pickup_player_can_collect` */
static __inline__ u32 dec5_00524E00(u8 *scrambled) {
    MineLauncherUpdateView buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        return 0;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)scrambled;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns 1 when the moby can be targeted by a shot from the given team: a live moby of class
   category 5 with a damage record whose byte +0xE is not 3, not of class 0x10AA or 0x1080. A
   moby with a guber must also pass its check against that team, and a player must pass tests on
   its scrambled state. */
s32 mp_is_valid_target(void *moby_ptr, s32 team) {
    struct Moby *moby = moby_ptr;
    TargetGuberView *guber;
    struct MobyClass *pclass;
    struct DamageRecord *record;
    s16 oclass;
    u8 host;
    u8 st;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) return 0;
    pclass = (struct MobyClass *)moby->pclass;
    if (pclass == 0) return 0;
    if (pclass->kind != 5) return 0;
    guber = moby_get_guber(moby);
    if (guber != 0) {
        if (guber->vt->fn(guber, team) != 0) return 0;
        st = guber->unk_03;
        if ((st & 0xF) == 0) {
            if ((dec5_00524E00(&guber->unk_19E6) ^ 0x14) == 0
                || (host = guber->unk_2530 != 0 ? (guber->unk_2530[0x27B] != 0 && (dec5_00524E00(&guber->unk_19E4) ^ 0x31) == 0) : 0)) {
                return 0;
            }
        }
    } else if (moby->mode_flags & 1) {
        return 0;
    }
    oclass = moby->oclass;
    if (oclass == 0x10AA) return 0;
    if (oclass == 0x1080) return 0;
    record = moby_damage_record(moby);
    if (record == 0 || record->life_state == 3) return 0;
    return 1;
}
/* localdecomp:end func_L39_00524E00 */

/* localdecomp:start func_L39_00525030 */
#include "vu0.h"
typedef struct AimWeaponVars {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ u8 pad14[0x40];
    /* 0x54 */ struct MpHero *g;
} AimWeaponVars;
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 mp_is_valid_target(void *, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern struct Moby *mp_target_mobys[];
extern struct CollResult coll_result;
extern vu0_v4 coll_hit_point_mp;
__asm__(".extern D_L39_002429BC, 16");
extern s32 non_flat_gravity_mp;
extern s32 D_001D72B0_sda;
/* Finds the moby to aim at from origin: the first valid one within 2.5 units in front of the
   player, or else the nearest within 12 units and about 15 degrees of the aim that has a clear
   line, keeping the current target when possible. It writes the pitch, and the yaw when it is
   close enough, and returns the target or 0; when the way from the player to origin is blocked,
   it writes neither angle and returns 0. */
struct Moby *mp_aim_target_search(struct Moby *moby, vu0_v4 *origin, f32 *yawOut, f32 *pitchOut) {
    vu0_v4 pos;
    vu0_v4 *pp;
    vu0_v4 tmp;
    vu0_v4 end;
    struct Moby *skipped[128];
    vu0_v4 mpos;
    vu0_v4 off;
    vu0_v4 v250;
    vu0_v4 v260;
    AimWeaponVars *data;
    struct MpHero *player;
    struct Moby *result;
    struct Moby *candidate;
    struct Moby *hit;
    struct DamageRecord *record;
    s32 idx;
    s32 skipped_count;
    s32 i;
    s32 j;
    s32 found;
    f32 best_dist;
    f32 yaw, pitch, dyaw, dist, d, a, l, ang, rad, sub;

    best_dist = 12.0f;
    pp = &pos;
    *pp = *origin;
    data = moby->pvar;
    player = data->g;
    result = 0;
    vec_scale(&tmp, &player->body_moby->matrix[2], 0.5f);
    vec_add_ba(&end, &player->body_moby->position, &tmp);
    if (coll_line(&end, pp, 6, player->body_moby, 0) != 0) {
        *(vu0_q *)pp = *(vu0_q *)&coll_hit_point_mp;
        return 0;
    }
    skipped_count = 0;
    for (idx = 0; (candidate = mp_target_mobys[idx]) != 0; idx++) {
        if (candidate == player->body_moby) continue;
        if (mp_is_valid_target(candidate, player->team) == 0) continue;
        mpos = candidate->position;
        record = moby_damage_record(candidate);
        if (record == 0) continue;
        vec_scale(&off, &candidate->matrix[2], record->aim_height);
        found = 0;
        vec_add_ab(&mpos, &mpos, &off);
        yaw = fast_atan2(mpos.x - pp->x, mpos.y - pp->y);
        d = vec_distance_xy(pp, &mpos);
        pitch = fast_atan2(d, mpos.z - pp->z);
        dyaw = angle_between(*yawOut, yaw);
        dist = vec_distance(pp, &mpos);
        if (non_flat_gravity_mp != 0 || player->magnet_mode != 0 || D_001D72B0_sda != 0) {
            if (dist < 2.5f) {
                vec_sub_ab(&v250, &candidate->position, &player->body_moby->position);
                d = vec3_dot(&v250, &player->body_moby->matrix[2]);
                if (fabs_asm(d) < 2.0f) {
                    vec_scale(&v260, &player->body_moby->matrix[2], d);
                    vec_sub_ab(&v250, &v250, &v260);
                    a = vec3_dot(&v250, &player->body_moby->matrix[0]);
                    l = vec_length(&v250);
                    if (l != 0.0f) {
                        if (1.5707964f - fast_asin(a / l) < DEG_TO_RAD(60.0f)) {
                            found = 1;
                        }
                    }
                }
            }
        } else {
            if (dist < 2.5f) {
                struct Moby *p = player->body_moby;
                if (angle_between(p->rotation.z, fast_atan2(candidate->position.x - player->position.x, candidate->position.y - player->position.y)) < DEG_TO_RAD(60.0f)) {
                    if (fabs_asm(pp->z - mpos.z) < 2.0f) {
                        found = 1;
                    }
                }
            }
        }
        if (found) {
            if (coll_line(pp, &mpos, 6, player->body_moby, 0) == 0) {
                *pitchOut = -pitch;
                result = candidate;
                *yawOut = yaw;
                break;
            }
        }
        if (best_dist < dist && candidate != data->target) continue;
        if (12.0f < dist) continue;
        dir_from_angles(&off, dist, *yawOut, *pitchOut + player->ground_pitch * 0.5f);
        vec_add_ab(&off, &off, pp);
        ang = fast_asin(vec_distance(&off, &mpos) / (dist + dist)) * 2.0f;
        if ((DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME) < ang) {
            record = moby_damage_record(candidate);
            if (record != 0) {
                rad = record->radius * 0.125f;
                sub = fast_asin(rad / dist);
                if (rad < dist) {
                    ang -= sub;
                    if (ang < 0.0f) ang = 0.0f;
                }
            }
        }
        if (ang < (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
            found = 1;
            v250 = *pp;
            for (i = 0; coll_line(&v250, &mpos, 6, moby, 0) != 0 && ++i < 7; ) {
                hit = (struct Moby *)coll_result.moby;
                if (hit != 0) {
                    if (hit->oclass == 0x10AA || hit->oclass == 0x1080) {
                        skipped[skipped_count] = hit;
                        skipped_count++;
                        *(void **)&hit->collision = 0;
                        if (skipped_count >= 0x80) break;
                        v250 = coll_result.pos;
                        continue;
                    }
                    if (hit == candidate) break;
                }
                found = 0;
                break;
            }
            if (found) {
                *pitchOut = -pitch;
                best_dist = dist;
                if (dyaw < DEG_TO_RAD(10.0f)) *yawOut = yaw;
                result = candidate;
                if (candidate == data->target) return result;
            }
        }
    }
    for (j = 0; j < skipped_count; j++) {
        *(void **)&skipped[j]->collision = ((AimTargetClass *)skipped[j]->pclass)->collision;
    }
    return result;
}
/* localdecomp:end func_L39_00525030 */

/* localdecomp:start func_L39_00525690 */
#include "vu0.h"
typedef struct MorphRayPlayer MorphRayPlayer;
typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*unk_34)(MorphRayPlayer *, s32, s32, s32, s32);
} MorphRayPlayerVTable;
struct MorphRayPlayer {
    u8 pad0[0x14];
    MorphRayPlayerVTable *vt;
    u8 pad18[0x380 - 0x18];
    u8 unk_380[0x1078 - 0x380];
    void *hand_gun_target;
    u8 pad107C[0x122C - 0x107C];
    u8 *unk_122C;
    u8 pad1230[0x1250 - 0x1230];
    f32 look_cam_weight;
    u8 pad1254[0x1310 - 0x1254];
    s32 look_cam_mode;
    u8 pad1314[0x1338 - 0x1314];
    u8 unk_1338[4];
    u8 unk_133C[0x19E4 - 0x133C];
    u8 state;
    u8 pad19E5[0x1A07 - 0x19E5];
    u8 firing;
    u8 wading;
    u8 pad1A09[0x1A14 - 0x1A09];
    u8 is_local;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 unk_1A40;
    u8 unk_1A41;
    u8 pad1A42[0x23C0 - 0x1A42];
    u8 unk_23C0[0x2460 - 0x23C0];
    MorphRayPlayer *unk_2460;
    u8 unk_2464;
    u8 pad2465[0x24C9 - 0x2465];
    u8 local_player;
    u8 pad24CA[0x2524 - 0x24CA];
    void *body_moby;
    P2528 *vehicle;
    u8 pad252C[0x2530 - 0x252C];
    MorphPlayerVehicle *own_camera;
    u8 pad2534[0x2544 - 0x2534];
    s32 player_index;
    s32 team;
    void *vehicle_mode;
};
typedef struct {
    vu0_v4 pos;
    u8 *moby;
    f32 unk_14;
    f32 unk_18;
    s16 timer;
    s16 unk_1E;
    u8 pad20[0x38 - 0x20];
    f32 player;
    u8 pad3C[0x44 - 0x3C];
    s32 timer2;
    f32 angle;
    f32 angle2;
    s32 phase;
    MorphRayPlayer *g;
    u8 unk_58;
    s8 unk_59;
    u8 unk_5A;
    u8 pad5B;
    s32 unk_5C;
} MorphRayVars;

extern s32 frame_count_mp;
__asm__(".extern D_L39_0024AA00, 4");
extern s32 morph_ray_update_frame_mp;
__asm__(".extern D_L39_0024AA04, 4");
extern void *morph_ray_held_moby_mp;
extern u8 hero_weapon_bits_decode_table[];
extern MorphRayPlayer *mp_player_objects[8] __attribute__((section(".sdata")));
extern void *coll_query_moby_list[];
extern struct MpWeaponTable mp_weapon_table[];
extern u8 mp_sound_state[];
extern f32 morph_meter_spin_speed_min;
extern f32 morph_meter_spin_speed_max;
extern s32 D_L39_0024AA20;
extern s32 D_L39_0024AA24;

extern void mp_player_find_by_moby(void *, void *);
extern void mp_hud_morph_meter_set(s32, f32, s32);
extern s32 hero_camera_option_active_mp(void *);
extern s32 pulse_color_step(f32, f32 *, s32 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern s32 gadget_event_take(void *, s32, s32, s32);
extern s32 gadget_event_firing_active(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_fire_anim_start_mp(void *, s32);
extern void moby_point_position(void *, s32, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length_xy(void *);
extern void mp_hero_target_apply(void *);
extern f32 vec_distance_squared(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage(void *, f32, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern s32 timer_tick(void *);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern f32 lerp(f32, f32, f32);
extern s32 colour_pulse_step(void *, s32, s32, f32);
extern void mp_hud_morph_victim_meter_set(s32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 rand_int_mp(s32, s32);
extern void morphed_critter_spawn_mp(void *, void *);
extern u8 *morph_creature_spawn(struct Moby *, s32);
extern void morph_beam_update(void *);
extern s32 sound_slot_is_playing_mp(void *, s32);
extern void sound_stop_mp(s32);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern void hero_fire_anim_stop_mp(void *);

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, which are unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 dec_00525690(u8 *scrambled) {
    MpScrambledValue buf;
    s32 n, k, m, i;
    u8 *d;
    u32 a, b;

    if (*scrambled == 0) return 0;
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)scrambled;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}


/*
 * Returns the weapon table entry for weapon_id, or its upgraded entry (index) when the player has
 * that weapon upgraded.
 */
static __inline__ struct MpWeaponTable *ent_00525690(MorphRayPlayer *player, s32 weapon_id) {
    return hero_weapon_upgraded_mp((u8 *)player, weapon_id) ? &mp_weapon_table[mp_weapon_table[weapon_id].mp_weapon_index2] : &mp_weapon_table[weapon_id];
}

/* Returns the player behind a moby (its guber of type 0), or 0 when the moby is not a player. */
static __inline__ MorphRayPlayer *pl_00525690(struct Moby *moby) {
    u8 *guber = (u8 *)moby_get_guber(moby);
    if (guber != 0 && (guber[3] & 0xF) == 0) return (MorphRayPlayer *)guber;
    return 0;
}

/* Per-frame update of the held moby of multiplayer weapon 9, probably the Morph-O-Ray. While
   firing it finds and keeps a target and drains a charge by the weapon's damage; when it runs
   out, the victim is turned into a creature (a player is marked instead). When not firing it
   releases the target and stops the sound. */
void morph_ray_update(struct Moby *moby) {
    MorphRayVars *data = moby->pvar;
    MorphRayPlayer *player = data->g;
    void *target = 0;
    struct DamageRecord *record = 0;
    MorphRayPlayer *held_player;
    s32 one;
    MorphRayPlayer *victim_hud;
    MorphRayPlayer *victim;

    morph_ray_update_frame_mp = frame_count_mp;
    morph_ray_held_moby_mp = moby;
    if (moby->state == 0) {
        data->player = 1.0f;
        mp_player_find_by_moby(moby, &data->g);
        player = data->g;
        moby->state = 1;
        data->unk_59 = -1;
        data->unk_5C = -1;
        data->unk_5A = 0;
        if (data->g->is_local) mp_hud_morph_meter_set(0, 0.0f, data->g->local_player);
    }
    if (hero_camera_option_active_mp(player)) {
        u8 hit;
        s32 r = pulse_color_step(150.0f, (f32 *)player->unk_1338, (s32 *)player->unk_133C, hit = player->look_cam_weight >= 0.7f && mp_is_valid_target(player->unk_122C, player->team));
        if (player->is_local) {
            reticle_marker_add(player->local_player, moby, r, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    timer_tick_short(&data->timer);
    one = 1;
    gadget_event_take(&player->unk_1A40, 0, one, 0);
    if ((u8)gadget_event_firing_active(&player->unk_1A40, 0)) {
        if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 0);
        if (player->firing == 0) hero_fire_anim_start_mp(player, -1);
        if (data->unk_1E == 0) data->unk_1E = one;
        if (data->timer == 0) data->timer = 12;
        moby_point_position(moby, 0, data);
        if ((dec_00525690(&player->state) ^ 1) == 0) player->vt->unk_34(player, 0x1D, 1, 0, 1);
        {
        vu0_v4 aim_dir;
        *(vu0_q *)&aim_dir = 0;
        {
            if ((dec_00525690(&player->state) ^ 0x1D) == 0) {
                MorphAimMatrix m;
                matrix_transpose_rotation(&m, player->unk_23C0);
                aim_dir.z = 1.0f;
                vec4_transform(&aim_dir, &aim_dir, &m);
            } else if (player->wading == 1) {
                vec_scale(&aim_dir, &moby->matrix[1], -1.0f);
            } else {
                aim_dir.x = 1.0f;
                vec_rotate_by_matrix(&aim_dir, &aim_dir, player->unk_380);
            }
        }
        data->angle = fast_atan2(aim_dir.x, aim_dir.y);
        data->angle2 = fast_atan2(vec_length_xy(&aim_dir), aim_dir.z);
        if (player->is_local == 0) {
            mp_hero_target_apply(player);
            if (player->hand_gun_target != 0 && mp_is_valid_target(player->hand_gun_target, player->team)) target = player->hand_gun_target;
        }
        {
        if (data->g->look_cam_mode != 0 && data->g->is_local != 0) {
            if (data->g->unk_122C != 0) {
                if (player->look_cam_weight > 0.7f && vec_distance(data, data->g->unk_122C + 0x10) < 12.0f) {
                    if (mp_is_valid_target(player->unk_122C, player->team)) target = data->g->unk_122C;
                } else if (vec_distance_squared(data, data->g->unk_122C + 0x10) < 6.25f) {
                    vu0_v4 a;
                    vu0_v4 b;
                    void *p;
                    MorphRayPlayer *e;
                    s32 id;
                    s32 n, i;
                    void **pp;

                    vec_scale(&a, &moby->matrix[1], -1.35f);
                    vec_add_ba(&a, &a, &moby->position);
                    vec_scale(&b, &moby->matrix[0], -0.275f);
                    vec_add_ab(&a, &a, &b);
                    p = player->body_moby;
                    id = player->player_index;
                    e = mp_player_objects[id];
                    id = e != 0 ? e->team : -1;
                    player_moby_lists_coll_on(id);
                    n = ball_damage(&a, 1.5f, 1, p, 0);
                    player_moby_lists_coll_off();
                    pp = coll_query_moby_list;
                    for (i = 0; i < n; i++) {
                        if (*pp != player->body_moby && mp_is_valid_target(*pp, player->team)) {
                            target = *pp;
                            break;
                        }
                        pp++;
                    }
                }
            }
        } else if (target == 0) {
            vu0_v4 tmp = data->pos;
            target = mp_aim_target_search((struct Moby *)moby, (vu0_v4 *)&tmp, &data->angle, &data->angle2);
        }
        }
        timer_tick(&data->timer2);
        if (data->moby != 0) {
            u8 host;
            held_player = pl_00525690(data->moby);
            if (data->moby == 0 || data->moby[0x20] == 0xFE || data->moby[0x20] == 0xFD
                || (held_player != 0 && ((held_player->vehicle != 0 && !(held_player->vehicle->unk_2F8 & 0x4000000))
                    || (host = held_player->own_camera != 0 ? (held_player->own_camera->unk_27B != 0 && (dec_00525690(&held_player->state) ^ 0x31) == 0) : 0)))) {
                data->moby = 0;
                data->timer2 = 0;
            }
        }
        if (target != 0 || data->timer2 != 0) {
            struct MpWeaponTable *e;
            if (target != 0) {
                record = moby_damage_record(target);
                if (target != data->moby && data->timer2 == 0) {
                    data->moby = target;
                    data->unk_14 = record->max_health;
                    data->unk_18 = record->health;
                    data->timer2 = 0x13;
                    if (data->unk_14 <= 1.0f) data->unk_18 = 0.0f;
                }
                player->hand_gun_target = target;
            }
            {
            f32 rate = 1.2f;
            e = ent_00525690(player, 9);
            data->unk_18 -= e->damage * 0.020000001f * rate;
            }
            if (data->unk_18 < 0.0f) data->unk_18 = 0.0f;
            /* Fraction of the target's health still to be drained. */
            data->player = data->unk_18 / data->unk_14;
        } else {
            data->player = 1.0f;
        }
        {
            s32 r = colour_pulse_step(&data->phase, D_L39_0024AA20, D_L39_0024AA24,
                                      lerp(morph_meter_spin_speed_min, morph_meter_spin_speed_max, data->player) * 0.017453292f * 0.020000001f);
            if (player->is_local) mp_hud_morph_meter_set(r, data->player, player->local_player);
        }
        victim_hud = pl_00525690(data->moby);
        if (victim_hud != 0 && victim_hud->is_local) mp_hud_morph_victim_meter_set(victim_hud->local_player, data->player);
        if (data->moby != 0 && data->unk_18 <= 0.0f) {
            moby_play_sound_mp(3, 0, moby);
            victim = pl_00525690(data->moby);
            if (victim != 0) {
                if (((victim->vehicle == 0 && victim->vehicle_mode == 0) || (victim->vehicle != 0 && (victim->vehicle->unk_2F8 & 0x4000000))) && record != 0) {
                    u8 *q;
                    u16 bits;
                    record->weapon = 9;
                    q = &player->unk_1A41;
                    if (*q == 0) {
                        bits = 0;
                    } else {
                        MpScrambledValue buf;
                        s32 n, k, m, i;
                        u8 *d;
                        u32 a0, b0;
                        n = *q;
                        k = ((u32)q - n) & 7;
                        m = n + 1;
                        d = buf.b;
                        for (i = 0; i < 24; i += 3) {
                            *d++ = hero_weapon_bits_decode_table[((k + i) & 7) * 209 + m];
                        }
                        a0 = buf.w[0] ^ (u32)q;
                        b0 = buf.w[1] ^ a0;
                        buf.w[0] = a0;
                        buf.w[1] = (b0 >> 16) / (((b0 ^ (b0 >> 16)) << 16) + 1);
                        bits = buf.h[2];
                    }
                    victim->unk_2460 = player;
                    victim->unk_2464 = (bits >> 9) & 1;
                    if (record->life_state == 1) {
                        if (rand_int_mp(1, 2) == 1) record->life_state = 4;
                        else record->life_state = 2;
                    }
                }
            } else {
                s32 ok = 1;
                if (record != 0 && record->life_state == 2) ok = 0;
                if (ok) {
                    if (rand_int_mp(1, 2) == 1) morphed_critter_spawn_mp(data->moby, player);
                    else morph_creature_spawn(data->moby, (s32)player);
                }
                data->moby = 0;
            }
        }
        morph_beam_update(moby);
        if (sound_slot_is_playing_mp(moby, data->unk_5C) == 0) data->unk_5C = moby_play_sound_mp(1, 4, moby);
        }
    } else {
        data->unk_58 = one;
        data->moby = 0;
        data->unk_1E = 0;
        data->timer2 = 0;
        if (data->unk_5C >= 0) {
            s32 id = data->unk_5C;
            if (id != -1 && ((MorphSoundSlot *)(mp_sound_state + (id << 7)))->unk_DC == moby && ((MorphSoundSlot *)(mp_sound_state + (id << 7)))->unk_D0 != 0) {
                sound_stop_mp(id);
            }
            data->unk_5C = -1;
        }
        if (moby->anim_flags & 2) moby_anim_blend_flags((u8 *)moby, 1, 0, 1, 0);
        hero_fire_anim_stop_mp(player);
        if (player->is_local) {
            f32 t = lerp(morph_meter_spin_speed_min, morph_meter_spin_speed_max, data->player) * 0.017453292f * 0.020000001f;
            s32 r = colour_pulse_step(&data->phase, D_L39_0024AA20, D_L39_0024AA24, t);
            mp_hud_morph_meter_set(r, 1.0f, player->local_player);
        }
    }
}
/* localdecomp:end func_L39_00525690 */

/* localdecomp:start func_L39_00526280 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos[12];
} MorphBeamChain;

extern MorphBeamChain morph_beam_points_mp[];

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2544];
    /* 0x2544 */ s32 unk_2544;
} MorphBeamResetVarsUnk54;


/*
 * When the restart flag (pvar +0x58) is set, lays the owner's 12-point beam chain out again in a
 * straight line from the start point, opposite the moby's forward row, and clears the beam's
 * counters.
 */
void morph_beam_reset(struct Moby *moby)
{
    vu0_v4 step;
    struct MorphBeamResetVars *data;
    s32 player_index;
    s32 i;
    vu0_q q1, q2;

    data = moby->pvar;
    player_index = 0;
    if ((u8 *)(void *)data->unk_54 != 0) {
        player_index = ((MorphBeamResetVarsUnk54 *)data->unk_54)->unk_2544;
    }
    if (data->unk_58 != 0) {
        data->unk_58 = 0;
        data->unk_30 = 1.0f;
        vec_scale(&step, moby->matrix, -data->unk_30);
        i = player_index;
        *(vu0_q *)&morph_beam_points_mp[i].pos[0] = *(vu0_q *)&data->unk_00;
        for (i = 1; i < 12; i++) {
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(morph_beam_points_mp[player_index].pos[i - 1]));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(step));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
            __asm__("sqc2 %1, %0" : "=m"(morph_beam_points_mp[player_index].pos[i]) : "j"(q2));
        }
        data->unk_3C = 0;
        data->unk_20 = 0;
        data->unk_24 = 0;
        data->unk_34 = 0;
        data->unk_2C = 0;
    }
}
/* localdecomp:end func_L39_00526280 */

/* localdecomp:start func_L39_00526340 */
#include "vu0.h"
typedef vu0_v4 V_00526340;
typedef struct MorphBeamVarsLocal {
    V_00526340 pos;
    struct Moby *target;
    u8 pad14[0x30 - 0x14];
    f32 unk_30;
    f32 angle;
    u8 pad38[0x48 - 0x38];
    f32 yaw;
    f32 pitch;
    u8 pad50[4];
    struct MpHero *g;
} MorphBeamVars;
extern f32 angle_wrap(f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_copy_unless_flag_mp(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 sphere_in_view_mp(void *, void *, f32);
extern void morph_beam_draw(struct Moby *);
extern void draw_callback_add(void *, void *);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern f32 rand_range_signed_mp(f32, f32);
extern struct Particle *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern struct Particle *particle_spawn_homing_spark(void *, s32, f32, f32, s32, s32, s32, f32 *, s32);
extern V_00526340 morph_beam_strand_a_mp_00526340[][12];
extern V_00526340 morph_beam_strand_b_mp_00526340[][12];
extern V_00526340 morph_beam_rings_mp[][12][20];
extern MorphSparkColors morph_beam_spark_colors_mp;
__asm__(".extern D_L39_00242930, 16");
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *particle_type_97_textures_mp __attribute__((section(".data")));


/* Copies one quadword from src to dst. */
static __inline__ void qcopy_00526340(void *dst, void *src) { *(vu0_q *)dst = *(vu0_q *)src; }

/* from rac2-decomp's func_L00_003C6B98 */
/* Simulates and builds the weapon's beam for one frame: a 12-point chain from the muzzle that
   bends toward the target or along the aim, rings of 20 points around it and two spiraling side
   strands. Queues the beam's draw callback when in view and spawns sparkles at the strand ends
   and sparks flowing from the muzzle. */
void morph_beam_update(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    V_00526340 bend;
    V_00526340 v10;
    V_00526340 v20;
    V_00526340 end_point;
    V_00526340 v40;
    struct Moby *skipped[128];
    V_00526340 v250;
    V_00526340 v260;
    V_00526340 v270;
    union {
        V_00526340 m[4];
        struct {
            MorphSparkColors cols;
            V_00526340 axis;
            V_00526340 perp;
        } tr;
    } u;
    s32 color = 0;
    s32 spark_life = 0;
    f32 r1;
    f32 ang;
    MorphBeamVars *data;
    struct MpHero *player;
    struct Moby *hit = 0;
    struct DamageRecord *r = 0;
    struct Particle *p = 0;
    s32 idx;
    s32 skipped_count;
    s32 i;
    s32 j = 0;
    s32 k = 0;
    s32 l = 0;
    s32 spark_rarity = 0;
    s32 spin = 0;
    f32 reach;
    f32 d;
    f32 len;
    f32 frac;
    f32 scale;
    f32 w;
    f32 spark_size;
    f32 view_dist;
    f32 step;

    data = moby->pvar;
    player = data->g;
    idx = 0;
    if (player != 0) {
        idx = player->player_index;
    }
    v20.x = 0.0f;
    v20.w = 1.0f;
    morph_beam_reset((u8 *)moby);
    data->angle = angle_wrap(data->angle + 0.20071286f);
    vec_set_length(&bend, &moby->matrix[1], -data->unk_30);
    if (data->target != 0 && (r = moby_damage_record(data->target)) != 0) {
        vec_scale(&v40, &data->target->matrix[2], r->aim_height);
        vec_add_ab(&end_point, &data->target->position, &v40);
    } else {
        dir_from_angles(&end_point, 12.0f, data->yaw, data->pitch);
        vec_add_ab(&end_point, &end_point, &data->pos);
    }
    skipped_count = 0;
    reach = 12.0f;
    i = 0;
    if (data->target == 0) {
        qcopy_00526340(&v40, &data->pos);
        for (; coll_line(&v40, &end_point, 0x14, player->body_moby, 0) != 0 && ++i < 7; ) {
            hit = (struct Moby *)coll_result.moby;
            if (hit != 0 && (hit->oclass == 0x10AA || hit->oclass == 0x1080)) {
                skipped[skipped_count] = hit;
                skipped_count++;
                *(void **)&hit->collision = 0;
                if (skipped_count < 0x80) {
                    qcopy_00526340(&v40, &coll_result.pos);
                    continue;
                }
            }
            vec_sub_ab(&v250, &data->pos, &coll_hit_point_mp);
            d = vec3_dot(&player->body_moby->matrix[2], &v250);
            vec_scale(&v260, &player->body_moby->matrix[2], d);
            vec_sub_ab(&v270, &v250, &v260);
            reach = vec_length(&v270);
            break;
        }
        for (l = 0; l < skipped_count; l++) {
            *(void **)&skipped[l]->collision = ((AimTargetClass *)skipped[l]->pclass)->collision;
        }
    } else {
        vec_sub_ba(&v40, &data->pos, &data->target->position);
        d = vec3_dot(&player->body_moby->matrix[2], &v40);
        vec_scale(&v250, &player->body_moby->matrix[2], d);
        vec_sub_ab(&v260, &v40, &v250);
        reach = vec_length(&v260);
    }
    data->unk_30 = reach * 0.08333f;
    qcopy_00526340(&morph_beam_points_mp[idx].pos[0], &data->pos);
    qcopy_00526340(&morph_beam_strand_a_mp_00526340[idx][0], &data->pos);
    qcopy_00526340(&morph_beam_strand_b_mp_00526340[idx][0], &data->pos);
    for (j = 1; j < 12; j++) {
        vec_copy_unless_flag_mp(&morph_beam_points_mp[idx].pos[j], &morph_beam_points_mp[idx].pos[j]);
        frac = (f32)j * 0.08333f;
        w = frac * (0.4f - 0.9f) + 0.9f;
        vec_sub_ab(&v10, &morph_beam_points_mp[idx].pos[j], &morph_beam_points_mp[idx].pos[j - 1]);
        if (j >= 7 && data->target != 0) {
            vec_sub_ab(&v40, &data->target->position, &morph_beam_points_mp[idx].pos[j]);
            vec_set_length(&v40, &v40, data->unk_30);
            vec3_lerp(&bend, &bend, &v40, 0.2f);
        }
        vec3_lerp(&v40, &v10, &bend, w);
        len = vec_length(&v40);
        if (len == 0.0f) {
            qcopy_00526340(&morph_beam_points_mp[idx].pos[j], &morph_beam_points_mp[idx].pos[j - 1]);
        } else {
            vec_scale(&v40, &v40, data->unk_30 / len);
            vec_add_ba(&morph_beam_points_mp[idx].pos[j], &morph_beam_points_mp[idx].pos[j - 1], &v40);
        }
        vec_sub_ab(&v250, &morph_beam_points_mp[idx].pos[j], &morph_beam_points_mp[idx].pos[j - 1]);
        vec3_cross(&v260, &v250, &player->gravity_dir);
        vec_set_length(&v260, &v260, frac * 1.184f + 0.05f);
        for (k = 0; k < 20; k++) {
            vec_rotate_axis(&v270, &v260, &v250, (f32)k * 0.31415921f);
            vec_add_ba(&morph_beam_rings_mp[idx][j][k], &v270, &morph_beam_points_mp[idx].pos[j]);
        }
        qcopy_00526340(&u.m[3], &morph_beam_points_mp[idx].pos[j]);
        vec_set_length(&u.m[0], &v250, 1.0f);
        vec_set_length(&u.m[1], &v260, 1.0f);
        vec3_cross(&u.m[2], &u.m[1], &u.m[0]);
        scale = frac * 0.49f + 0.01f;
        ang = angle_wrap(data->angle + (f32)j * 0.39968038f);
        v20.y = scale * fast_sin(ang);
        v20.z = scale * fast_cos(ang);
        vec4_transform(&morph_beam_strand_a_mp_00526340[idx][j], &v20, u.m);
        v20.z = -v20.z;
        vec4_transform(&morph_beam_strand_b_mp_00526340[idx][j], &v20, u.m);
    }
    qcopy_00526340(&v40, &moby->position);
    v40.w = 32.0f;
    spark_rarity = 2;
    if (sphere_in_view_mp(&v40, &view_dist, 64.0f) != -1) {
        if (!(view_dist < 256.0f)) {
            if (view_dist < 1024.0f) {
                spark_rarity = 4;
            } else {
                spark_rarity = 8;
            }
        }
    } else {
        spark_rarity = 0x80;
    }
    if (spark_rarity < 0x80) {
        draw_callback_add(morph_beam_draw, moby);
    }
    spark_size = rand_range_mp(0.1f, 1.7f);
    spin = rand_below_mp(2);
    if (spin == 0) {
        spin--;
    }
    if (rand_below_mp(spark_rarity) == 0) {
        qcopy_00526340(&v250, &morph_beam_strand_a_mp_00526340[idx][11]);
        p = particle_spawn_sparkle((u8 *)&v250, 0x19, spark_size * 0.1f, spark_size, 0x7F10107F, 0, spin, zero_vector, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp[7];
        }
        spin = -spin;
        p = particle_spawn_sparkle((u8 *)&v250, 0x19, spark_size * 0.07f, spark_size * 0.7f, 0x7F7F7F7F, 1, spin, zero_vector, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp[7];
        }
    }
    if (rand_below_mp(spark_rarity) == 0) {
        qcopy_00526340(&v250, &morph_beam_strand_b_mp_00526340[idx][11]);
        p = particle_spawn_sparkle((u8 *)&v250, 0x19, spark_size * 0.1f, spark_size, 0x7F104FFF, 0, spin, zero_vector, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp[7];
        }
        spin = -spin;
        p = particle_spawn_sparkle((u8 *)&v250, 0x19, spark_size * 0.07f, spark_size * 0.7f, 0x7F7F7F7F, 1, spin, zero_vector, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp[7];
        }
    }
    vec_sub_ab(&v260, &morph_beam_points_mp[idx].pos[1], &morph_beam_points_mp[idx].pos[0]);
    step = 0.2f * 1.2f;
    vec_set_length(&v260, &v260, step);
    if (rand_below_mp(spark_rarity) == 0) {
        vec_set_length(&v270, &moby->matrix[1], -0.25f);
        vec_add_ba(&v250, &morph_beam_points_mp[idx].pos[0], &v270);
        u.tr.cols = morph_beam_spark_colors_mp;
        color = u.tr.cols.c[rand_below_mp(5)];
        r1 = rand_range_signed_mp(0.0f, 0.2617994f);
        vec_rotate_axis(&u.tr.axis, &v260, &player->gravity_dir, rand_range_signed_mp(0.0f, 0.2617994f));
        vec3_cross(&u.tr.perp, &v260, &player->gravity_dir);
        vec_rotate_axis(&u.tr.axis, &u.tr.axis, &u.tr.perp, r1);
        spark_life = (s32)(reach * 1.2f / step);
        if (data->target != 0) {
            spark_life *= 3;
        }
        p = particle_spawn_homing_spark(&v250, spark_life, spark_size * 0.1f, spark_size, color, 0, spin, (f32 *)&u.tr.axis, (s32)data->target);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp[6];
        }
        p = particle_spawn_homing_spark(&v250, spark_life, spark_size * 0.07f, spark_size * 0.7f, 0x7F7F7F7F, 1, -spin, (f32 *)&u.tr.axis, (s32)data->target);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp[6];
        }
    }
}
/* localdecomp:end func_L39_00526340 */

/* localdecomp:start func_L39_00526FC0 */
#include "vu0.h"


extern vu0_v4 morph_beam_strand_a_mp[];
extern vu0_v4 morph_beam_strand_b_mp[];
extern vu0_v4 morph_beam_rings_draw_mp[][12][20];
extern void ribbon_draw_mp_00526FC0(void *, void *, s32, s32, f32, f32, f32, f32, s32, s32);
extern void morph_beam_nozzle_draw(struct Moby *);
extern long texture_tex0_get(s32);
extern void fx_quad_draw(void *, s32, s32);

/* Copies one vector from src to dst. */
static __inline__ void qcopy_00526FC0(vu0_v4 *dst, vu0_v4 *src) { *dst = *src; }

/* Draw callback for a live moby of class 0x10A7: draws its two side strands as ribbons, the
   nozzle glow, and the tube of textured quads between the beam's rings, skipping faces turned
   away from the camera and scrolling the texture. */
void morph_beam_draw(struct Moby *moby) {
    MorphBeamQuad quad;
    vu0_v4 d0;
    vu0_v4 d1;
    vu0_v4 n;
    vu0_v4 e;
    struct MorphBeamVars *data;
    u8 *player;
    s32 player_index;
    u32 col;
    s32 i, j, k;
    f32 y, u0, u1;

    if (moby == 0) return;
    if (moby->oclass != 0x10A7) return;
    if (moby->state == 0xFE) return;
    if (moby->state == 0xFD) return;
    data = moby->pvar;
    if (data == 0) return;
    player_index = 0;
    player = data->player;
    if (player != 0) player_index = ((struct MpHero *)player)->player_index;

    data->half_width -= 0.36f;
    if (data->half_width <= -8.0f) data->half_width += 8.0f;
    ribbon_draw_mp_00526FC0(&morph_beam_strand_a_mp[player_index * 12], player + 0x23A0, 0x80, 0x40, 0.05f, 0.4f, 0.9f, data->half_width, 0xC, 0x103FFF);
    col = 0x400000FF;
    ribbon_draw_mp_00526FC0(&morph_beam_strand_b_mp[player_index * 12], player + 0x23A0, 0x80, 0x40, 0.05f, 0.4f, 0.9f, data->half_width, 0xC, 0x10107F);
    morph_beam_nozzle_draw(moby);
    quad.tex = texture_tex0_get(0xD);
    quad.c = 0xFF9000000260;
    quad.d = 0x8000000048;
    quad.a = 0;
    quad.col[3] = col;
    quad.col[2] = col;
    quad.col[1] = col;
    quad.col[0] = col;

    y = data->unk_3C;
    data->unk_3C = y - 0.048f;
    if (data->unk_3C <= -8.0f) data->unk_3C += 8.0f;
    data->unk_20 -= 0.012f;
    if (data->unk_20 <= -7.0f) data->unk_20 += 7.0f;
    data->unk_24 += 0.012f;
    if (data->unk_24 >= 5.0f) data->unk_24 -= 5.0f;

    for (i = 2; i < 12; i++) {
        u0 = data->unk_20;
        u1 = data->unk_24;
        for (j = 0; j < 20; j++) {
            k = (j + 1) % 20;
            qcopy_00526FC0(&quad.pos[0], morph_beam_rings_draw_mp[player_index][i + 1] + j);
            qcopy_00526FC0(&quad.pos[1], morph_beam_rings_draw_mp[player_index][i + 1] + k);
            qcopy_00526FC0(&quad.pos[2], morph_beam_rings_draw_mp[player_index][i] + j);
            qcopy_00526FC0(&quad.pos[3], morph_beam_rings_draw_mp[player_index][i] + k);
            vec_sub_ba(&d0, &quad.pos[0], &quad.pos[1]);
            vec_sub_ab(&d1, &quad.pos[2], &quad.pos[1]);
            vec3_cross(&n, &d1, &d0);
            vec_sub_ab(&e, &quad.pos[1], player + 0x23A0);
            if (vec3_dot(&n, &e) >= 0.0f) {
                u0 += 0.05f;
                u1 += 0.05f;
            } else {
                f32 x;
                if (i == 11) {
                    quad.col[1] = 0xFF;
                    quad.col[0] = 0xFF;
                }
                x = y - 0.066667f;
                quad.uv[0][0] = y;
                quad.uv[0][1] = u0;
                quad.uv[1][0] = y;
                quad.uv[1][1] = u0 + 0.05f;
                quad.uv[2][0] = x;
                quad.uv[2][1] = u0;
                quad.uv[3][0] = x;
                quad.uv[3][1] = u0 + 0.05f;
                u0 += 0.05f;
                fx_quad_draw(&quad, 0, 0);
                quad.uv[0][0] = y;
                quad.uv[0][1] = u1;
                quad.uv[1][0] = y;
                quad.uv[1][1] = u1 + 0.05f;
                quad.uv[2][0] = x;
                quad.uv[2][1] = u1;
                quad.uv[3][0] = x;
                quad.uv[3][1] = u1 + 0.05f;
                u1 += 0.05f;
                fx_quad_draw(&quad, 0, 0);
            }
        }
        y += 0.066667f;
    }
}
/* localdecomp:end func_L39_00526FC0 */

/* localdecomp:start func_L39_00527460 */
#include "vu0.h"


typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    f32 uv[8];
    long tag[4];
} RibbonQuadMp;

extern void packet_set_gs_register(s32, unsigned long);

/* Draws a ribbon along count points, turned toward camera: first a thin strip (alpha line_alpha,
   texture offset by scroll), then a wider glow of half-width half_width over each segment
   (color, alpha glow_alpha), each segment lengthened at both ends by overlap times its length.
   Both fade out at the ends. */
void ribbon_draw_mp(vu0_v4 *points, vu0_v4 *camera, s32 line_alpha, s32 glow_alpha, s32 count, s32 color,
                       f32 unused, f32 half_width, f32 overlap, f32 scroll) {
    RibbonQuadMp line_quad;
    RibbonQuadMp glow_quad;
    vu0_v4 nrm;
    vu0_v4 h;
    vu0_v4 d0;
    vu0_v4 d1;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 d2;
    vu0_v4 g;
    vu0_v4 *p;
    s32 c1;
    s32 c2;
    s32 i;
    f32 len;
    f32 l0;
    f32 l1;
    f32 la;
    f32 lb;

    line_quad.tag[1] = texture_tex0_get(0xE);
    line_quad.tag[3] = 0x8000000048L;
    line_quad.tag[2] = 0xFF9000000260L;
    line_quad.tag[0] = 0;
    c1 = (line_alpha << 24) | 0x7F7F7F;
    line_quad.col[0] = line_quad.col[1] = line_quad.col[2] = line_quad.col[3] = c1;
    glow_quad.tag[1] = texture_tex0_get(0x10);
    glow_quad.tag[3] = line_quad.tag[3];
    glow_quad.tag[2] = line_quad.tag[2];
    glow_quad.tag[0] = line_quad.tag[0];
    c2 = color | (glow_alpha << 24);
    glow_quad.col[0] = glow_quad.col[1] = glow_quad.col[2] = glow_quad.col[3] = c2;
    glow_quad.uv[0] = 0.0f;
    glow_quad.uv[1] = 0.0f;
    glow_quad.uv[2] = 0.0f;
    glow_quad.uv[3] = 1.0f;
    glow_quad.uv[4] = 1.0f;
    glow_quad.uv[5] = 0.0f;
    glow_quad.uv[6] = 1.0f;
    glow_quad.uv[7] = 1.0f;
    line_quad.uv[0] = scroll + glow_quad.uv[0];
    line_quad.uv[1] = glow_quad.uv[1];
    line_quad.uv[2] = scroll + glow_quad.uv[2];
    line_quad.uv[3] = glow_quad.uv[3];
    line_quad.uv[4] = scroll + glow_quad.uv[4];
    line_quad.uv[5] = glow_quad.uv[5];
    line_quad.uv[6] = scroll + glow_quad.uv[6];
    line_quad.uv[7] = glow_quad.uv[7];

    vec_sub_ab(&d0, &points[0], camera);
    vec_sub_ab(&d1, &points[1], &points[0]);
    vec3_cross(&nrm, &d1, &d0);
    l0 = vec_length(&nrm);
    if (l0 != 0.0f) {
        l0 = 1.0f / l0;
    }
    vec_scale(&nrm, &nrm, l0 * 0.05f);
    vec_add_ba(&line_quad.v[0], &points[0], &nrm);
    vec_sub_ab(&line_quad.v[1], &points[0], &nrm);

    for (i = 1; i < count - 1; i++) {
        p = &points[i];
        vec_sub_ab(&d0, p, camera);
        vec_sub_ab(&d1, p + 1, p);
        vec3_cross(&nrm, &d1, &d0);
        l1 = vec_length(&nrm);
        if (l1 != 0.0f) {
            l1 = 1.0f / l1;
        }
        vec_scale(&nrm, &nrm, l1 * 0.05f);
        vec_add_ba(&line_quad.v[2], p, &nrm);
        vec_sub_ab(&line_quad.v[3], p, &nrm);
        if (i == 1) {
            line_quad.col[0] = line_quad.col[1] = 0x7F7F7F;
        } else if (i == count - 2) {
            line_quad.col[2] = line_quad.col[3] = 0x7F7F7F;
        } else if (i == 2) {
            line_quad.col[0] = line_quad.col[1] = c1;
        }
        fx_quad_draw(&line_quad, 0, 0);
        line_quad.v[0] = line_quad.v[2];
        line_quad.v[1] = line_quad.v[3];
    }

    for (i = 0; i < count - 1; i++) {
        p = &points[i];
        vec_sub_ab(&a, p, camera);
        vec_sub_ab(&b, p + 1, camera);
        la = vec_length(&a);
        lb = vec_length(&b);
        if (lb < la) {
            if (lb == 0.0f) {
                b = a;
            } else {
                vec_scale(&b, &b, la / lb);
            }
        } else {
            if (la == 0.0f) {
                a = b;
            } else {
                vec_scale(&a, &a, lb / la);
            }
        }
        vec_add_ba(&e, camera, &a);
        vec_add_ab(&f, camera, &b);
        vec_sub_ba(&d1, &f, &e);
        vec_scale(&g, &d1, overlap);
        vec_sub_ab(&e, &e, &g);
        vec_add_ab(&f, &f, &g);
        vec_sub_ba(&d2, camera, &e);
        vec3_cross(&nrm, &d2, &d1);
        len = vec_length(&nrm);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        vec_scale(&h, &nrm, half_width * len);
        vec_add_ba(&glow_quad.v[0], &e, &h);
        vec_sub_ab(&glow_quad.v[1], &e, &h);
        vec_add_ba(&glow_quad.v[2], &f, &h);
        vec_sub_ab(&glow_quad.v[3], &f, &h);
        if (i == 0) {
            glow_quad.col[0] = glow_quad.col[1] = color;
        } else if (i == count - 2) {
            glow_quad.col[2] = glow_quad.col[3] = color;
        } else if (i == 1) {
            glow_quad.col[0] = glow_quad.col[1] = c2;
        }
        fx_quad_draw(&glow_quad, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L39_00527460 */

/* localdecomp:start func_L39_00527A38 */
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 unk_50, unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
} MorphNozzleQuad;
extern vu0_v4 morph_beam_nozzle_corners_mp[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x54];
    /* 0x54 */ u8 *player;
} MorphBeamNozzleDrawVars;


/* Draws the glow at the start of the beam: a yellow quad and a smaller white one, oriented from
   the chain's first point toward the player's camera. */
void morph_beam_nozzle_draw(struct Moby *moby) {
    MorphNozzleQuad quad;
    vu0_v4 matrix[4];
    vu0_v4 p;
    vu0_v4 d;
    u8 *player;
    s32 player_index;
    s32 i;
    vu0_v4 *c;

    player = ((MorphBeamNozzleDrawVars *)moby->pvar)->player;
    player_index = 0;
    if (player != 0) {
        player_index = ((struct MpHero *)player)->player_index;
    }
    quad.tex0 = texture_tex0_get(0xB);
    c = morph_beam_nozzle_corners_mp;
    quad.unk_88 = 0x8000000048L;
    quad.unk_80 = 0xFF9000000260L;
    quad.c[3] = 0x7F207F7F;
    quad.c[2] = 0x7F207F7F;
    quad.c[1] = 0x7F207F7F;
    quad.c[0] = 0x7F207F7F;
    quad.unk_70 = 0;
    quad.unk_50 = 0.0f;
    quad.unk_54 = 0.0f;
    quad.unk_58 = 0.0f;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_64 = 0.0f;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    vec_set_length(&d, &moby->matrix[1], -0.5f);
    vec_add_ba(&matrix[3], &morph_beam_points_mp[player_index].pos[0], &d);
    vec_sub_ba(&d, player + 0x23A0, &matrix[3]);
    vec_set_length(&matrix[0], &d, 1.0f);
    vec3_cross(&matrix[1], &matrix[0], player + 0x250);
    vec_set_length(&matrix[1], &matrix[1], -1.0f);
    vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
    for (i = 0; i < 4; i++) {
        vec_scale(&p, &c[i], 0.4f);
        vec4_transform(&quad.m[i], &p, matrix);
    }
    fx_quad_draw(&quad, 0, 0);
    quad.c[3] = -1;
    quad.c[2] = -1;
    quad.c[1] = -1;
    quad.c[0] = -1;
    for (i = 0; i < 4; i++) {
        vec_scale(&p, &c[i], 0.1f);
        vec4_transform(&quad.m[i], &p, matrix);
    }
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L39_00527A38 */

/* localdecomp:start func_L39_00527C88 */

extern s32 damage_queue_get(void *, s32, s32);
extern void morph_creature_burst();
extern void blob_shadow_add(void *, f32);
extern f32 angle_add(f32, f32);
extern void moby_yaw_turn_towards(void *, f32, f32, void *, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 move_with_collision_mp(void *, void *, void *, f32, s32, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void moby_gravity_up(void *, void *, s32);
extern s32 collision_hit_material(void);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
__asm__(".extern D_L39_002429C0, 16");
extern s32 D_L39_002429C0;

/* Update for the small creature a morphed moby becomes: it idles and wanders, reacts when the
   player who morphed it is within 2 units, and follows the ground. It bursts when damaged, when
   it starts on certain collision materials or when it leaves the 2 to 1021 world bounds. */
void morph_creature_update(struct Moby *moby) {
    vu0_v4 t0;
    vu0_v4 t1;
    vu0_v4 pos;
    vu0_v4 t30;
    vu0_v4 t40;
    MpIsValidTargetMorphCreatureVars *pvars;
    MorphCreatureOwner *morpher;
    void *turn_state;
    f32 r2;
    s32 n;

    pvars = moby->pvar;
    if (damage_queue_get(moby, 0x8010000, 0)) {
        morph_creature_burst(moby);
        return;
    }
    morpher = pvars->morpher;
    fast_atan2(moby->position.x - morpher->posA0.x, moby->position.y - morpher->posA0.y);
    blob_shadow_add(moby, 0.5f);
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->anim_flags & 2) {
            r2 = rand_range_mp(0.0f, 100.0f);
            if (r2 >= 0.0f && r2 < 20.0f) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            if (r2 >= 20.0f && r2 < 50.0f) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            if (r2 >= 50.0f && r2 < 100.0f) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
        if (vec_distance_xy(&moby->position, &morpher->posA0) < 2.0f && D_L39_002429C0 == 0 && non_flat_gravity_mp == 0) {
            moby_set_state(moby, 2, -1);
            moby_anim_blend(moby, 2, 0, 8);
            moby->anim_speed = 0.75f;
        }
        if (timer_tick(&pvars->timer)) {
            if (D_L39_002429C0 == 0 && non_flat_gravity_mp == 0) {
                if (rand_below_mp(2)) {
                    moby_set_state(moby, 5, -1);
                    pvars->timer = (rand_int_mp(400, 600) * 5 + 2) / 6;
                    moby_anim_blend(moby, 2, 0, 8);
                    moby->anim_speed = 0.75f;
                } else {
                    moby_set_state(moby, 6, -1);
                    pvars->timer = (rand_int_mp(180, 360) * 5 + 2) / 6;
                    moby_anim_blend(moby, 3, 0, 8);
                }
            }
        }
        break;
    case 6:
        if (moby->anim_flags & 2) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 1, -1);
            pvars->timer = (rand_int_mp(120, 600) * 5 + 2) / 6;
            moby_anim_blend(moby, rand_below_mp(2), 0, 8);
        }
        break;
    case 5:
        if (moby->anim_flags & 2) {
            moby_anim_blend(moby, 2, 0, 8);
            moby->anim_speed = 0.75f;
        }
        if (vec_distance_xy(&moby->position, &morpher->posA0) < 2.0f) {
            moby_set_state(moby, 2, -1);
            moby->anim_speed = 0.1f;
            moby_anim_blend(moby, 2, 0, 8);
        }
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 1, -1);
            pvars->timer = (rand_int_mp(400, 600) * 5 + 2) / 6;
        }
        turn_state = pvars->unk_78;
        moby_yaw_turn_towards(moby, angle_add(moby->rotation.z, rand_range_mp(-30.0f, 30.0f) * 0.0174532924f), 0.000209439531f, turn_state, 0.000628318579f, 0.0157079641f);
        vec_set_length(&t1, &moby->matrix[0], 0.00500000035f);
        vec_add_ba(&t0, &moby->position, &t1);
        pos = moby->position;
        if (move_with_collision_mp(moby, &moby->position, &t0, 0.1f, 2, 0.7f, 0.25f, 0.52359879f)) {
            if (coll_sphere_push(&moby->position, 1, moby, 0.5f) && (struct Moby *)coll_result.moby != 0) {
                moby->position = pos;
            }
        } else {
            moby_yaw_turn_towards(moby, angle_add(moby->rotation.z, rand_range_mp(20.0f, 135.0f) * 0.0174532924f), 6.98131698e-05f, turn_state, 0.000628318579f, 0.0157079641f);
        }
        break;
    case 2:
        if (vec_distance_xy(&moby->position, &morpher->posA0) < 2.0f) {
            turn_state = pvars->unk_78;
            moby_yaw_turn_towards(moby, angle_add(moby->rotation.z, rand_range_mp(-30.0f, 30.0f) * 0.0174532924f), 0.000209439531f, turn_state, 0.000628318579f, 0.0157079641f);
            vec_set_length(&t1, &moby->matrix[0], 0.00500000035f);
            vec_add_ba(&t0, &moby->position, &t1);
            pos = moby->position;
            if (move_with_collision_mp(moby, &moby->position, &t0, 0.5f, 2, 0.7f, 0.25f, 0.52359879f)) {
                if (coll_sphere_push(&moby->position, 1, moby, 0.5f) && (struct Moby *)coll_result.moby != 0) {
                    moby->position = pos;
                }
            } else {
                moby_yaw_turn_towards(moby, angle_add(moby->rotation.z, rand_range_mp(-90.0f, -10.0f) * 0.0174532924f), 8.37758125e-05f, turn_state, 0.000628318579f, 0.0157079641f);
            }
        } else {
            moby->anim_speed = 1.0f;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        moby_gravity_up(moby, &pos, 0);
        vec_set_length(&pos, &pos, 4.0f);
        vec_add_ba(&t30, &moby->position, &pos);
        vec_set_length(&pos, &pos, -1.0f);
        vec_add_ba(&t40, &moby->position, &pos);
        if (coll_line(&t40, &t30, 0, moby, 0)) {
            if ((struct Moby *)coll_result.moby != morpher->unk_2524) {
                moby->position = coll_result.pos;
            }
        }
        n = collision_hit_material();
        if (n > 0 && n != 10 && D_L39_002429C0 == 0) {
            morph_creature_burst(moby);
            return;
        }
        moby_set_state(moby, 0, -1);
        break;
    }
    if (D_L39_002429C0 == 0 && non_flat_gravity_mp == 0) {
        pos = moby->position;
        pos.z += 0.5f;
        moby->position.z = raycast_down_height_front(&pos, 0, 0, 0.5f);
    }
    if (moby->position.x < 2.0f || 1021.0f < moby->position.x || moby->position.y < 2.0f || 1021.0f < moby->position.y ||
        moby->position.z < 2.0f || 1021.0f < moby->position.z) {
        morph_creature_burst(moby);
    }
}
/* localdecomp:end func_L39_00527C88 */

/* localdecomp:start func_L39_005285A8 */
extern u8 *moby_spawn(s32, s32);
extern void moby_init(u8 *, s32);
extern void mat4_from_mat3(void *, void *);
extern void matrix_to_angles(void *, void *);
extern f32 rand_angle_mp(void);
extern void func_L39_005B49A8(void *, s32, s32);
extern void moby_remove(void *);
extern void moby_update_bounds(void *);
extern void morph_creature_list_add(s32);
extern u8 morph_creature_class_slot_mp[];
extern s32 mp_moby_class_headers[];
extern s32 mp_moby_class_update_functions[];
__asm__(".extern D_L39_002429C0, 16");

/* Turns the victim moby into a creature for the given player: spawns it at the same position and
   orientation, adds it to the creature list, removes or flags the original, and returns the
   creature (0 when no moby slot is free). */
u8 *morph_creature_spawn(struct Moby *victim, s32 player) {
    struct Moby *creature = moby_spawn(0x10AA, 0xA0);
    struct MorphCreatureVars *pvars;
    u8 kind;
    vu0_q buf[4];
    struct DamageRecord *record;
    if (creature != 0) {
        pvars = creature->pvar;
        kind = creature->class_slot;
        moby_init(creature, 0x1080);
        creature->class_slot = morph_creature_class_slot_mp[0];
        creature->pclass = mp_moby_class_headers[creature->class_slot];
        creature->update = mp_moby_class_update_functions[kind];
        creature->pvar = pvars;
        creature->update_dist = 0x7F;
        creature->draw_dist = 0x7F;
        creature->in_view = 1;
        creature->anim_speed = rand_range_mp(0.85f, 1.15f);
        *(vu0_q *)&creature->position = *(vu0_q *)&victim->position;
        if (D_L39_002429C0 != 0 || non_flat_gravity_mp != 0) {
            mat4_from_mat3(buf, &victim->matrix[0]);
            matrix_to_angles(buf, &creature->rotation);
        } else {
            qzero(&creature->rotation);
            creature->rotation.z = rand_angle_mp();
        }
        creature->state = 0;
        pvars->unk_76 = 0;
        pvars->unk_74 = rand_int_mp(100, 250);
        pvars->unk_90 = 500;
        pvars->unk_94 = 25;
        pvars->player = player;
        pvars->unk_7C = 0;
        pvars->unk_98 = 0;
        creature->state = 4;
        morph_creature_list_add((s32)creature);
        creature->collision = creature->pclass->collision;
        pvars->unk_88 = 1.0f;
        pvars->unk_80 = -1;
        record = moby_damage_record(victim);
        record->weapon = 9;
        if (creature->mode_flags & 0x1000) {
            func_L39_005B49A8(victim, 0, 3);
        }
        if (record != 0 && record->life_state == 1) {
            record->life_state = 2;
        } else {
            moby_remove(victim);
        }
        pvars->victim = victim;
        moby_update_bounds(creature);
    }
    return creature;
}
/* localdecomp:end func_L39_005285A8 */

/* localdecomp:start func_L39_005287B0 */
#include "vu0.h"
extern s32 morph_creature_count;
extern struct GameCameraMp game_camera;
__asm__(".extern D_L39_0024AA70, 4");
extern f32 morph_burst_debris_speed;
__asm__(".extern D_L39_0024AA74, 4");
extern f32 morph_burst_debris_rise_speed;
extern void particle_spawn_growing_mp(void *, void *, s32, s32, s32, f32);
extern void particle_spawn_pulled_puff_mp(void *, void *, s32);
extern void morph_creature_list_remove(s32);
/* Bursts a morphed creature into two sprays of particles, fewer the more creatures are alive,
   takes it off the creature list and removes its moby. */
void morph_creature_burst(struct Moby *creature) {
    vu0_v4 v0;
    vu0_v4 v1;
    s32 i;
    f32 a, b, c;
    f32 ang, spd, dir, s;

    for (i = 0; i < 0x21 - morph_creature_count; i++) {
        a = rand_range_mp(0.0f, 0.37f);
        b = rand_angle_mp();
        c = rand_angle_mp();
        dir_from_angles(&v1, a, b, c);
        v1.z += rand_range_mp(0.35f, 0.6f);
        vec_add_ba(&v1, &v1, &creature->position);
        a = rand_range_mp(0.002f, 0.020000001f);
        b = rand_angle_mp();
        c = rand_angle_mp();
        dir_from_angles(&v0, a, b, c);
        particle_spawn_growing_mp(&v1, &v0, 0x4F20507F, 0x102F, rand_int_mp(0x19, 0x2F), 150000.0f);
    }
    for (i = 0; i < 0x32 - morph_creature_count; i++) {
        ang = fast_atan2(game_camera.x - creature->position.x, game_camera.y - creature->position.y);
        rand_range_signed_mp(1.0f, 2.0f);
        v0.x = creature->position.x + rand_range_signed_mp(0.0f, 0.15f);
        v0.y = creature->position.y + rand_range_signed_mp(0.0f, 0.15f);
        v0.z = creature->position.z + rand_range_signed_mp(0.0f, 0.15f);
        s = morph_burst_debris_speed;
        spd = s * 0.020000001f;
        dir = angle_add(ang, rand_range_signed_mp(0.0f, -1.5707964f));
        v1.x = fast_cos(dir) * spd;
        v1.y = fast_sin(dir) * spd;
        s = morph_burst_debris_rise_speed;
        v1.z = s * 0.020000001f;
        particle_spawn_pulled_puff_mp(&v0, &v1, 0xFA);
    }
    morph_creature_list_remove((s32)creature);
    moby_remove(creature);
}
/* localdecomp:end func_L39_005287B0 */
