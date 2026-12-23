#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/bomb_launcher_update_mp.h"

/* localdecomp:start func_L39_0054A250 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    s32 a[5];
} V20_0054A250;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x42 - 0x21];
    u8 b42;
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    void *p68;
} BombLauncherMoby;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
} BombHeroTargetMoby;
typedef struct {
    u8 pad0[0x10];
    void *(*fn10)(void *);
} BombTargetVtable;
typedef struct {
    u8 pad0[0x14];
    BombTargetVtable *vt;
} BombTargetGuber;
typedef struct {
    u8 pad0[0x1A4];
    s32 w1A4;
} BombHeroPad;
typedef struct {
    u8 pad0[0x2D8];
    s16 h2D8;
    u8 pad2DA[0x30C - 0x2DA];
    s32 w30C;
    u8 pad310[0x3B0 - 0x310];
    f32 v3B0[4];
    u8 pad3C0[0x3E0 - 0x3C0];
    BombHeroTargetMoby *p3E0;
    u8 pad3E4[0x460 - 0x3E4];
    s32 w460;
    u8 pad464[0x1310 - 0x464];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 b19E4;
    u8 pad19E5[0x1A07 - 0x19E5];
    u8 b1A07;
    u8 pad1A08[0x1A14 - 0x1A08];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 b1A40[1];
    u8 pad1A41[0x24FE - 0x1A41];
    u8 b24FE;
    u8 pad24FF;
    u8 b2500;
    u8 pad2501[0x2524 - 0x2501];
    s32 w2524;
    u8 pad2528[0x2534 - 0x2528];
    BombHeroPad *p2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 w2544;
} BombLauncherHero;
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s32 w34;
    u8 pad38[0x3C - 0x38];
    s32 w3C;
    BombLauncherHero *p40;
    void *p44;
} BombLauncherVars;
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} BombWeaponRow;
typedef struct {
    u8 pad0[0x26];
    u8 b86;
    u8 pad27[0x2C - 0x27];
    u32 w8C;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    u8 padA8[0x50 - 0x48];
} BombShotData;
typedef struct {
    u8 pad0[0x10];
    u128_t q10;
} BombTargetPosition;
typedef struct {
    u8 pad0[0x10];
    u128_t q10;
    u8 pad20[0x100 - 0x20];
    u8 big[16];
} BombAimScratch;
typedef struct {
    f32 pos[3];
    s32 w;
    s32 x;
} BombTargetPoint;

extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern f32 *moby_damage_record(void *);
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
extern void bomb_arc_preview_draw_mp(u8 *);

extern f32 bomb_max_range_mp;
__asm__(".extern D_L39_0024B010, 4");
extern f32 bomb_min_range_mp;
__asm__(".extern D_L39_0024B014, 4");
extern f32 bomb_gravity_mp;
__asm__(".extern D_L39_0024B018, 4");
extern f32 bomb_throw_speed_mp;
__asm__(".extern D_L39_0024B01C, 4");
typedef union {
    u8 b[16];
    u32 w[4];
    f32 f[4];
} BombScratchBuffer;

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
    return DecEq_0054A250(&ratchet->b19E4, 1, scratch) || DecEq_0054A250(&ratchet->b19E4, 0x1D, scratch) ||
           ratchet->b24FE != 0 || ratchet->b2500 != 0;
}
extern V20_0054A250 D_L39_0024B020;
extern s32 bomb_release_sound_pending_mp[8] __attribute__((section(".sdata")));
extern u8 bomb_rumble_pattern_mp[];
extern BombWeaponRow mp_weapon_table[];

/* Per-frame update of the held bomb launcher: finds a target, shows the throwing arc to the
   local player, throws a bomb when the shot event arrives and handles rumble and the reload
   timer. */
