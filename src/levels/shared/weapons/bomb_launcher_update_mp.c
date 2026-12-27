#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/bomb_launcher_update_mp.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/globals_network.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0054A250 */


extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 hero_team_mobys_mp(void *);
extern void *gun_aim_target_mp(f32 *, f32 *, f32, f32, f32, s32 *, void **, s32, f32, f32, void **, s32, s32 *, s16, s16, s16);
extern void throw_velocity_solve_mp(f32, f32, f32, f32, void *, void *, void *, void *, s32);
extern s32 projectile_path_trace(void *, void *, void *, void *, void *, void *, s32, s32, s32, s32, f32);
extern void mp_player_find_by_moby(void *, void *);
extern void hero_fire_anim_stop_mp(void *);
extern s32 gadget_event_take(void *, s32, s32, void *);
extern BombTargetGuber *guber_find(s32);
extern void hero_fire_anim_start_mp(void *, s32);
extern s32 rumble_start(void *, void *);
extern void bomb_spawn_mp(void *, void *, void *, s32, s32, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void rumble_stop(s32, void *);
extern void draw_callback_add(void *, void *);
extern void bomb_arc_preview_draw_mp(struct Moby *);

extern f32 bomb_max_range_mp;
__asm__(".extern D_L39_0024B010, 4");
extern f32 bomb_min_range_mp;
__asm__(".extern D_L39_0024B014, 4");
extern f32 bomb_gravity_mp;
__asm__(".extern D_L39_0024B018, 4");
extern f32 bomb_throw_speed_mp;
__asm__(".extern D_L39_0024B01C, 4");

extern u8 hero_value_decode_table[];

/* Decodes the scrambled byte at field through the key table `hero_value_decode_table`, using scratch as
   scratch. */
static inline u32 Dec_0054A250(u8 *field, BombScratchBuffer *scratch) {
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*field == 0) {
        return 0;
    }
    n = *field;
    k = ((u32)field - n) & 7;
    m = n + 1;
    d = scratch->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = scratch->w[0] ^ (u32)field;
    b = scratch->w[1] ^ a;
    scratch->w[0] = a;
    scratch->w[1] = b;
    return b;
}

/* Whether the scrambled byte at field decodes to value. */
static inline s32 DecEq_0054A250(u8 *field, s32 value, BombScratchBuffer *scratch) {
    return Dec_0054A250(field, scratch) == value;
}

/* Whether the hero is in state 1 or 0x1D or has +0x24FE or +0x2500 set. */
static inline s32 Busy_0054A250(BombLauncherHero *ratchet, BombScratchBuffer *scratch) {
    return DecEq_0054A250(&ratchet->state, 1, scratch) || DecEq_0054A250(&ratchet->state, 0x1D, scratch) ||
           ratchet->unk_24FE != 0 || ratchet->unk_2500 != 0;
}
extern BombLauncherUpdateView D_L39_0024B020;
extern s32 bomb_release_sound_pending_mp[8] __attribute__((section(".sdata")));
extern u8 bomb_rumble_pattern_mp[];
extern struct MpWeaponTable mp_weapon_table[];

/* Per-frame update of the held bomb launcher: finds a target, shows the throwing arc to the
   local player, throws a bomb when the shot event arrives and handles rumble and the reload
   timer. */
