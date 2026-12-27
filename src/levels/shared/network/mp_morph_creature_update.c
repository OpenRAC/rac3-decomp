#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_morph_creature_update.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0051CEF8 */
#include "vu0.h"
#include "structs/guber.h"


typedef struct MorphCreatureAttacker MorphCreatureAttacker;


typedef struct {
    u32 unk_00;
} I_0051CEF8;

typedef struct {
    u8 pad0[0x2D8];
    I_0051CEF8 *unk_2D8;
    u8 pad2DC[0x34];
    f32 unk_310;
} MorphCreatureVehicleGuber;


extern struct MpHero *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern u8 mp_game_cameras[];
extern struct Moby *coll_hit_moby __attribute__((section(".data")));
extern f32 morph_creature_move_speed;
__asm__(".extern D_L39_0024A860, 4");
extern f32 morph_creature_accel;
__asm__(".extern D_L39_0024A864, 4");
extern f32 morph_creature_anim_speed;
__asm__(".extern D_L39_0024A868, 4");
extern f32 morph_creature_fall_height;
__asm__(".extern D_L39_0024A86C, 4");
extern f32 morph_creature_height;
__asm__(".extern D_L39_0024A870, 4");
extern f32 morph_creature_radius;
__asm__(".extern D_L39_0024A874, 4");
extern f32 morph_creature_step_height;
__asm__(".extern D_L39_0024A878, 4");

