#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_morph_creature_update.h"

/* localdecomp:start func_L39_0051CEF8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0051CEF8;

typedef struct {
    u8 pad0[0xAA];
    s16 type;
} MorphCreatureTouchedMoby;

typedef struct {
    u8 pad0[0x7C];
    f32 f7C;
    s32 f80;
    s32 f84;
    u8 pad88[0x8];
    s32 f90;
    u8 pad94[0x8];
    s32 f9C;
} MorphCreatureVars;

typedef struct {
    u8 pad0[0x10];
    V4_0051CEF8 pos;
    u8 b20;
    u8 pad21[0x10];
    u8 b31;
    u8 pad32[0x11];
    u8 b43;
    u8 pad44[0x4];
    f32 f48;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[0x7];
    MorphCreatureVars *pv;
    u8 pad6C[0x3];
    u8 b6F;
    u8 pad70[0x38];
    u8 bA8;
    u8 padA9[0x47];
    V4_0051CEF8 vF0;
} MorphCreatureMoby;

typedef struct {
    u8 pad0[0x240];
    MorphCreatureMoby *f240;
    u8 pad244[0x10];
    s32 f254;
    u8 pad258[0x23];
    u8 b27B;
} C_0051CEF8;

typedef struct {
    u8 pad0[0x1A4];
    s32 f1A4;
    u8 pad1A8[0x2C];
    s32 f1D4;
} MorphCreaturePad;

typedef struct {
    u8 pad0[0x20];
    u8 v20[0x80];
    V4_0051CEF8 vA0;
    V4_0051CEF8 vB0;
    u8 padC0[0x60];
    V4_0051CEF8 v120;
    u8 pad130[0xE84];
    f32 fFB4;
    u8 padFB8[0xA52];
    u8 b1A0A;
    u8 pad1A0B[0x9];
    u8 b1A14;
    u8 pad1A15[0xA43];
    s32 f2458;
    u8 pad245C[0x70];
    u32 f24CC;
    s32 f24D0;
    u8 pad24D4[0x5C];
    C_0051CEF8 *f2530;
    MorphCreaturePad *f2534;
    u8 pad2538[0x10];
    s32 f2548;
    u8 pad254C[0x27E4];
    V4_0051CEF8 v4D30;
} MorphCreaturePlayer;

typedef struct MorphCreatureAttacker MorphCreatureAttacker;
typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(MorphCreatureAttacker *, s32);
} MorphCreatureAttackerVtbl;
struct MorphCreatureAttacker {
    u32 f0;
    u8 pad4[0x10];
    MorphCreatureAttackerVtbl *vt;
};

typedef struct {
    u8 pad0[0x20];
    MorphCreatureTouchedMoby *f20;
} MorphCreatureHit;

typedef struct {
    u32 f0;
} I_0051CEF8;

typedef struct {
    u8 pad0[0x2D8];
    I_0051CEF8 *f2D8;
    u8 pad2DC[0x34];
    f32 f310;
} MorphCreatureVehicleGuber;

typedef struct {
    V4_0051CEF8 a;
    V4_0051CEF8 b;
} MorphCreatureMove;

extern MorphCreaturePlayer *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern u8 mp_game_cameras[];
extern MorphCreatureTouchedMoby *coll_hit_moby __attribute__((section(".data")));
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
extern void *damage_queue_get(void *, s32, s32);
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
void mp_morph_creature_update(MorphCreatureMoby *moby) {
    MorphCreatureVars *pvars = moby->pv;
    MorphCreaturePlayer *player = mp_player_objects[pvars->f9C];
    MorphCreatureAttacker *attacker_guber;
    MorphCreatureHit *hit;
    MorphCreatureVehicleGuber *guber;
    MorphCreatureTouchedMoby *touching;
    s32 buttons;
    s32 jump_mask;
    s32 anim;
    u8 is_local;
    s32 move_result;
    f32 roll;
    MorphCreatureMove move;
    V4_0051CEF8 correction;

    if (pvars->f84 > 0 || player == 0 || player->f2458 == 0) {
        mp_morph_creature_remove(moby, pvars->f84 == 2, pvars->f84 == 3);
        return;
    }
    if (player->b1A14 != 0) {
        hit = damage_queue_get(moby, 0xB030001, 0);
        if (hit != 0) {
            if (hit->f20 != 0) {
                attacker_guber = moby_owner_guber(hit->f20);
            } else {
                attacker_guber = 0;
            }
            if (attacker_guber == 0 || attacker_guber->vt->f1C(attacker_guber, player->f2548) == 0
                || (hit->f20 != 0 && hit->f20->type == 0x18AB)) {
                player->f24CC = attacker_guber != 0 ? attacker_guber->f0 : 0xFFFFFFFF;
                player->f24D0 = -1;
                hero_morph_end_send_mp(player, 0, 0, 0);
                return;
            }
        }
    }
    moby->bA8 = 0xFF;
    blob_shadow_add(moby, 0.5f);
    timer_tick(&pvars->f80);
    if (pvars->f80 == 0 && player != 0 && player->b1A14 != 0) {
        hero_morph_end_send_mp(player, 1, 0, 0);
        return;
    }
    is_local = player->b1A14;
    if (is_local != 0) {
        V4_0051CEF8 *pos = &moby->pos;
        player->vA0 = *pos;
        player->vB0 = moby->vF0;
        player->b1A0A = 2;
        matrix_from_angles(player->v20, &player->vB0);
        if (moby->b31 != 0 && vec_distance_squared(mp_game_cameras, pos) < 144.0f) {
            moby_ground_probe(moby);
            moby->b6F = 11;
        }
    } else {
        if (moby->b31 != 0 && vec_distance_squared(mp_game_cameras, &moby->pos) < 144.0f) {
            moby_ground_probe(moby);
            moby->b6F = 11;
        }
    }

    switch (moby->b20) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->f48 = 1.0f;
        if (player->f2534->f1D4 == 0) {
            moby_set_state(moby, 4, -1);
            pvars->f90 = (rand_int_mp(400, 600) * 5 + 2) / 6;
            if (moby->b43 != 2) {
                moby_anim_blend(moby, 2, 0, 3);
            }
            moby->f48 = morph_creature_anim_speed;
        } else {
            jump_mask = hero_pad_button_for_mp(0x40, 0);
            buttons = player->f2534->f1A4;
            if (buttons & jump_mask) {
                moby_set_state(moby, 6, -1);
                pvars->f90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
                if (moby->b43 != 5) {
                    moby_anim_blend(moby, 5, 0, 3);
                }
            } else if (buttons & 0x80) {
                moby_set_state(moby, 5, -1);
                pvars->f90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
                if (moby->b43 != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
            } else if (buttons & 0x20) {
                moby_set_state(moby, 7, -1);
                pvars->f90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
                if (moby->b43 != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            } else if (moby->b60 & 2) {
                roll = rand_range_mp(0.0f, 100.0f);
                if (0.0f <= roll && roll < 50.0f) {
                    if (moby->b43 != 0) {
                        moby_anim_blend(moby, 0, 0, 8);
                    }
                }
                if (50.0f <= roll && roll < 100.0f) {
                    if (moby->b43 != 1) {
                        moby_anim_blend(moby, 1, 0, 8);
                    }
                }
            }
        }
        move.a = moby->pos;
        move.a.z += 0.5f;
        if (coll_sphere_push(&move.a, 4, moby, morph_creature_radius) == 0) {
            break;
        }
        touching = coll_hit_moby;
        if (touching == 0) {
            break;
        }
        if (touching->type != 0x107C && touching->type != 0x107E) {
            break;
        }
        guber = moby_get_guber(touching);
        if (fabs_asm(guber->f310) > 0.06000000238418579f) {
            player->f24CC = guber->f2D8 != 0 ? guber->f2D8->f0 : 0xFFFFFFFF;
            player->f24D0 = -1;
            hero_morph_end_send_mp(player, 0, 1, 0);
        }
        break;
    case 5:
        mp_hero_clear_move_speeds(player);
        if ((moby->b60 & 2) && moby->b43 != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        if (timer_tick(&pvars->f90) != 0) {
            moby_set_state(moby, 1, -1);
            pvars->f90 = (rand_int_mp(120, 600) * 5 + 2) / 6;
            if (moby->b43 != rand_below_mp(2)) {
                moby_anim_blend(moby, rand_below_mp(2), 0, 8);
            }
        }
        break;
    case 6:
        if (moby->b60 & 2) {
            moby_set_state(moby, 1, -1);
            pvars->f90 = (rand_int_mp(120, 600) * 5 + 2) / 6;
            if (moby->b43 != rand_below_mp(2)) {
                anim = rand_below_mp(2);
                goto set_anim;
            }
        }
        goto tail4;
    case 7:
        mp_hero_clear_move_speeds(player);
        if (moby->b60 & 2) {
            moby_set_state(moby, 1, -1);
            pvars->f90 = (rand_int_mp(120, 600) * 5 + 2) / 6;
            if (moby->b43 != rand_below_mp(2)) {
                moby_anim_blend(moby, rand_below_mp(2), 0, 8);
            }
        }
        break;
    case 4:
        if (player->f2534->f1D4 != 0) {
            moby_set_state(moby, 1, -1);
            pvars->f90 = (rand_int_mp(400, 600) * 5 + 2) / 6;
        }
        moby->f48 = morph_creature_anim_speed;
        jump_mask = hero_pad_button_for_mp(0x40, 0);
        buttons = player->f2534->f1A4;
        if (buttons & jump_mask) {
            moby_set_state(moby, 6, -1);
            pvars->f90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
            if (moby->b43 != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
        } else if (buttons & 0x80) {
            moby_set_state(moby, 5, -1);
            pvars->f90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
            if (moby->b43 != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        } else if (buttons & 0x20) {
            moby_set_state(moby, 7, -1);
            pvars->f90 = (rand_int_mp(180, 360) * 5 + 2) / 6;
            anim = 4;
            if (moby->b43 != anim) {
            set_anim:
                moby_anim_blend(moby, anim, 0, 8);
            }
        }
    tail4:
        hero_stick_move_mp(player, 0, morph_creature_move_speed * 0.020000001415610313f);
        hero_turn_towards_mp(player, 0, 0.14400000870227814f, 0.36f, 0.24434609711170197f);
        moby->vF0.z = player->vB0.z;
        hero_approach_speed_mp(player, morph_creature_accel * 0.014800000935792923f, morph_creature_accel * 0.012f);
        hero_set_velocity_mp(player, 99999.0f);
        vec_add_ba(&move.a, &moby->pos, &player->v120);
        move.b = moby->pos;
        pvars->f7C = -0.04000000283122063f;
        move.a.z += pvars->f7C;
        move_result = moby_move_collide_mp(moby, &move, player, morph_creature_radius, morph_creature_step_height, morph_creature_height, -1.0f);
        if (move_result >= 3) {
            hero_morph_end_send_mp(player, 0, 1, move_result == 4);
            return;
        }
        if (pvars->f7C < 0.0f && (move_result == 0 || move_result == 1)) {
            if (morph_creature_fall_height < moby->pos.z - raycast_down_height_front(&moby->pos, 0, moby, 0.5f)) {
                pvars->f7C = 0.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        if (player->b1A14 == 0) {
            vec_sub_ba(&correction, &player->v4D30, &moby->pos);
            vec_scale(&correction, &correction, 0.1f);
            vec_add_ab(&moby->pos, &moby->pos, &correction);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            pvars->f7C = 0.0f;
        }
        pvars->f7C -= 0.00392f;
        hero_stick_move_mp(player, 0, morph_creature_move_speed * 0.5f * 0.020000001415610313f);
        hero_turn_towards_mp(player, 0, 0.14400000870227814f, 0.36f, 0.24434609711170197f);
        moby->vF0.z = player->vB0.z;
        hero_approach_speed_mp(player, morph_creature_accel * 0.014800000935792923f, morph_creature_accel * 0.012f);
        hero_set_velocity_mp(player, 99999.0f);
        vec_add_ba(&move.a, &moby->pos, &player->v120);
        if (0.0f < player->fFB4 && moby->pos.z - raycast_down_height_front(&moby->pos, 0, 0, 0.5f) < 0.4f) {
            if (moby->b43 != 2) {
                moby_anim_blend(moby, 2, 0, 3);
            }
        } else {
            if (moby->b43 != 0) {
                moby_anim_blend(moby, 0, 0, 3);
            }
        }
        move.a.z += pvars->f7C;
        move_result = moby_move_collide_mp(moby, &move, player, morph_creature_radius, morph_creature_step_height, morph_creature_height, -1.0f);
        if (move_result >= 3) {
            hero_morph_end_send_mp(player, 0, 1, move_result == 4);
            return;
        }
        if (move_result == 2) {
            pvars->f7C = 0.0f;
            moby_set_state(moby, 0, -1);
        }
        break;
    }

    if (moby->b20 == 1 || moby->b20 == 7 || moby->b20 == 5) {
        if (morph_creature_fall_height < moby->pos.z - raycast_down_height_front(&moby->pos, 0, moby, 0.5f)) {
            pvars->f7C = 0.0f;
            moby_set_state(moby, 3, -1);
        }
    }
    if (player != 0) {
        player->vA0 = moby->pos;
        player->vB0 = moby->vF0;
        hero_l39_ground_probe_mp(player);
        hero_camera_publish_mp(player);
        player->f2530->f240 = moby;
        player->f2530->f254 = 0;
        player->f2530->b27B = 1;
    }
}
/* localdecomp:end func_L39_0051CEF8 */