void bomb_launcher_update_mp(BombLauncherMoby *launcher) {
    BombLauncherVars *pvars = launcher->p68;
    BombLauncherHero *ratchet = pvars->p40;
    f32 muzzle_pos[4];
    BombScratchBuffer throw_velocity;
    BombTargetPoint target_point;
    BombShotData shot_data;
    BombAimScratch scratch;
    u8 hero_busy;
    s32 result;

    if (ratchet != 0) {
        if (ratchet->b1A14 != 0) {
            moby_point_position(launcher, 0, muzzle_pos);
        }
    }
    if (launcher->b42 == launcher->b43 && (launcher->b60 & 2)) {
        moby_anim_blend_flags(launcher, 1, 0, 2, 0);
    }
    pvars->p44 = 0;
    if (ratchet != 0) {
        BombHeroTargetMoby *p = ratchet->p3E0;
        if (p != 0 && p->b20 != 254 && p->b20 != 253) {
            f32 *q = moby_damage_record(p);
            if (q != 0 && 0.0f < *q) {
                pvars->p44 = ratchet->p3E0;
            }
        }
        if (ratchet->b1A14 != 0) {
            hero_busy = Busy_0054A250(ratchet, &throw_velocity);
            if (hero_busy == 0 && ratchet->w1310 == 0 && pvars->p44 == 0) {
                *(V20_0054A250 *)&target_point = D_L39_0024B020;

                result = hero_team_mobys_mp(ratchet);
                pvars->p44 = gun_aim_target_mp((f32 *)muzzle_pos, (f32 *)&ratchet->v3B0, 0.3926991f, 0.7853982f, 11.1f, (s32 *)scratch.big, 0, 0, 0.0f, 0.0f, (void **)result, 0, (s32 *)&target_point, 1, ratchet->h2D8, 0);
            }
        }
    }
    if (ratchet != 0) {
        if (ratchet->b1A14 != 0) {
            throw_velocity_solve_mp(bomb_min_range_mp, bomb_max_range_mp, bomb_throw_speed_mp * 0.020000001f, bomb_gravity_mp * 0.00040000002f, ratchet, (u8 *)pvars + 0x20, muzzle_pos, pvars->p44, 0);
            pvars->w34 = projectile_path_trace(ratchet, muzzle_pos, (u8 *)pvars + 0x20, pvars, (u8 *)pvars + 0x10, launcher, 1, 0, 0, 0,
                                       bomb_gravity_mp * 0.00040000002f);
        }
    }
    switch (launcher->b20) {
    case 0:
        mp_player_find_by_moby(launcher, &pvars->p40);
        ratchet = pvars->p40;
        launcher->b20 = 1;
        pvars->w3C = -1;
    case 1:
        if (ratchet == 0) {
            return;
        }
        if (ratchet->w30C >= 18) {
            hero_fire_anim_stop_mp(ratchet);
        }
        result = gadget_event_take(ratchet->b1A40, 0, 1, &shot_data);
        if (result == 8) {
            if (ratchet->b1A14 == 0) {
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
                if (shot_data.w8C != 0xFFFFFFFF) {
                    BombTargetGuber *rr = guber_find(shot_data.w8C);
                    BombTargetPosition *zz = rr ? rr->vt->fn10(rr) : 0;
                    if (zz != 0) {
                        *(u128_t *)&target_point = zz->q10;
                    }
                }
                scratch.q10 = *(u128_t *)&target_point;
                throw_velocity_solve_mp(bomb_min_range_mp, bomb_max_range_mp, bomb_throw_speed_mp * 0.020000001f, bomb_gravity_mp * 0.00040000002f, ratchet, &throw_velocity, muzzle_pos, &scratch, 0);
            }
            bomb_release_sound_pending_mp[ratchet->w2544] = 1;
            hero_fire_anim_start_mp(ratchet, -1);
            pvars->w3C = rumble_start(bomb_rumble_pattern_mp, ratchet->p2534);
            moby_anim_blend_flags(launcher, 2, 0, 2, 0);
            bomb_spawn_mp(launcher, muzzle_pos, &throw_velocity, 0, ratchet->w2524, ratchet);
            moby_play_sound_mp(0, 0, launcher);
            {
                BombWeaponRow *t;
                if (hero_weapon_upgraded_mp(ratchet, 5)) {
                    u8 *d = (u8 *)mp_weapon_table;
                    t = (BombWeaponRow *)(d + (((s8 *)d)[0x2A1] << 7));
                } else {
                    u8 *d = (u8 *)mp_weapon_table;
                    t = (BombWeaponRow *)(d + 0x280);
                }
                pvars->f30 = 1.0f / t->f28;
            }
        } else if (result == 4) {
            if ((ratchet->p2534->w1A4 & ratchet->w460) != 0 || bomb_release_sound_pending_mp[ratchet->w2544] == 1) {
                moby_play_sound_mp(1, 0, launcher);
                bomb_release_sound_pending_mp[ratchet->w2544] = 0;
            }
        }
        if (result != 8 || ratchet->b1A07 == 0) {
            if (pvars->w3C >= 0) {
                rumble_stop(pvars->w3C, ratchet->p2534);
                pvars->w3C = -1;
            }
        }
        launcher->b20 = 1;
        break;
    }
    if (ratchet->b1A14 != 0) {
        draw_callback_add(bomb_arc_preview_draw_mp, launcher);
    }
}
/* localdecomp:end func_L39_0054A250 */

