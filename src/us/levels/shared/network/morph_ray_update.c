#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/network_types.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `morph_ray_update` in src/levels/shared/network/mp_is_valid_target.c: 60 Hz
 * values (15 and 0x17 frames, 1/60 s steps).
 */
/* localdecomp:start func_L39_005251E8 */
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
    u8 *unk_10;
    f32 unk_14;
    f32 unk_18;
    s16 unk_1C;
    s16 unk_1E;
    u8 pad20[0x38 - 0x20];
    f32 player;
    u8 pad3C[0x44 - 0x3C];
    s32 unk_44;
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

extern s32 frame_count_mp_us;
__asm__(".extern D_L39_0024AB10, 4");
extern s32 morph_ray_update_frame_mp_us;
__asm__(".extern D_L39_0024AB14, 4");
extern void *morph_ray_held_moby_mp_us;
extern u8 hero_value_decode_table_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern MorphRayPlayer *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern void *coll_query_moby_list_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern u8 mp_sound_state_us[];
extern f32 morph_meter_spin_speed_min_us;
extern f32 morph_meter_spin_speed_max_us;
extern s32 D_L39_0024AB30_005251E8;
extern s32 D_L39_0024AB34_005251E8;

extern void mp_player_find_by_moby(void *, void *);
extern void mp_hud_morph_meter_set(s32, f32, s32);
extern s32 hero_camera_option_active_mp_us(void *);
extern s32 mp_is_valid_target(void *, s32);
extern s32 pulse_color_step_us(f32, f32 *, s32 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 timer_tick_short_us(void *);
extern s32 gadget_event_take_us(void *, s32, s32, s32);
extern s32 gadget_event_firing_active(void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void hero_fire_anim_start_mp_us(void *, s32);
extern void moby_point_position_us(void *, s32, void *);
extern void matrix_transpose_rotation_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void mp_hero_target_apply(void *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage_us(void *, f32, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern s32 timer_tick_us(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern f32 lerp_us(f32, f32, f32);
extern s32 colour_pulse_step(void *, s32, s32, f32);
extern void mp_hud_morph_victim_meter_set(s32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 rand_int_mp_us(s32, s32);
extern void morphed_critter_spawn_mp_us(void *, void *);
extern u8 *morph_creature_spawn_us(u8 *, s32);
extern void morph_beam_update_us(void *);
extern s32 sound_slot_is_playing_mp(void *, s32);
extern void sound_stop_mp(s32);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern void hero_fire_anim_stop_mp(void *);

static __inline__ u32 dec_005251E8(u8 *q) {
    MpScrambledValue buf;
    s32 n, k, m, i;
    u8 *d;
    u32 a, b;

    if (*q == 0) return 0;
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}


static __inline__ struct MpWeaponTable *ent_005251E8(MorphRayPlayer *g, s32 id) {
    return hero_weapon_upgraded_mp_us((u8 *)g, id) ? &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2] : &mp_weapon_table_us[id];
}

static __inline__ MorphRayPlayer *pl_005251E8(void *m) {
    u8 *x = (u8 *)moby_get_guber(m);
    if (x != 0 && (x[3] & 0xF) == 0) return (MorphRayPlayer *)x;
    return 0;
}

/* Per-frame update of the held moby of multiplayer weapon 9, probably the Morph-O-Ray. While
   firing it finds and keeps a target and drains a charge by the weapon's damage; when it runs
   out, the victim is turned into a creature (a player is marked instead). When not firing it
   releases the target and stops the sound. */
void morph_ray_update_us(struct Moby *o) {
    MorphRayVars *v = o->pvar;
    MorphRayPlayer *g = v->g;
    void *target = 0;
    struct DamageRecord *info = 0;
    MorphRayPlayer *h1;
    s32 one;
    MorphRayPlayer *h2;
    MorphRayPlayer *h3;

    morph_ray_update_frame_mp_us = frame_count_mp_us;
    morph_ray_held_moby_mp_us = o;
    if (o->state == 0) {
        v->player = 1.0f;
        mp_player_find_by_moby(o, &v->g);
        g = v->g;
        o->state = 1;
        v->unk_59 = -1;
        v->unk_5C = -1;
        v->unk_5A = 0;
        if (v->g->is_local) mp_hud_morph_meter_set(0, 0.0f, v->g->local_player);
    }
    if (hero_camera_option_active_mp_us(g)) {
        u8 hit;
        s32 r = pulse_color_step_us(150.0f, (f32 *)g->unk_1338, (s32 *)g->unk_133C, hit = g->look_cam_weight >= 0.7f && mp_is_valid_target(g->unk_122C, g->team));
        if (g->is_local) {
            reticle_marker_add(g->local_player, o, r, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    timer_tick_short_us(&v->unk_1C);
    one = 1;
    gadget_event_take_us(&g->unk_1A40, 0, one, 0);
    if ((u8)gadget_event_firing_active(&g->unk_1A40, 0)) {
        if (o->cur_seq != 2) moby_anim_blend_us(o, 2, 0, 0);
        if (g->firing == 0) hero_fire_anim_start_mp_us(g, -1);
        if (v->unk_1E == 0) v->unk_1E = one;
        if (v->unk_1C == 0) v->unk_1C = 15;
        moby_point_position_us(o, 0, v);
        if ((dec_005251E8(&g->state) ^ 1) == 0) g->vt->unk_34(g, 0x1D, 1, 0, 1);
        {
        vu0_v4 dir;
        *(vu0_q *)&dir = 0;
        {
            if ((dec_005251E8(&g->state) ^ 0x1D) == 0) {
                MorphAimMatrix m;
                matrix_transpose_rotation_us(&m, g->unk_23C0);
                dir.z = 1.0f;
                vec4_transform_us(&dir, &dir, &m);
            } else if (g->wading == 1) {
                vec_scale_us(&dir, &o->matrix[1], -1.0f);
            } else {
                dir.x = 1.0f;
                vec_rotate_by_matrix_us(&dir, &dir, g->unk_380);
            }
        }
        v->angle = fast_atan2_us(dir.x, dir.y);
        v->angle2 = fast_atan2_us(vec_length_xy_us(&dir), dir.z);
        if (g->is_local == 0) {
            mp_hero_target_apply(g);
            if (g->hand_gun_target != 0 && mp_is_valid_target(g->hand_gun_target, g->team)) target = g->hand_gun_target;
        }
        {
        if (v->g->look_cam_mode != 0 && v->g->is_local != 0) {
            if (v->g->unk_122C != 0) {
                if (g->look_cam_weight > 0.7f && vec_distance_us(v, v->g->unk_122C + 0x10) < 12.0f) {
                    if (mp_is_valid_target(g->unk_122C, g->team)) target = v->g->unk_122C;
                } else if (vec_distance_squared(v, v->g->unk_122C + 0x10) < 6.25f) {
                    vu0_v4 a;
                    vu0_v4 b;
                    void *p;
                    MorphRayPlayer *e;
                    s32 id;
                    s32 n, i;
                    void **pp;

                    vec_scale_us(&a, &o->matrix[1], -1.35f);
                    vec_add_ba(&a, &a, &o->position);
                    vec_scale_us(&b, &o->matrix[0], -0.275f);
                    vec_add_ab(&a, &a, &b);
                    p = g->body_moby;
                    id = g->player_index;
                    e = mp_player_objects_us[id];
                    id = e != 0 ? e->team : -1;
                    player_moby_lists_coll_on(id);
                    n = ball_damage_us(&a, 1.5f, 1, p, 0);
                    player_moby_lists_coll_off();
                    pp = coll_query_moby_list_us;
                    for (i = 0; i < n; i++) {
                        if (*pp != g->body_moby && mp_is_valid_target(*pp, g->team)) {
                            target = *pp;
                            break;
                        }
                        pp++;
                    }
                }
            }
        } else if (target == 0) {
            vu0_v4 tmp = v->pos;
            target = mp_aim_target_search(o, &tmp, &v->angle, &v->angle2);
        }
        }
        timer_tick_us(&v->unk_44);
        if (v->unk_10 != 0) {
            u8 host;
            h1 = pl_005251E8(v->unk_10);
            if (v->unk_10 == 0 || v->unk_10[0x20] == 0xFE || v->unk_10[0x20] == 0xFD
                || (h1 != 0 && ((h1->vehicle != 0 && !(h1->vehicle->unk_2F8 & 0x4000000))
                    || (host = h1->own_camera != 0 ? (h1->own_camera->unk_27B != 0 && (dec_005251E8(&h1->state) ^ 0x31) == 0) : 0)))) {
                v->unk_10 = 0;
                v->unk_44 = 0;
            }
        }
        if (target != 0 || v->unk_44 != 0) {
            struct MpWeaponTable *e;
            if (target != 0) {
                info = moby_damage_record_us(target);
                if (target != v->unk_10 && v->unk_44 == 0) {
                    v->unk_10 = target;
                    v->unk_14 = info->max_health;
                    v->unk_18 = info->health;
                    v->unk_44 = 0x17;
                    if (v->unk_14 <= 1.0f) v->unk_18 = 0.0f;
                }
                g->hand_gun_target = target;
            }
            {
            f32 rate = 1.2f;
            e = ent_005251E8(g, 9);
            v->unk_18 -= e->damage * 0.016666668f * rate;
            }
            if (v->unk_18 < 0.0f) v->unk_18 = 0.0f;
            v->player = v->unk_18 / v->unk_14;
        } else {
            v->player = 1.0f;
        }
        {
            s32 r = colour_pulse_step(&v->phase, D_L39_0024AB30_005251E8, D_L39_0024AB34_005251E8,
                                      lerp_us(morph_meter_spin_speed_min_us, morph_meter_spin_speed_max_us, v->player) * 0.017453292f * 0.016666668f);
            if (g->is_local) mp_hud_morph_meter_set(r, v->player, g->local_player);
        }
        h2 = pl_005251E8(v->unk_10);
        if (h2 != 0 && h2->is_local) mp_hud_morph_victim_meter_set(h2->local_player, v->player);
        if (v->unk_10 != 0 && v->unk_18 <= 0.0f) {
            moby_play_sound_mp(3, 0, o);
            h3 = pl_005251E8(v->unk_10);
            if (h3 != 0) {
                if (((h3->vehicle == 0 && h3->vehicle_mode == 0) || (h3->vehicle != 0 && (h3->vehicle->unk_2F8 & 0x4000000))) && info != 0) {
                    u8 *q;
                    u16 bits;
                    info->weapon = 9;
                    q = &g->unk_1A41;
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
                            *d++ = hero_weapon_bits_decode_table_us[((k + i) & 7) * 209 + m];
                        }
                        a0 = buf.w[0] ^ (u32)q;
                        b0 = buf.w[1] ^ a0;
                        buf.w[0] = a0;
                        buf.w[1] = (b0 >> 16) / (((b0 ^ (b0 >> 16)) << 16) + 1);
                        bits = buf.h[2];
                    }
                    h3->unk_2460 = g;
                    h3->unk_2464 = (bits >> 9) & 1;
                    if (info->life_state == 1) {
                        if (rand_int_mp_us(1, 2) == 1) info->life_state = 4;
                        else info->life_state = 2;
                    }
                }
            } else {
                s32 ok = 1;
                if (info != 0 && info->life_state == 2) ok = 0;
                if (ok) {
                    if (rand_int_mp_us(1, 2) == 1) morphed_critter_spawn_mp_us(v->unk_10, g);
                    else morph_creature_spawn_us(v->unk_10, (s32)g);
                }
                v->unk_10 = 0;
            }
        }
        morph_beam_update_us(o);
        if (sound_slot_is_playing_mp(o, v->unk_5C) == 0) v->unk_5C = moby_play_sound_mp(1, 4, o);
        }
    } else {
        v->unk_58 = one;
        v->unk_10 = 0;
        v->unk_1E = 0;
        v->unk_44 = 0;
        if (v->unk_5C >= 0) {
            s32 id = v->unk_5C;
            if (id != -1 && ((MorphSoundSlot *)(mp_sound_state_us + (id << 7)))->unk_DC == o && ((MorphSoundSlot *)(mp_sound_state_us + (id << 7)))->unk_D0 != 0) {
                sound_stop_mp(id);
            }
            v->unk_5C = -1;
        }
        if (o->anim_flags & 2) moby_anim_blend_flags((u8 *)o, 1, 0, 1, 0);
        hero_fire_anim_stop_mp(g);
        if (g->is_local) {
            f32 t = lerp_us(morph_meter_spin_speed_min_us, morph_meter_spin_speed_max_us, v->player) * 0.017453292f * 0.016666668f;
            s32 r = colour_pulse_step(&v->phase, D_L39_0024AB30_005251E8, D_L39_0024AB34_005251E8, t);
            mp_hud_morph_meter_set(r, 1.0f, g->local_player);
        }
    }
}
/* localdecomp:end func_L39_005251E8 */