/* localdecomp:start func_L39_0051DB38 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0051DB38;
typedef struct {
    u8 pad0[0x74];
    s16 s74;
    s16 s76;
    u8 pad78[4];
    s32 f7C;
    s32 f80;
    u8 pad84[4];
    f32 f88;
    u8 pad8C[4];
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
} MorphCreatureSpawnVars;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
} MorphCreatureSpawnClass;
typedef struct {
    u8 pad0[0x10];
    V4_0051DB38 v10;
    u8 b20;
    u8 pad21[3];
    MorphCreatureSpawnClass *p24;
    u8 pad28[8];
    u8 b30;
    u8 b31;
    s16 s32;
    u8 pad34[0x34];
    MorphCreatureSpawnVars *p68;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0x54];
    V4_0051DB38 vF0;
} MorphCreatureSpawnMoby;
typedef struct {
    u8 pad0[0x40];
    V4_0051DB38 v40;
    u8 pad50[0x50];
    V4_0051DB38 vA0;
    u8 padB0[0x228];
    s16 s2D8;
    u8 pad2DA[0x226A];
    s32 f2544;
} MorphCreatureSpawnPlayer;
extern MorphCreatureSpawnMoby *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(V4_0051DB38 *, V4_0051DB38 *, s32, s32, s32);
extern s32 rand_int_mp(s32, s32);
extern void mp_morph_list_add(MorphCreatureSpawnMoby *);
extern void moby_update_bounds(MorphCreatureSpawnMoby *);
extern V4_0051DB38 coll_hit_point_mp[];
extern s32 net_time[];

/* Spawns the stand-in moby (class 0x1080) for morphed player a1 at moby a0, adds it to the live
   list and returns it, or 0 if none is free. a2 is the time the morph was sent, used to age it
   by the network delay. */
