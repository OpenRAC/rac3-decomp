#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/shotgun_damage_ranges.h"

/* localdecomp:start func_L39_00546F30 */
typedef struct {
    char pad0[0x3];
    u8 flags;
} Ent;

extern Ent *moby_get_guber(s32);

/* Gives the two distance limits of the shotgun's damage falloff for a target moby: 4 and 7 when
   its guber is a player, else 7 and 15. Either output may be null. */
void shotgun_damage_ranges(s32 target, f32 *near_range, f32 *far_range) {
    Ent *guber = moby_get_guber(target);
    Ent *player;

    player = 0;
    if (guber != 0) {
        if (guber->flags & 0xF) {
            player = 0;
        } else {
            player = guber;
        }
    }

    if (player != 0) {
        if (near_range != 0) {
            *near_range = 4.0f;
        }
        if (far_range != 0) {
            *far_range = 7.0f;
        }
    } else {
        if (near_range != 0) {
            *near_range = 7.0f;
        }
        if (far_range != 0) {
            *far_range = 15.0f;
        }
    }
}
/* localdecomp:end func_L39_00546F30 */

/* localdecomp:start func_L39_00546FE0 */
#include "vu0.h"

typedef int q_00546FE0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00546FE0;
typedef union { u8 b[8]; u32 w[2]; } ShotgunDecodeBuf;
typedef struct { f32 x, y, z; } ShotgunAimVector;

typedef struct {
    u8 pad0[0x43];
    u8 b43;
} ShotgunPlayerMoby;

typedef struct ShotgunPlayer ShotgunPlayer;
typedef struct {
    u8 pad0[0x34];
    void (*f34)(ShotgunPlayer *, s32, s32, s32, s32);
} ShotgunPlayerVtable;

struct ShotgunPlayer {
    u8 pad0[0x14];
    ShotgunPlayerVtable *vt;
    u8 pad18[0xA0 - 0x18];
    u8 bA0[0x380 - 0xA0];
    q_00546FE0 q380;
    q_00546FE0 q390;
    V_00546FE0 v3A0;
    q_00546FE0 q3B0;
    u8 pad3C0[0x3E0 - 0x3C0];
    s32 w3E0;
    u8 pad3E4[0x1078 - 0x3E4];
    s32 w1078;
    u8 pad107C[0x122C - 0x107C];
    s32 w122C;
    u8 pad1230[0x1250 - 0x1230];
    f32 f1250;
    u8 pad1254[0x1338 - 0x1254];
    f32 f1338;
    s32 w133C;
    u8 pad1340[0x19E4 - 0x1340];
    u8 b19E4;
    u8 p19E5;
    u8 b19E6;
    u8 p19E7[0x1A07 - 0x19E7];
    u8 b1A07;
    u8 b1A08;
    u8 p1A09[0x1A0D - 0x1A09];
    u8 b1A0D;
    u8 p1A0E[0x1A14 - 0x1A0E];
    u8 b1A14;
    u8 p1A15[0x1A40 - 0x1A15];
    u8 b1A40[0x24C9 - 0x1A40];
    u8 b24C9;
    u8 p24CA[0x2524 - 0x24CA];
    ShotgunPlayerMoby *p2524;
    u8 p2528[0x2534 - 0x2528];
    void *p2534;
    u8 p2538[0x2544 - 0x2538];
    s32 w2544;
    s32 w2548;
};

typedef struct {
    f32 f0;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    f32 fC;
    V_00546FE0 v10;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    q_00546FE0 q30;
    s32 w40;
    f32 f44;
    s32 w48;
    s32 w4C;
    ShotgunPlayer *o;
    ShotgunAimVector v54;
} ShotgunPvars;

typedef struct {
    u8 pad0[0x10];
    V_00546FE0 v10;
    u8 b20;
    u8 pad21[0x42 - 0x21];
    u8 b42;
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    ShotgunPvars *m;
    u8 pad6C[0xAA - 0x6C];
    u16 hAA;
    u8 padAC[0xC0 - 0xAC];
    V_00546FE0 vC0;
    V_00546FE0 vD0;
    V_00546FE0 vE0;
} ShotgunMoby;

typedef struct {
    u8 pad0[0x3C];
    f32 x, y, z;
    u8 pad48[0x50 - 0x48];
} ShotgunFireInput;