void bomb_launcher_update_mp(struct Moby *launcher) {
    BombLauncherUpdateBombLauncherVars *pvars = launcher->pvar;
    BombLauncherHero *ratchet = pvars->unk_40;
    f32 muzzle_pos[4];
    BombScratchBuffer throw_velocity;
    BombTargetPoint target_point;
    BombShotData shot_data;
    BombAimScratch scratch;
    u8 hero_busy;
    s32 result;

    if (ratchet != 0) {
        if (ratchet->is_local != 0) {
            moby_point_position(launcher, 0, muzzle_pos);
        }
    }
    if (launcher->prev_seq == launcher->cur_seq && (launcher->anim_flags & 2)) {
        moby_anim_blend_flags(launcher, 1, 0, 2, 0);
    }
    pvars->speed = 0;
    if (ratchet != 0) {
        struct Moby *p = ratchet->speed;
        if (p != 0 && p->state != 254 && p->state != 253) {
            struct DamageRecord *q = moby_damage_record(p);
            if (q != 0 && 0.0f < q->health) {
                pvars->speed = ratchet->speed;
            }
        }
        if (ratchet->is_local != 0) {
            hero_busy = Busy_0054A250(ratchet, &throw_velocity);
            if (hero_busy == 0 && ratchet->look_cam_mode == 0 && pvars->speed == 0) {
                *(BombLauncherUpdateView *)&target_point = D_L39_0024B020;

                result = hero_team_mobys_mp(ratchet);
                pvars->speed = gun_aim_target_mp((f32 *)muzzle_pos, (f32 *)&ratchet->aim_dir, 0.3926991f, 0.7853982f, 11.1f, (s32 *)scratch.big, 0, 0, 0.0f, 0.0f, (void **)result, 0, (s32 *)&target_point, 1, ratchet->magnet_mode, 0);
            }
        }
    }
    if (ratchet != 0) {
        if (ratchet->is_local != 0) {
            throw_velocity_solve_mp(bomb_min_range_mp, bomb_max_range_mp, bomb_throw_speed_mp * 0.020000001f, bomb_gravity_mp * 0.00040000002f, ratchet, pvars->unk_20, muzzle_pos, pvars->speed, 0);
            pvars->unk_34 = projectile_path_trace(ratchet, muzzle_pos, pvars->unk_20, pvars, pvars->unk_10, launcher, 1, 0, 0, 0,
                                       bomb_gravity_mp * 0.00040000002f);
        }
    }
    switch (launcher->state) {
    case 0:
        mp_player_find_by_moby(launcher, &pvars->unk_40);
        ratchet = pvars->unk_40;
        launcher->state = 1;
        pvars->unk_3C = -1;
    case 1:
        if (ratchet == 0) {
            return;
        }
        if (ratchet->unk_30C >= 18) {
            hero_fire_anim_stop_mp(ratchet);
        }
        result = gadget_event_take(ratchet->owned_items, 0, 1, &shot_data);
        if (result == 8) {
            if (ratchet->is_local == 0) {
                moby_point_position(launcher, 0, muzzle_pos);
            }
            if (shot_data.b86 & 0x80) {
                throw_velocity.f[0] = shot_data.f9C;
                throw_velocity.f[1] = shot_data.fA0;
                throw_velocity.f[2] = shot_data.fA4;
                throw_velocity.f[3] = 0;
            } else {
                target_point.pos[0] = shot_data.f90;
                target_point.pos[1] = shot_data.f94;
                target_point.pos[2] = shot_data.f98;
                target_point.w = 0;
                if (shot_data.uid != 0xFFFFFFFF) {
                    BombTargetGuber *rr = guber_find(shot_data.uid);
                    BombTargetPosition *zz = rr ? rr->vt->fn10(rr) : 0;
                    if (zz != 0) {
                        *(vu0_q *)&target_point = zz->unk_10;
                    }
                }
                scratch.unk_10 = *(vu0_q *)&target_point;
                throw_velocity_solve_mp(bomb_min_range_mp, bomb_max_range_mp, bomb_throw_speed_mp * 0.020000001f, bomb_gravity_mp * 0.00040000002f, ratchet, &throw_velocity, muzzle_pos, &scratch, 0);
            }
            bomb_release_sound_pending_mp[ratchet->player_index] = 1;
            hero_fire_anim_start_mp(ratchet, -1);
            pvars->unk_3C = rumble_start(bomb_rumble_pattern_mp, ratchet->unk_2534);
            moby_anim_blend_flags(launcher, 2, 0, 2, 0);
            bomb_spawn_mp(launcher, muzzle_pos, &throw_velocity, 0, ratchet->body_moby, ratchet);
            moby_play_sound_mp(0, 0, launcher);
            {
                struct MpWeaponTable *t;
                if (hero_weapon_upgraded_mp(ratchet, 5)) {
                    u8 *d = (u8 *)mp_weapon_table;
                    t = (struct MpWeaponTable *)(d + (((s8 *)d)[0x2A1] << 7));
                } else {
                    u8 *d = (u8 *)mp_weapon_table;
                    t = (struct MpWeaponTable *)(d + 0x280);
                }
                pvars->unk_30 = 1.0f / t->rate;
            }
        } else if (result == 4) {
            if ((ratchet->unk_2534->unk_1A4 & ratchet->fire_button) != 0 || bomb_release_sound_pending_mp[ratchet->player_index] == 1) {
                moby_play_sound_mp(1, 0, launcher);
                bomb_release_sound_pending_mp[ratchet->player_index] = 0;
            }
        }
        if (result != 8 || ratchet->firing == 0) {
            if (pvars->unk_3C >= 0) {
                rumble_stop(pvars->unk_3C, ratchet->unk_2534);
                pvars->unk_3C = -1;
            }
        }
        launcher->state = 1;
        break;
    }
    if (ratchet->is_local != 0) {
        draw_callback_add(bomb_arc_preview_draw_mp, launcher);
    }
}
/* localdecomp:end func_L39_0054A250 */

/* localdecomp:start func_L39_0054A8E0 */
extern s32 split_screen_view_index;
extern void spinning_decals_draw_mp(struct BombArcPreviewVars *, u8 *, s32, s32, f32);

/* Draw callback of the bomb launcher: draws its throwing arc, only for the view of the hero that
   holds it. */
void bomb_arc_preview_draw_mp(struct Moby *launcher) {
    struct BombArcPreviewVars *pvars;
    struct MpHero *ratchet;

    if (launcher == 0) {
        return;
    }
    if (launcher->state == 254) {
        return;
    }
    if (launcher->state == 253) {
        return;
    }
    pvars = launcher->pvar;
    if (pvars == 0) {
        return;
    }
    ratchet = pvars->ratchet;
    if (ratchet == 0) {
        return;
    }
    if (ratchet->local_player != split_screen_view_index) {
        return;
    }
    if (pvars->unk_34 == 0) {
        return;
    }
    spinning_decals_draw_mp(pvars, pvars->normal, 0, 1, 1.0f);
}
/* localdecomp:end func_L39_0054A8E0 */