MorphCreatureSpawnMoby *mp_morph_creature_spawn(MorphCreatureSpawnMoby *source, MorphCreatureSpawnPlayer *player, s32 sent_time) {
    MorphCreatureSpawnMoby *moby = moby_spawn(0x1080, 0xA0);
    MorphCreatureSpawnVars *pvars;
    V4_0051DB38 tmp;
    f32 age_seconds;

    if (moby != 0) {
        moby->b30 = 0x7F;
        moby->s32 = 0x7F;
        moby->b31 = 1;
        pvars = moby->p68;
        moby->v10 = source->v10;
        moby->vF0 = source->vF0;
        moby->vF0.x = 0.0f;
        moby->vF0.y = 0.0f;
        if (player->s2D8 != 0) {
            vec_set_length(&moby->v10, &player->v40, 1.5f);
            vec_add_ab(&moby->v10, &moby->v10, &player->vA0);
        }
        tmp = moby->v10;
        tmp.z += 1.0f;
        if (coll_line(&tmp, &moby->v10, 2, 0, 0)) {
            vec_set_length(&tmp, &coll_hit_point_mp[2], 0.005f);
            vec_add_ab(&moby->v10, &coll_hit_point_mp[0], &tmp);
        }
        moby->b20 = 0;
        pvars->s76 = 0;
        pvars->s74 = rand_int_mp(100, 250);
        pvars->f90 = 500;
        pvars->f94 = 25;
        pvars->f7C = 0;
        pvars->f98 = 0;
        pvars->f9C = player->f2544;
        moby->b20 = 3;
        mp_morph_list_add(moby);
        moby->f98 = moby->p24->f10;
        pvars->f88 = 1.0f;
        age_seconds = (f32)(sent_time - net_time[0]) / 1000.0f;
        if (age_seconds < 0.0f) {
            age_seconds = 0.017f;
        }
        pvars->f80 = age_seconds * 50.0f;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_0051DB38 */

/* localdecomp:start func_L39_0051DD30 */
#include "vu0.h"
typedef int Q_0051DD30 __attribute__((mode(TI)));
typedef union { Q_0051DD30 q; struct { f32 x, y, z, w; } f; s32 w[4]; u8 c[16]; } V_0051DD30;

extern Q_0051DD30 coll_hit_position;
extern u8 hero_value_decode_table[];
extern s32 mp_morph_moby_count;
typedef struct { u8 pad0[0x140]; f32 x; f32 y; } T_0051DD30;
extern T_0051DD30 game_camera;
extern f32 coll_sphere_cast(f32, void *, void *, s32, void *);
extern void hero_clear_weapons_mp(void *);
extern u8 *moby_damage_record(void *);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void hero_die_mp(void *, s32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_int_mp(s32, s32);
extern void particle_spawn_growing_mp(void *, void *, s32, s32, s32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_pulled_puff_mp(void *, void *, s32);
extern void mp_morph_list_remove(void *);
extern void moby_remove(void *);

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
    u8 *moby = moby_ptr;
    u8 *player;
    u8 *q;
    s32 i;
    f32 radius, yaw, pitch, p1, p2;

    player = (u8 *)mp_player_objects[*(s32 *)(*(u8 **)(moby + 0x68) + 0x9C)];
    if (player != 0) {
        *(s32 *)(player + 0x2458) = 0;
        if (player[0x1A14]) {
            V_0051DD30 b;
            V_0051DD30 a;
            {
                a.q = *(Q_0051DD30 *)(moby + 0x10);
                b.q = a.q;
                a.f.z += 2.0f;
                if (coll_sphere_cast(*(f32 *)(player + 0x1F4), &a, &b, 0, moby) < 1.0f) {
                    *(Q_0051DD30 *)(moby + 0x10) = coll_hit_position;
                }
                *(Q_0051DD30 *)(player + 0xA0) = *(Q_0051DD30 *)(moby + 0x10);
                *(Q_0051DD30 *)(player + 0xB0) = *(Q_0051DD30 *)(moby + 0xF0);
            }
        }
        if (revive) {
            hero_clear_weapons_mp(player);
            q = moby_damage_record(*(void **)(player + 0x2524));
            if (q) q[0xE] = 1;
            if (player[0x1A14]) {
                player[0x1A0A] = 1;
                hero_place_mp(player, moby + 0x10, moby + 0xF0, 0, 1, 1, 0);
            }
        } else {
            u8 ok;
            u8 *t = *(u8 **)(player + 0x2530);
            if ((ok = t != 0 ? (t[0x27B] != 0 && (dec5_0051DD30(player + 0x19E4) ^ 0x31) == 0) : 0)) {
                *(Q_0051DD30 *)(player + 0xA0) = *(Q_0051DD30 *)(moby + 0x10);
                *(Q_0051DD30 *)(player + 0xB0) = *(Q_0051DD30 *)(moby + 0xF0);
                hero_die_mp(player, 0);
                (*(s32 (**)(void *, s32, s32, s32, s32))(*(u8 **)(player + 0x14) + 0x34))(player, 0x76, 0, 1, 0);
                if (player[0x1A14] == 0) player[0x1A0A] = 2;
            }
        }
    }
    {
        V_0051DD30 b;
        V_0051DD30 a;
        {
            for (i = 0; i < 0x21 - mp_morph_moby_count; i++) {
                radius = rand_range_mp(0.0f, 0.37f);
                yaw = rand_angle_mp();
                pitch = rand_angle_mp();
                dir_from_angles(&a, radius, yaw, pitch);
                a.f.z += rand_range_mp(0.35f, 0.6f);
                vec_add_ba(&a, &a, moby + 0x10);
                radius = rand_range_mp(0.002f, 0.020000001f);
                yaw = rand_angle_mp();
                pitch = rand_angle_mp();
                dir_from_angles(&b, radius, yaw, pitch);
                particle_spawn_growing_mp(&a, &b, 0x4F20507F, 0x102F, rand_int_mp(0x19, 0x2F), 150000.0f);
            }
            for (i = 0; i < 0x32 - mp_morph_moby_count; i++) {
                p1 = fast_atan2(game_camera.x - *(f32 *)(moby + 0x10), game_camera.y - *(f32 *)(moby + 0x14));
                rand_range_signed_mp(1.0f, 2.0f);
                b.f.x = *(f32 *)(moby + 0x10) + rand_range_signed_mp(0.0f, 0.15f);
                b.f.y = *(f32 *)(moby + 0x14) + rand_range_signed_mp(0.0f, 0.15f);
                b.f.z = *(f32 *)(moby + 0x18) + rand_range_signed_mp(0.0f, 0.15f);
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