extern void mp_morph_creature_remove(void *, s32, s32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern MorphCreatureAttacker *moby_owner_guber(void *);
extern void blob_shadow_add(void *, f32);
extern s32 timer_tick(void *);
extern void hero_morph_end_send_mp(void *, s32, s32, s32);
extern void matrix_from_angles(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int_mp(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 hero_pad_button_for_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern MorphCreatureVehicleGuber *moby_get_guber(void *);
extern void mp_hero_clear_move_speeds(void *);
extern s32 rand_below_mp(s32);
extern void hero_stick_move_mp(void *, s32, f32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_velocity_mp(void *, f32);
extern s32 moby_move_collide_mp(void *, void *, void *, f32, f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 moby_state_entered(void *);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_camera_publish_mp(void *);

/* Update of the moby that stands in for a morphed multiplayer player (probably the Morph-O-Ray
   creature). Ends the morph on damage, timeout or a fast class 0x107C/0x107E moby; otherwise
   runs its idle, button-action, airborne and falling states, moving it with the player's stick,
   and copies its position and rotation to the player. */
void mp_morph_creature_update(struct Moby *moby) {
    MpMorphCreatureUpdateMorphCreatureVars *pvars = *(MpMorphCreatureUpdateMorphCreatureVars **)&moby->pvar;
    struct MpHero *player = mp_player_objects[pvars->mp_player_object_index];
    MorphCreatureAttacker *attacker_guber;
    struct MobyHit *hit;
    MorphCreatureVehicleGuber *guber;
    struct Moby *touching;
    s32 buttons;
    s32 jump_mask;
    s32 anim;
    u8 is_local;
    s32 move_result;
    f32 roll;
    MorphCreatureMove move;
    vu0_v4 correction;

    if (pvars->unk_84 > 0 || player == 0 || player->unk_2458 == 0) {
        mp_morph_creature_remove(moby, pvars->unk_84 == 2, pvars->unk_84 == 3);
        return;
    }
    if (player->is_local != 0) {
        hit = damage_queue_get(moby, 0xB030001, 0);
        if (hit != 0) {
            if (hit->attacker != 0) {
                attacker_guber = moby_owner_guber(hit->attacker);
            } else {
                attacker_guber = 0;
            }
            if (attacker_guber == 0 || attacker_guber->vt->unk_1C(attacker_guber, player->team) == 0
                || (hit->attacker != 0 && hit->attacker->oclass == 0x18AB)) {
                *(u32 *)&player->killer_uid = attacker_guber != 0 ? attacker_guber->unk_00 : 0xFFFFFFFF;
                player->unk_24D0 = -1;
                hero_morph_end_send_mp(player, 0, 0, 0);
                return;
            }
        }
    }
    moby->hit = 0xFF;
    blob_shadow_add(moby, 0.5f);
    timer_tick(&pvars->unk_80);
    if (pvars->unk_80 == 0 && player != 0 && player->is_local != 0) {
        hero_morph_end_send_mp(player, 1, 0, 0);
        return;
    }
    is_local = player->is_local;
    if (is_local != 0) {
        vu0_v4 *pos = &moby->position;
        player->position = *pos;
        player->rotation = moby->rotation;
        player->can_look = 2;
        matrix_from_angles(((u8 *)&player->matrix_x), &player->rotation);
        if (moby->in_view != 0 && vec_distance_squared(mp_game_cameras, pos) < 144.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 11;
        }
    } else {
        if (moby->in_view != 0 && vec_distance_squared(mp_game_cameras, &moby->position) < 144.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 11;
        }
    }

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->anim_speed = 1.0f;
        if (((MorphCreaturePad *)player->pad)->hands_off_stick == 0) {
            moby_set_state(moby, 4, -1);
            pvars->unk_90 = (rand_int_mp(400, 600) * 5 + 2) / 6;
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 3);
            }
            moby->anim_speed = morph_creature_anim_speed;
        } else {
            jump_mask = hero_pad_button_for_mp(0x40, 0);
            buttons = ((MorphCreaturePad *)player->pad)->pressed;
            if (buttons & jump_mask) {
                moby_set_state(moby, 6, -1);
                pvars->unk_90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 3);
                }
            } else if (buttons & 0x80) {
                moby_set_state(moby, 5, -1);
                pvars->unk_90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
            } else if (buttons & 0x20) {
                moby_set_state(moby, 7, -1);
                pvars->unk_90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            } else if (moby->anim_flags & 2) {
                roll = rand_range_mp(0.0f, 100.0f);
                if (0.0f <= roll && roll < 50.0f) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                }
                if (50.0f <= roll && roll < 100.0f) {
                    if (moby->cur_seq != 1) {
                        moby_anim_blend(moby, 1, 0, 8);
                    }
                }
            }
        }
        move.a = moby->position;
        move.a.z += 0.5f;
        if (coll_sphere_push(&move.a, 4, moby, morph_creature_radius) == 0) {
            break;
        }
        touching = coll_hit_moby;
        if (touching == 0) {
            break;
        }
        if (touching->oclass != 0x107C && touching->oclass != 0x107E) {
            break;
        }
        guber = moby_get_guber(touching);
        if (fabs_asm(guber->unk_310) > 0.06000000238418579f) {
            *(u32 *)&player->killer_uid = guber->unk_2D8 != 0 ? guber->unk_2D8->unk_00 : 0xFFFFFFFF;
            player->unk_24D0 = -1;
            hero_morph_end_send_mp(player, 0, 1, 0);
        }
        break;
    case 5:
        mp_hero_clear_move_speeds(player);
        if ((moby->anim_flags & 2) && moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        if (timer_tick(&pvars->unk_90) != 0) {
            moby_set_state(moby, 1, -1);
            pvars->unk_90 = (rand_int_mp(120, 600) * 5 + 2) / 6;
            if (moby->cur_seq != rand_below_mp(2)) {
                moby_anim_blend(moby, rand_below_mp(2), 0, 8);
            }
        }
        break;
    case 6:
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 1, -1);
            pvars->unk_90 = (rand_int_mp(120, 600) * 5 + 2) / 6;
            if (moby->cur_seq != rand_below_mp(2)) {
                anim = rand_below_mp(2);
                goto set_anim;
            }
        }
        goto tail4;
    case 7:
        mp_hero_clear_move_speeds(player);
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 1, -1);
            pvars->unk_90 = (rand_int_mp(120, 600) * 5 + 2) / 6;
            if (moby->cur_seq != rand_below_mp(2)) {
                moby_anim_blend(moby, rand_below_mp(2), 0, 8);
            }
        }
        break;
    case 4:
        if (((MorphCreaturePad *)player->pad)->hands_off_stick != 0) {
            moby_set_state(moby, 1, -1);
            pvars->unk_90 = (rand_int_mp(400, 600) * 5 + 2) / 6;
        }
        moby->anim_speed = morph_creature_anim_speed;
        jump_mask = hero_pad_button_for_mp(0x40, 0);
        buttons = ((MorphCreaturePad *)player->pad)->pressed;
        if (buttons & jump_mask) {
            moby_set_state(moby, 6, -1);
            pvars->unk_90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
        } else if (buttons & 0x80) {
            moby_set_state(moby, 5, -1);
            pvars->unk_90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        } else if (buttons & 0x20) {
            moby_set_state(moby, 7, -1);
            pvars->unk_90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
            anim = 4;
            if (moby->cur_seq != anim) {
            set_anim:
                moby_anim_blend(moby, anim, 0, 8);
            }
        }
    tail4:
        hero_stick_move_mp(player, 0, morph_creature_move_speed * 0.020000001415610313f);
        hero_turn_towards_mp(player, 0, 0.14400000870227814f, 0.36f, 0.24434609711170197f);
        moby->rotation.z = player->rotation.z;
        hero_approach_speed_mp(player, morph_creature_accel * 0.014800000935792923f, morph_creature_accel * 0.012f);
        hero_set_velocity_mp(player, 99999.0f);
        vec_add_ba(&move.a, &moby->position, &player->velocity);
        move.b = moby->position;
        pvars->unk_7C = -0.04000000283122063f;
        move.a.z += pvars->unk_7C;
        move_result = moby_move_collide_mp(moby, &move, player, morph_creature_radius, morph_creature_step_height, morph_creature_height, -1.0f);
        if (move_result >= 3) {
            hero_morph_end_send_mp(player, 0, 1, move_result == 4);
            return;
        }
        if (pvars->unk_7C < 0.0f && (move_result == 0 || move_result == 1)) {
            if (morph_creature_fall_height < moby->position.z - raycast_down_height_front(&moby->position, 0, moby, 0.5f)) {
                pvars->unk_7C = 0.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        if (player->is_local == 0) {
            vec_sub_ba(&correction, &player->received_position, &moby->position);
            vec_scale(&correction, &correction, 0.1f);
            vec_add_ab(&moby->position, &moby->position, &correction);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_7C = 0.0f;
        }
        pvars->unk_7C -= 0.00392f;
        hero_stick_move_mp(player, 0, morph_creature_move_speed * 0.5f * 0.020000001415610313f);
        hero_turn_towards_mp(player, 0, 0.14400000870227814f, 0.36f, 0.24434609711170197f);
        moby->rotation.z = player->rotation.z;
        hero_approach_speed_mp(player, morph_creature_accel * 0.014800000935792923f, morph_creature_accel * 0.012f);
        hero_set_velocity_mp(player, 99999.0f);
        vec_add_ba(&move.a, &moby->position, &player->velocity);
        if (0.0f < player->ground_speed && moby->position.z - raycast_down_height_front(&moby->position, 0, 0, 0.5f) < 0.4f) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 3);
            }
        } else {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
        }
        move.a.z += pvars->unk_7C;
        move_result = moby_move_collide_mp(moby, &move, player, morph_creature_radius, morph_creature_step_height, morph_creature_height, -1.0f);
        if (move_result >= 3) {
            hero_morph_end_send_mp(player, 0, 1, move_result == 4);
            return;
        }
        if (move_result == 2) {
            pvars->unk_7C = 0.0f;
            moby_set_state(moby, 0, -1);
        }
        break;
    }

    if (moby->state == 1 || moby->state == 7 || moby->state == 5) {
        if (morph_creature_fall_height < moby->position.z - raycast_down_height_front(&moby->position, 0, moby, 0.5f)) {
            pvars->unk_7C = 0.0f;
            moby_set_state(moby, 3, -1);
        }
    }
    if (player != 0) {
        player->position = moby->position;
        player->rotation = moby->rotation;
        hero_l39_ground_probe_mp(player);
        hero_camera_publish_mp(player);
        ((MpMorphCreatureUpdateView *)player->own_camera)->moby = moby;
        ((MpMorphCreatureUpdateView *)player->own_camera)->unk_254 = 0;
        ((MpMorphCreatureUpdateView *)player->own_camera)->unk_27B = 1;
    }
}
/* localdecomp:end func_L39_0051CEF8 */