typedef struct {
    u8 pad0[0xC];
    s16 hC;
    u8 padE[0x21 - 0xE];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x30 - 0x2C];
    f32 f30;
    u8 pad34[0x80 - 0x34];
} ShotgunWeaponRow;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[0x28 - 0x24];
    s32 w28;
    s32 w2C;
    u8 pad30[0x460 - 0x30];
} ShotgunCamera;

typedef struct {
    V_00546FE0 v;
    ShotgunMoby *a;
    u32 w74;
    u8 b78;
    u8 b79;
    u16 h7A;
    f32 f7C;
    s32 w80;
    s32 w84;
    s32 w88;
} ShotgunDamageRecord;

typedef struct {
    u8 pad0[0x98];
    s32 w98;
} R_00546FE0;

extern u8 hero_value_decode_table[];
extern ShotgunWeaponRow mp_weapon_table[];
extern ShotgunCamera mp_game_cameras[];
extern ShotgunPlayer *mp_player_objects[] __attribute__((section(".sdata")));
extern s32 coll_query_moby_list[];
extern u8 shotgun_fire_rumble[];
extern s32 shotgun_upgraded_beam_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFB0, 4");
extern s32 shotgun_upgraded_fire_delay __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFA0, 4");
extern s32 shotgun_flash_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFA4, 4");
extern s32 shotgun_upgraded_flash_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFA8, 4");
extern s32 shotgun_beam_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFAC, 4");
extern s32 shotgun_screen_glow_ticks __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFD4, 4");
extern s32 D_L39_0024AF90 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AF90, 4");