/* localdecomp:start func_L39_0054A960 */
typedef struct {
    float pos[3];
    char pad0C[52];
    struct { char pad[728]; short h; } *p64;
    int p68;
} Src0054A040;

typedef struct {
    char pad0[104];
    Src0054A040 *src;
} Obj0054A040;

typedef struct {
    char pad0[2];
    unsigned char flags;
    unsigned char type;
    char pad4[4];
    unsigned int unk_08;
    float a[3];
    float b[3];
} Msg0054A040;

extern int moby_guber_uid(int);

/*
 * Moby message handler: for message 8, fills in the bomb shot data: the throw velocity, the
 * target's UID (or -1, with flag 0x80 set when the hero's u16 is non-zero) and the target point.
 */
void bomb_launcher_shot_message_mp(Obj0054A040 *launcher, Msg0054A040 *msg)
{
    Src0054A040 *pvars;
    float *out_velocity;
    float *velocity;

    if (msg->type != 8)
        return;
    pvars = launcher->src;
    out_velocity = msg->b;
    velocity = (float *)((char *)pvars + 32);
    out_velocity[0] = velocity[0];
    out_velocity[1] = velocity[1];
    out_velocity[2] = velocity[2];
    if (pvars->p68) {
        msg->unk_08 = moby_guber_uid(pvars->p68);
    } else {
        if (pvars->p64 && pvars->p64->h) {
            msg->flags |= 0x80;
        }
        msg->unk_08 = 0xFFFFFFFF;
    }
    {
        float *out_point = msg->a;
        float *point = pvars->pos;
        out_point[0] = point[0];
        out_point[1] = point[1];
        out_point[2] = point[2];
    }
}
/* localdecomp:end func_L39_0054A960 */

/* localdecomp:start func_L39_0054AA20 */

extern struct MpNetworkState mp_network_state_0054AA20;
extern s32 rocket_id_reservations_0054AA20;
__asm__(".extern D_L39_0024B038_0054AA20, 4");
extern s32 rocket_by_id_table_mp[][24];

/* Returns a free rocket id (0 to 23) for the local player and reserves it for 2000 time units so
   it is not handed out twice before the rocket exists; -1 when none is free. */
s32 rocket_id_alloc_mp(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 24; i++) {
        if (rocket_by_id_table_mp[mp_network_state_0054AA20.client][i] == 0) {
            for (j = 0; j < 8; j++) {
                if ((&rocket_id_reservations_0054AA20)[j * 2] == i && mp_network_state_0054AA20.time - 2000 < (&rocket_id_reservations_0054AA20)[j * 2 + 1]) {
                    break;
                }
                if ((&rocket_id_reservations_0054AA20)[j * 2] == i) {
                    (&rocket_id_reservations_0054AA20)[j * 2] = -1;
                }
            }
            if (j < 8) {
                continue;
            }
            for (j = 0; j < 8; j++) {
                if ((&rocket_id_reservations_0054AA20)[j * 2] == -1) {
                    (&rocket_id_reservations_0054AA20)[j * 2] = i;
                    (&rocket_id_reservations_0054AA20)[j * 2 + 1] = mp_network_state_0054AA20.time;
                    break;
                }
            }
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0054AA20 */

/* localdecomp:start func_L39_0054AB58 */

extern struct MpNetworkState mp_network_state;
extern RocketIdReservation rocket_id_reservations;
__asm__(".extern D_L39_0024B038, 8");
extern s32 rocket_id_reservation_times[] __attribute__((section(".sdata")));

/* Drops the reservation of rocket_id if it was made within the last 2000 time units. */
void rocket_id_unreserve_mp(s32 rocket_id) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((&rocket_id_reservations)[i].id == rocket_id) {
            if (mp_network_state.time - 2000 < rocket_id_reservation_times[i * 2]) {
                (&rocket_id_reservations)[i].id = -1;
                return;
            }
        }
    }
}
/* localdecomp:end func_L39_0054AB58 */

/* localdecomp:start func_L39_0054ABC0 */
typedef struct {
    u8 pad0[0x64];
    s32 prev_state;
    s32 rocket_by_id_index;
} BombRocketVars;


/* Frees the rocket's slot in the per-player rocket table and stores its id in the moby's byte. */
void rocket_id_release_mp(struct Moby *rocket) {
    BombRocketVars *pvars = rocket->pvar;

    if (pvars->prev_state != -1) {
        rocket->prev_state = pvars->prev_state;
        rocket_by_id_table_mp[pvars->rocket_by_id_index][pvars->prev_state] = 0;
    }
}
/* localdecomp:end func_L39_0054ABC0 */