/* localdecomp:start func_L39_0051DB38 */
#include "vu0.h"
#include "structs/guber.h"
extern struct Moby *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(vu0_v4 *, vu0_v4 *, s32, s32, s32);
extern void mp_morph_list_add(struct Moby *);
extern void moby_update_bounds(struct Moby *);
extern vu0_v4 coll_hit_point_mp[];
extern s32 net_time[];

/* Spawns the stand-in moby (class 0x1080) for morphed player a1 at moby a0, adds it to the live
   list and returns it, or 0 if none is free. a2 is the time the morph was sent, used to age it
   by the network delay. */
struct Moby *mp_morph_creature_spawn(struct Moby *source, struct MpHero *player, s32 sent_time) {
    struct Moby *moby = moby_spawn(0x1080, 0xA0);
    MorphCreatureSpawnVars *pvars;
    vu0_v4 tmp;
    f32 age_seconds;

    if (moby != 0) {
        moby->update_dist = 0x7F;
        moby->draw_dist = 0x7F;
        moby->in_view = 1;
        pvars = moby->pvar;
        moby->position = source->position;
        moby->rotation = source->rotation;
        moby->rotation.x = 0.0f;
        moby->rotation.y = 0.0f;
        if (player->magnet_mode != 0) {
            vec_set_length(&moby->position, &player->matrix_z, 1.5f);
            vec_add_ab(&moby->position, &moby->position, &player->position);
        }
        tmp = moby->position;
        tmp.z += 1.0f;
        if (coll_line(&tmp, &moby->position, 2, 0, 0)) {
            vec_set_length(&tmp, &coll_hit_point_mp[2], 0.005f);
            vec_add_ab(&moby->position, &coll_hit_point_mp[0], &tmp);
        }
        moby->state = 0;
        pvars->unk_76 = 0;
        pvars->unk_74 = rand_int_mp(100, 250);
        pvars->unk_90 = 500;
        pvars->unk_94 = 25;
        pvars->unk_7C = 0;
        pvars->unk_98 = 0;
        pvars->player_index = player->player_index;
        moby->state = 3;
        mp_morph_list_add(moby);
        moby->collision = moby->pclass->collision;
        pvars->unk_88 = 1.0f;
        age_seconds = (f32)(sent_time - net_time[0]) / 1000.0f;
        if (age_seconds < 0.0f) {
            age_seconds = 0.017f;
        }
        pvars->unk_80 = age_seconds * 50.0f;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_0051DB38 */

/* localdecomp:start func_L39_0051DD30 */
#include "vu0.h"
#include "structs/guber.h"

extern vu0_q coll_hit_position;
extern u8 hero_value_decode_table[];
extern s32 mp_morph_moby_count;
extern struct GameCameraMp game_camera;
extern f32 coll_sphere_cast(f32, void *, void *, s32, void *);
extern void hero_clear_weapons_mp(void *);
extern struct DamageRecord *moby_damage_record(void *);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void hero_die_mp(void *, s32);
extern f32 rand_angle_mp(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_growing_mp(void *, void *, s32, s32, s32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_pulled_puff_mp(void *, void *, s32);
extern void mp_morph_list_remove(void *);
extern void moby_remove(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x9C];
    /* 0x9C */ s32 mp_player_object_index;
} MpMorphCreatureRemoveVars;


/* the 5-step byte decode of an obfuscated u32, as in matched `mp_is_valid_target` */
static __inline__ u32 dec5_0051DD30(u8 *p) {
    union { u8 b[8]; u32 w[2]; } buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)p;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Ends a morphed player's stand-in moby: puts the player back at its position (a1 nonzero also
   revives him with an effect), throws a burst of particles and debris, drops it from the live
   list and removes it. Carried over from rac2-decomp's func_003320F0. */
void mp_morph_creature_remove(void *moby_ptr, s32 revive, s32 a2) {
    struct Moby *moby = moby_ptr;
    struct MpHero *player;
    struct DamageRecord *q;
    s32 i;
    f32 radius, yaw, pitch, p1, p2;

    player = (struct MpHero *)mp_player_objects[((MpMorphCreatureRemoveVars *)moby->pvar)->mp_player_object_index];
    if (player != 0) {
        player->unk_2458 = 0;
        if (player->is_local) {
            MpMorphCreatureRemoveView b;
            MpMorphCreatureRemoveView a;
            {
                a.q = *(vu0_q *)&moby->position;
                b.q = a.q;
                a.f.z += 2.0f;
                if (coll_sphere_cast(player->radius, &a, &b, 0, moby) < 1.0f) {
                    *(vu0_q *)&moby->position = coll_hit_position;
                }
                *(vu0_q *)&player->position = *(vu0_q *)&moby->position;
                *(vu0_q *)&player->rotation = *(vu0_q *)&moby->rotation;
            }
        }
        if (revive) {
            hero_clear_weapons_mp(player);
            q = moby_damage_record((void *)player->body_moby);
            if (q) q->life_state = 1;
            if (player->is_local) {
                player->can_look = 1;
                hero_place_mp(player, &moby->position, &moby->rotation, 0, 1, 1, 0);
            }
        } else {
            u8 ok;
            struct PickupRecord *t = player->own_camera;
            if ((ok = t != 0 ? (t->unk_27B != 0 && (dec5_0051DD30(&player->state) ^ 0x31) == 0) : 0)) {
                *(vu0_q *)&player->position = *(vu0_q *)&moby->position;
                *(vu0_q *)&player->rotation = *(vu0_q *)&moby->rotation;
                hero_die_mp(player, 0);
                (((s32 (*)(void *, s32, s32, s32, s32)) ((struct GuberVtable *) player->vtable)->set_state))(player, 0x76, 0, 1, 0);
                if (player->is_local == 0) player->can_look = 2;
            }
        }
    }
    {
        MpMorphCreatureRemoveView b;
        MpMorphCreatureRemoveView a;
        {
            for (i = 0; i < 0x21 - mp_morph_moby_count; i++) {
                radius = rand_range_mp(0.0f, 0.37f);
                yaw = rand_angle_mp();
                pitch = rand_angle_mp();
                dir_from_angles(&a, radius, yaw, pitch);
                a.f.z += rand_range_mp(0.35f, 0.6f);
                vec_add_ba(&a, &a, &moby->position);
                radius = rand_range_mp(0.002f, 0.020000001f);
                yaw = rand_angle_mp();
                pitch = rand_angle_mp();
                dir_from_angles(&b, radius, yaw, pitch);
                particle_spawn_growing_mp(&a, &b, 0x4F20507F, 0x102F, rand_int_mp(0x19, 0x2F), 150000.0f);
            }
            for (i = 0; i < 0x32 - mp_morph_moby_count; i++) {
                p1 = fast_atan2(game_camera.x - moby->position.x, game_camera.y - moby->position.y);
                rand_range_signed_mp(1.0f, 2.0f);
                b.f.x = moby->position.x + rand_range_signed_mp(0.0f, 0.15f);
                b.f.y = moby->position.y + rand_range_signed_mp(0.0f, 0.15f);
                b.f.z = moby->position.z + rand_range_signed_mp(0.0f, 0.15f);
                p2 = angle_add(p1, rand_range_signed_mp(0.0f, -1.5707964f));
                a.f.x = fast_cos(p2) * 0.16000001f;
                a.f.y = fast_sin(p2) * 0.16000001f;
                a.f.z = 0.18f;
                particle_spawn_pulled_puff_mp(&b.q, &a.q, 0xFA);
            }
        }
    }
    mp_morph_list_remove(moby);
    moby_remove(moby);
}
/* localdecomp:end func_L39_0051DD30 */