extern void mp_player_find_by_moby(u8 *, u8 **);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern s32 timer_tick_seconds(void *);
extern s32 hero_camera_option_active_mp(void *);
extern void shotgun_damage_ranges(s32 id, f32 *a, f32 *b);
extern f32 vec_distance(void *, void *);
extern s32 pulse_color_step(f32, f32 *, s32 *, s32);
extern s16 hero_ammo_mp(u8 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void mp_hero_target_apply(void *);
extern s32 gadget_event_take(void *p, s32 a1, s32 a2, s32 a3);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void hero_fire_anim_start_mp(void *, s32);
extern s32 rumble_start(void *, void *);
extern f32 rand_angle_mp(void);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void rumble_stop(s32, void *);
extern void draw_callback_add(void *, void *);
extern void aim_at_target(u8 *, void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void weapon_muzzle_blast_fx_mp(void *, void *);
extern void weapon_muzzle_beam_draw_mp(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern void damage_queue(void *, void *);
extern void matrix_from_angles(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void quat_rotate_vec(void *out, void *a, void *b);
extern void quaternion_from_axis_angle(f32 *q, void *axis, f32 angle);
extern f32 rand_range_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern R_00546FE0 *shotgun_pellet_fire_00546FE0(void *, void *, void *, void *, f32);

/* Returns the 32-bit value hidden behind a scrambled byte in the player record: the byte and its
   own address pick bytes from a table; 0 when the byte is 0. */
static __inline__ u32 decode_00546FE0(u8 *field) {
    ShotgunDecodeBuf buf;
    s32 index;
    s32 shift;
    s32 m;
    s32 i;
    u8 *d;

    if (*field == 0) {
        return 0;
    }
    index = *field;
    shift = ((u32)field - index) & 7;
    m = index + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((shift + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)field;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Returns 1 if the player's scrambled state equals st. */
static __inline__ u8 state_00546FE0(ShotgunPlayer *player, u32 state) {
    s32 r = 0;

    if (decode_00546FE0(&player->b19E4) == state) {
        r = 1;
    }
    return r;
}

/* Returns 1 if the player's scrambled value at +0x19E6 is not zero. */
static __inline__ u8 bonus_00546FE0(ShotgunPlayer *player) {
    s32 r = 0;

    if (decode_00546FE0(&player->b19E6) != 0) {
        r = 1;
    }
    return r;
}

/* Returns 1 if the player's byte at +0x1A08 is set. */
static __inline__ u8 aim_00546FE0(ShotgunPlayer *player) {
    return player->b1A08 != 0;
}

/* Returns 1 if the player's byte at +0x1A07 is set. */
static __inline__ u8 busy_00546FE0(ShotgunPlayer *player) {
    return player->b1A07 != 0;
}

/* Returns 1 if the player is on this console. */
static __inline__ u8 net_00546FE0(ShotgunPlayer *player) {
    return player->b1A14 != 0;
}

/* Returns the weapon table row of a weapon, or its upgraded row when the player has the upgrade. */
static __inline__ ShotgunWeaponRow *ent_00546FE0(ShotgunPlayer *player, s32 weapon_id) {
    if (hero_weapon_upgraded_mp((u8 *)player, weapon_id) != 0) {
        return &mp_weapon_table[mp_weapon_table[weapon_id].b21];
    }
    return &mp_weapon_table[weapon_id];
}

/* Runs the damage ball query around a point with the collision of the player's team lists
   switched on, and returns the number of mobys found. */
static __inline__ s32 query_00546FE0(void *center, s32 flags, void *skip_moby, s32 info, f32 radius, s32 player_index) {
    ShotgunPlayer *owner = mp_player_objects[player_index];
    s32 count;

    player_index = -1;
    if (owner != 0) {
        player_index = owner->w2548;
    }
    player_moby_lists_coll_on(player_index);
    count = ball_damage(center, flags, skip_moby, info, radius);
    player_moby_lists_coll_off();
    return count;
}

/* Update of a multiplayer player's shotgun: draws the reticle, takes the fire input, runs the
   firing delay and muzzle effects, then damages what is right at the muzzle and fires a spread
   of 20 pellets. */
void shotgun_update(ShotgunMoby *moby) {
    ShotgunPvars *pvars;
    ShotgunPlayer *player;
    u32 color;
    s32 fire_event;
    f32 near_range;

    pvars = moby->m;
    if (moby->b20 == 0) {
        moby->b20 = 1;
        pvars->h8 = 0;
        pvars->hA = 0;
        pvars->w4C = -1;
        mp_player_find_by_moby((u8 *)moby, (u8 **)&pvars->o);
    }
    if (pvars->o == 0) {
        return;
    }
    player = pvars->o;
    if (moby->b20 == 6 && timer_tick_short(&pvars->h4) != 0) {
        moby_play_sound_mp(2, 0, moby);
        moby->b20 = 1;
    }
    if (moby->b42 == moby->b43 && (moby->b60 & 2)) {
        moby_anim_blend_flags((u8 *)moby, 1, 0, 2, 0);
    }
    if (state_00546FE0(player, 1)) {
        player->vt->f34(player, 0x1D, 0, 0, 1);
    }
    timer_tick_seconds(pvars);
    if (net_00546FE0(player) && hero_camera_option_active_mp(player) != 0) {
        if (player->f1250 >= 0.8f) {
            player->w1078 = player->w122C;
            shotgun_damage_ranges(player->w122C, &near_range, 0);
            if (near_range > vec_distance(player->bA0, (u8 *)player->w122C + 0x10)) {
                color = 0x700000FF;
            } else {
                color = 0x601080FF;
            }
        } else {
            color = pulse_color_step(150.0f, &player->f1338, &player->w133C, 0);
        }
        if (net_00546FE0(player)) {
            reticle_marker_add(player->b24C9, moby, color, 0, 0x20, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else if (net_00546FE0(player) && state_00546FE0(player, 0x1D)) {
        if (pvars->f0 > 0.0f && hero_ammo_mp((u8 *)player, -1) != 0) {
            color = 0x600000FF;
        } else {
            color = 0x600FFF0F;
        }
        if (net_00546FE0(player)) {
            reticle_marker_add(player->b24C9, moby, color, 0, 0x20, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else if (!net_00546FE0(player)) {
        mp_hero_target_apply(player);
    }
    if (player->w3E0 != 0) {
        player->w1078 = player->w3E0;
    }
    if (moby->b20 == 1) {
        player->b1A0D = 0;
    } else {
        player->b1A0D = 1;
    }
    {
    ShotgunFireInput s;

    fire_event = gadget_event_take(player->b1A40, 0, 1, (s32)&s);
    if (fire_event == 8) {
        s32 v = player->p2524->b43;

        if (v == ent_00546FE0(player, 2)->hC || bonus_00546FE0(player) || aim_00546FE0(player)) {
            pvars->w48 = 1;
            pvars->h6 = (shotgun_upgraded_fire_delay * 5 + 2) / 6;
            pvars->h8 = (shotgun_upgraded_flash_ticks * 5 + 2) / 6;
            pvars->hA = (shotgun_upgraded_beam_ticks * 5 + 2) / 6;
        } else {
            pvars->h6 = 2;
            pvars->w48 = 0;
            pvars->h8 = (shotgun_flash_ticks * 5 + 2) / 6;
            pvars->hA = (shotgun_beam_ticks * 5 + 2) / 6;
        }
        if (!net_00546FE0(player)) {
            ShotgunAimVector *v = &pvars->v54;

            v->x = s.x;
            v->y = s.y;
            v->z = s.z;
        }
        hero_fire_anim_start_mp(player, -1);
        pvars->w4C = rumble_start(shotgun_fire_rumble, player->p2534);
        moby->b20 = 2;
        pvars->fC = rand_angle_mp();
        moby_anim_blend(moby, 2, 0, 0);
        pvars->f20 = 1.0f / (f32)pvars->h8;
        pvars->f24 = 1.0f / (f32)pvars->hA;
        pvars->f28 = rand_angle_mp();
        pvars->f2C = rand_angle_mp();
        pvars->w40 = (shotgun_screen_glow_ticks * 5 + 2) / 6;
        pvars->f44 = 1.0f / (f32)pvars->w40;
    } else if (fire_event == 4) {
        moby_play_sound_mp(4, 0, moby);
    }
    }
    if ((fire_event != 8 || !busy_00546FE0(player)) && pvars->w4C >= 0) {
        rumble_stop(pvars->w4C, player->p2534);
        pvars->w4C = -1;
    }
    if (pvars->h6 == 0) {
        timer_tick_short(&pvars->hA);
        timer_tick_short(&pvars->h8);
        timer_tick(&pvars->w40);
        {
        unsigned long t8 = *(u32 *)&pvars->h8;
        if (t8 != 0) {
            draw_callback_add(weapon_muzzle_beam_draw_mp, moby);
        }
        }
    }
    if ((moby->b20 == 2 || moby->b20 == 3) && timer_tick_short(&pvars->h6) != 0) {
        if (player->w1078 != 0) {
            aim_at_target((u8 *)player->w1078, &pvars->v10, &player->q3B0, 1.0f);
            player->q380 = player->q3B0;
        } else if (!net_00546FE0(player)) {
            ShotgunAimVector *src = &pvars->v54;
            V_00546FE0 *v = (V_00546FE0 *)&player->q3B0;

            v->x = src->x;
            v->y = src->y;
            v->z = src->z;
            v->w = 0.0f;
            player->q380 = player->q3B0;
        }
        if (moby->b20 == 2) {
            moby->b20 = 3;
            moby_point_position(moby, 0, &pvars->v10);
            weapon_muzzle_blast_fx_mp(moby, &pvars->v10);
            pvars->q30 = player->q3B0;
            draw_callback_add(weapon_muzzle_beam_draw_mp, moby);
            moby_play_sound_mp(0, 0, moby);
            if (pvars->w48 != 0) {
                if (net_00546FE0(player)) {
                    (&mp_game_cameras[player->b24C9])->f20 = 0.12f;
                    (&mp_game_cameras[player->b24C9])->w28 = 0x19;
                    (&mp_game_cameras[player->b24C9])->w2C = 0;
                }
                if (net_00546FE0(player)) {
                    (&mp_game_cameras[player->b24C9])->f20 = 0.12f;
                    (&mp_game_cameras[player->b24C9])->w28 = 0x19;
                    (&mp_game_cameras[player->b24C9])->w2C = 0;
                }
            } else {
                if (net_00546FE0(player)) {
                    (&mp_game_cameras[player->b24C9])->f20 = 0.06f;
                    (&mp_game_cameras[player->b24C9])->w28 = 0x19;
                    (&mp_game_cameras[player->b24C9])->w2C = 0;
                }
                if (net_00546FE0(player)) {
                    (&mp_game_cameras[player->b24C9])->f20 = 0.06f;
                    (&mp_game_cameras[player->b24C9])->w28 = 0x19;
                    (&mp_game_cameras[player->b24C9])->w2C = 0;
                }
            }
        } else {
            V_00546FE0 pos __attribute__((aligned(16)));
            ShotgunDamageRecord l;
            V_00546FE0 off __attribute__((aligned(16)));
            V_00546FE0 mtx[6];
            V_00546FE0 m100[3];
            V_00546FE0 m130[4];
            V_00546FE0 base __attribute__((aligned(16)));
            V_00546FE0 fwd __attribute__((aligned(16)));
            R_00546FE0 *hits[20];
            s32 saved[20];
            V_00546FE0 quat __attribute__((aligned(16)));
            V_00546FE0 dir __attribute__((aligned(16)));
            V_00546FE0 from __attribute__((aligned(16)));
            V_00546FE0 to __attribute__((aligned(16)));
            s32 n;
            s32 i;
            s32 count;
            f32 ang;
            f32 roll;
            f32 range;

            moby->b20 = 6;
            pvars->h4 = 0x17;
            l.a = moby;
            l.w74 = 0x10001;
            l.w80 = 1;
            l.b78 = 3;
            l.b79 = 2;
            l.h7A = moby->hAA;
            l.f7C = ent_00546FE0(player, 2)->f30 * 2.0f;
            l.w88 = 0;
            vec_scale(&pos, &moby->vD0, -1.35f);
            vec_add_ba(&pos, &pos, &moby->v10);
            vec_scale(&off, &moby->vC0, 0.275f);
            vec_add_ab(&pos, &pos, &off);
            n = query_00546FE0(&pos, 1, player->p2524, 0, 1.5f, player->w2544);
            {
                s32 k;

                for (k = 0; k < n; k++) {
                    if (coll_query_moby_list[k] != (s32)player->p2524) {
                        vec_scale(&l.v, &moby->vD0, -1.5f);
                        l.v.w = 5627.925f;
                        damage_queue((void *)coll_query_moby_list[k], &l);
                    }
                }
            }
            matrix_from_angles(m130, &D_L39_0024AF90);
            copy_matrix_rows3(m100, m130);
            moby_point_position(moby, 0, &base);
            if (hero_camera_option_active_mp(player) != 0 && !aim_00546FE0(player)) {
                q_00546FE0 *cam = &player->q380;

                *(q_00546FE0 *)&mtx[0] = player->q380;
                *(q_00546FE0 *)&mtx[1] = player->q390;
                vec_set_length(&mtx[2], &player->v3A0, -0.1f);
                matrix_multiply(&mtx[3], cam, m100);
            } else if (player->b1A08 == 1) {
                vec_scale(&mtx[0], &moby->vD0, -1.0f);
                vec_scale(&mtx[1], &moby->vC0, -1.0f);
                vec_scale(&mtx[2], &moby->vE0, 0.1f);
                matrix_multiply(&mtx[3], &moby->vC0, m100);
            } else {
                q_00546FE0 *cam = &player->q380;

                *(q_00546FE0 *)&mtx[0] = player->q380;
                *(q_00546FE0 *)&mtx[1] = player->q390;
                vec_scale(&mtx[2], &player->v3A0, -0.1f);
                matrix_multiply(&mtx[3], cam, m100);
            }
            count = 0;
            pvars->q30 = *(q_00546FE0 *)&mtx[0];
            range = 1.0471976f;
            roll = 0.0f;
            {
                s32 j;

                for (j = 0; j < 20; j++) {
                    hits[j] = 0;
                    saved[j] = 0;
                }
            }
            for (i = 0; i < 20; i++) {
                R_00546FE0 *r;

                ang = 0.32724923f;
                ang = (f32)i * ang / 20.0f;
                quaternion_from_axis_angle((f32 *)&quat, &mtx[1], ang);
                quat_rotate_vec(&dir, &mtx[0], &quat);
                quat_rotate_vec(&fwd, &mtx[2], &quat);
                roll = angle_add(rand_range_mp(range * 0.5f, range * 1.5f), roll);
                quaternion_from_axis_angle((f32 *)&quat, &mtx[0], roll);
                quat_rotate_vec(&dir, &dir, &quat);
                quat_rotate_vec(&fwd, &fwd, &quat);
                vec_scale(&dir, &dir, 32.0f);
                vec_add_ab(&from, &base, &fwd);
                vec_add_ab(&to, &from, &dir);
                r = shotgun_pellet_fire_00546FE0(moby, &from, &to, &l, ang);
                if (r != 0) {
                    saved[count] = r->w98;
                    hits[count] = r;
                    count++;
                    r->w98 = 0;
                }
            }
            {
                s32 j;

                for (j = 0; j < count; j++) {
                    hits[j]->w98 = saved[j];
                }
            }
            pvars->f0 = 1.0f / ent_00546FE0(player, 2)->f28;
        }
    }
}
/* localdecomp:end func_L39_00546FE0 */

/* localdecomp:start func_L39_00547E10 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x2524];
    void *f2524;
    u8 pad2528[0x2544 - 0x2528];
    s32 f2544;
    s32 f2548;
} P_00547E10;

typedef struct {
    u8 pad0[0x50];
    P_00547E10 *f50;
} Q_00547E10;

typedef struct {
    u8 pad0[0x68];
    Q_00547E10 *f68;
} O_00547E10;

typedef struct {
    vu0_v4 v;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} R_00547E10;

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x30 - 0x22];
    f32 f30;
    u8 pad34[0x80 - 0x34];
} E_00547E10;

typedef struct {
    u8 pad0[0x98];
    s32 f98;
} ShotgunHitMoby;

typedef struct {
    u8 pad0[0x18];
    ShotgunHitMoby *x18;
    s32 x1C;
    vu0_v4 x20;
} ShotgunCollResult;

extern P_00547E10 *mp_player_objects_00547E10[];
extern ShotgunCollResult coll_result;
extern E_00547E10 mp_weapon_table_00547E10[];
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern void damage_queue_00547E10(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_on_00547E10(s32);
extern void player_moby_lists_coll_off_00547E10(void);
extern s32 hero_weapon_upgraded_mp_00547E10(u8 *, s32);
extern void *shot_tracer_spawn_mp(vu0_v4 *, vu0_v4 *, vu0_v4 *, s32, s32, u8 *);

/* Fires one shotgun pellet along a line segment: draws its tracer and, on a hit, queues damage
   that falls off with distance and with the pellet's angle off center. Returns the moby hit, or
   0. */
ShotgunHitMoby *shotgun_pellet_fire(O_00547E10 *weapon, vu0_v4 *from, vu0_v4 *to, R_00547E10 *damage_record, f32 ang) {
    vu0_v4 d;
    f32 near_range;
    f32 far_range;
    P_00547E10 *owner;
    P_00547E10 *q;
    void *skip_moby;
    s32 id;
    s32 hit;
    E_00547E10 *weapon_row;
    f32 base_damage;
    f32 distance;
    f32 angle_scale;
    f32 a;
    ShotgunHitMoby *hit_moby;
    f32 max_range;

    owner = weapon->f68->f50;
    if (owner == 0) {
        return 0;
    }
    vec_sub_ab(damage_record, to, from);
    vec_set_length(damage_record, damage_record, 1.5f);
    damage_record->v.w = 5627.9248f;
    id = owner->f2544;
    skip_moby = owner->f2524;
    q = mp_player_objects_00547E10[id];
    id = -1;
    if (q != 0) {
        id = q->f2548;
    }
    player_moby_lists_coll_on_00547E10(id);
    hit = coll_line(from, to, 0x10, skip_moby, 0);
    player_moby_lists_coll_off_00547E10();
    if (hit != 0) {
        vec_sub_ab(&d, to, from);
        vec_set_length(&d, &d, 1.0f);
        vec_sub_ab(&d, &coll_result.x20, from);
        shot_tracer_spawn_mp(from, &d, &coll_result.x20, 1, (s32)weapon, (u8 *)owner);
        if (coll_result.x18 != 0 && coll_result.x18->f98 != 0) {
            {
                s32 i = 2;

                if (hero_weapon_upgraded_mp_00547E10((u8 *)owner, i)) {
                    weapon_row = &mp_weapon_table_00547E10[mp_weapon_table_00547E10[i].b21];
                } else {
                    weapon_row = &mp_weapon_table_00547E10[i];
                }
            }
            base_damage = weapon_row->f30;
            distance = vec_distance(&coll_result.x20, from);
            a = ang - 0.0872664601f;
            if (a < 0.0f) {
                a = 0.0f;
            }
            angle_scale = a / 0.239982769f * 0.5f;
            angle_scale = 1.0f - angle_scale;
            max_range = 33.0f;
            func_L39_00546F30_00547E10((s32)coll_result.x18, &near_range, &far_range);
            if (far_range < 10.0f) {
                max_range = 11.5f;
            }
            if (distance < near_range) {
                damage_record->f1C = (base_damage + base_damage) * angle_scale;
            } else if (distance < far_range) {
                damage_record->f1C = base_damage * angle_scale;
            } else if (distance < max_range) {
                damage_record->f1C = base_damage * 0.6f;
            } else {
                damage_record->f1C = base_damage * 0.3f;
            }
            damage_queue_00547E10(coll_result.x18, damage_record);
        }
        hit_moby = coll_result.x18;
    } else {
        vec_sub_ab(&d, to, from);
        shot_tracer_spawn_mp(from, &d, to, 0, (s32)weapon, (u8 *)owner);
        hit_moby = 0;
    }
    return hit_moby;
}
/* localdecomp:end func_L39_00547E10 */