/* localdecomp:start func_L39_0054A8E0 */
extern s32 split_screen_view_index;
extern void spinning_decals_draw_mp(u8 *, u8 *, s32, s32, f32);

/* Draw callback of the bomb launcher: draws its throwing arc, only for the view of the hero that
   holds it. */
void bomb_arc_preview_draw_mp(u8 *launcher) {
    u8 *pvars;
    u8 *ratchet;

    if (launcher == 0) {
        return;
    }
    if (launcher[32] == 254) {
        return;
    }
    if (launcher[32] == 253) {
        return;
    }
    pvars = *(u8 **)(launcher + 104);
    if (pvars == 0) {
        return;
    }
    ratchet = *(u8 **)(pvars + 64);
    if (ratchet == 0) {
        return;
    }
    if (ratchet[9417] != split_screen_view_index) {
        return;
    }
    if (*(s32 *)(pvars + 52) == 0) {
        return;
    }
    spinning_decals_draw_mp(pvars, pvars + 16, 0, 1, 1.0f);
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
    unsigned int w8;
    float a[3];
    float b[3];
} Msg0054A040;

extern int moby_guber_uid(int);

/* Moby message handler: for message 8, fills in the bomb shot data: the throw velocity, the
   target's UID (or -1, with flag 0x80 set when the hero's u16 at +0x2D8 is non-zero) and the
   target point. */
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
        msg->w8 = moby_guber_uid(pvars->p68);
    } else {
        if (pvars->p64 && pvars->p64->h) {
            msg->flags |= 0x80;
        }
        msg->w8 = 0xFFFFFFFF;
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
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad0C[0x128 - 0xC];
    s32 w128;
} RocketIdNetState;

extern RocketIdNetState mp_network_state_0054AA20;
extern s32 rocket_id_reservations_0054AA20;
__asm__(".extern D_L39_0024B038_0054AA20, 4");
extern s32 rocket_by_id_table_mp[][24];

/* Returns a free rocket id (0 to 23) for the local player and reserves it for 2000 time units so
   it is not handed out twice before the rocket exists; -1 when none is free. */
s32 rocket_id_alloc_mp(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 24; i++) {
        if (rocket_by_id_table_mp[mp_network_state_0054AA20.w8][i] == 0) {
            for (j = 0; j < 8; j++) {
                if ((&rocket_id_reservations_0054AA20)[j * 2] == i && mp_network_state_0054AA20.w128 - 2000 < (&rocket_id_reservations_0054AA20)[j * 2 + 1]) {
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
                    (&rocket_id_reservations_0054AA20)[j * 2 + 1] = mp_network_state_0054AA20.w128;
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
typedef struct {
    u8 pad0[0x128];
    s32 w128;
} S_1A5CD0_0054AB58;
typedef struct {
    s32 id;
    s32 t;
} RocketIdReservation;

extern S_1A5CD0_0054AB58 mp_network_state;
extern RocketIdReservation rocket_id_reservations;
__asm__(".extern D_L39_0024B038, 8");
extern s32 rocket_id_reservation_times[] __attribute__((section(".sdata")));

/* Drops the reservation of rocket_id if it was made within the last 2000 time units. */
void rocket_id_unreserve_mp(s32 rocket_id) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((&rocket_id_reservations)[i].id == rocket_id) {
            if (mp_network_state.w128 - 2000 < rocket_id_reservation_times[i * 2]) {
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
    s32 w64;
    s32 w68;
} BombRocketVars;
typedef struct {
    u8 pad0[0x68];
    BombRocketVars *p68;
    u8 pad6C[0x94 - 0x6C];
    u8 b94;
} BombRocketMoby;

extern s32 rocket_by_id_table_mp[][24];

/* Frees the rocket's slot in the per-player rocket table and stores its id in the moby's byte at
   +0x94. */
void rocket_id_release_mp(BombRocketMoby *rocket) {
    BombRocketVars *pvars = rocket->p68;

    if (pvars->w64 != -1) {
        rocket->b94 = pvars->w64;
        rocket_by_id_table_mp[pvars->w68][pvars->w64] = 0;
    }
}
/* localdecomp:end func_L39_0054ABC0 */
