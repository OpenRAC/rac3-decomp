#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/weapons/mine_update_mp.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern f32 rand_range_mp(f32, f32);
extern s32 frame_count_mp;

/* localdecomp:start func_L39_00537B28 */
#include "vu0.h"

typedef struct MineShotVarsMp MineShotVarsMp;

typedef struct MineShotMobyMp {
    u8 pad0[0x10];
    vu0_v4 pos;              /* 0x10 */
    u8 b20;                  /* 0x20 */
    u8 pad21[3];
    u8 *cls;                 /* 0x24 */
    u8 pad28[4];
    u8 v2C[8];               /* 0x2C */
    u16 h34;                 /* 0x34 */
    u8 pad36[0xD];
    u8 b43;                  /* 0x43 */
    u8 pad44[0x24];
    MineShotVarsMp *vars;        /* 0x68 */
    u8 pad6C[0x2C];
    s32 i98;                 /* 0x98 */
    s32 i9C;                 /* 0x9C */
    u8 padA0[0xA];
    s16 hAA;                 /* 0xAA */
    u8 padAC[0xC];
    s32 iB8;                 /* 0xB8 */
    u8 bBC;                  /* 0xBC */
    u8 padBD[0x33];
    f32 fF0;                 /* 0xF0 */
    f32 fF4;                 /* 0xF4 */
    f32 fF8;                 /* 0xF8 */
} MineShotMobyMp;

struct MineShotVarsMp {
    vu0_v4 vel;              /* 0x00 */
    u8 pad10[0x24];
    s16 h34;                 /* 0x34 */
    u8 pad36[0xA];
    f32 f40;                 /* 0x40 */
    u8 pad44[4];
    s32 i48;                 /* 0x48 */
    MineShotMobyMp *p4C;         /* 0x4C */
    u8 b50;                  /* 0x50 */
    u8 b51;                  /* 0x51 */
    s16 h52;                 /* 0x52 */
    MineShotMobyMp *p54;         /* 0x54 */
    s32 i58;                 /* 0x58 */
    u8 pad5C[4];
    u8 v60[4];               /* 0x60 */
    u8 v64[4];               /* 0x64 */
    s32 i68;                 /* 0x68 */
    f32 f6C;                 /* 0x6C */
    f32 f70;                 /* 0x70 */
    s32 i74;                 /* 0x74 */
    u8 pad78[4];
    u16 h7C;                 /* 0x7C */
};

typedef struct {
    vu0_v4 v0;
    MineShotMobyMp *p10;
    s32 i14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
    s32 i24;
    s32 i28;
    s32 i2C;
} __attribute__((aligned(16))) A_00537B28;

typedef struct {
    u8 pad0[0x18];
    MineShotMobyMp *p18;         /* 0x18 */
    s32 i1C;                 /* 0x1C */
    vu0_v4 v20;              /* 0x20 */
    vu0_v4 v30;              /* 0x30 */
    vu0_v4 v40;              /* 0x40 */
} MineCollResultMp;

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0xE];
    f32 f30;
    u8 pad34[0x4C];
} MineWeaponRowMp;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 i28;
    s32 i2C;
    u8 pad30[0x430];
} MineCameraViewMp;

typedef union {
    u8 b[8];
    u32 w[2];
} MineDecodeBufferMp;

extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern f32 hover_bomb_gravity;
extern f32 hover_vehicle_bomb_damage;
__asm__(".extern D_L39_0024AD94, 4");
extern f32 hover_vehicle_bomb_blast_radius;
__asm__(".extern D_L39_0024AD98, 4");
extern f32 D_L39_0024AD9C;
__asm__(".extern D_L39_0024AD9C, 4");
extern s16 mine_blast_duration_a;
__asm__(".extern D_L39_0024ADA0, 2");
extern s16 mine_blast_duration_b;
__asm__(".extern D_L39_0024ADA4, 2");
extern s32 mp_water_tiles;
__asm__(".extern D_L39_0024CAF0, 4");
extern s32 mp_water_tile_count;
extern MineWeaponRowMp mp_weapon_table[];
extern MineCollResultMp coll_result;
extern u8 mp_sound_state[];
extern u8 hero_value_decode_table[];
extern void *coll_query_moby_list[];
extern MineCameraViewMp mp_game_cameras[];
extern s16 player_mine_lists_mp[][64];
extern u8 *particle_texture_table[];

extern void mine_thrown_update_mp(MineShotMobyMp *);
/* `team_can_damage_moby` is defined later in this file with struct types of its own: a per-function alias */
extern s32 team_can_damage_moby(s32, MineShotMobyMp *, void *);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void set_vector_length_xy(void *, void *, f32);
extern s32 coll_line(f32 *, u8 *, s32, u8 *, s32);
extern void damage_queue(void *, void *);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void vec_set_length(void *, void *, f32);
extern s32 collision_hit_material(void);
extern void water_grid_disturb(s32, s32, s32, f32, f32, f32, f32);
extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
extern f32 rand_angle_mp(void);
extern f32 rand_range_mp(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int_mp(s32, s32);
extern s32 rand_below_mp(s32);
extern void particle_spawn_falling(void *, void *, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern u8 *moby_moving_collision(MineShotMobyMp *);
extern void vec_scale(f32 *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_l39_approach(f32, f32, f32);
extern void approach_float(void *, f32, f32);
extern void moby_carry_pose(void *, void *, void *, void *, void *, void *);
extern void sound_stop_mp(s32);
extern s32 moby_get_guber(void *);
extern s32 sound_slot_is_playing_mp(void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 timer_tick(void *);
extern u8 *hero_local_get(s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void particle_type_34_spawn_mp(void *, void *, f32, f32, s32);
extern void particle_type_64_spawn_mp(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 func_L01_00447470(s32, s32, f32);
extern s32 colour_swap_channels(s32, s32);
extern void particle_spawn_with_velocity_mp(void *, void *, s32, s32, f32, s32, s32, s32, s32, s32);
extern void mine_blast_spawn(void *, f32, f32, f32, s32, f32, u8, u8, s16, s16, s32);
extern void RemoveMobyFromIndexList(void *, s16 *);
extern void moby_remove(void *);
extern void blob_shadow_add(void *, f32);

/* Reads a scrambled value of the player, using buf as work space: returns 0 when the byte at p
   is 0, otherwise the word rebuilt from the table `hero_value_decode_table`. */
static __inline__ u32 decode_00537B28(u8 *p, MineDecodeBufferMp *buf) {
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
    d = buf->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf->w[0] ^= (u32)p;
    buf->w[1] ^= buf->w[0];
    return buf->w[1];
}

/* Turns the shot's rotation toward the surface direction dir, at most rate radians per angle. d
   and e are work vectors. */
static __inline__ void face_00537B28(MineShotMobyMp *moby, vu0_v4 *d, vu0_v4 *e, vu0_v4 *dir, f32 rate) {
    f32 s;
    f32 c;

    *(vu0_q *)d = *(vu0_q *)dir;
    s = fast_cos(moby->fF8);
    c = fast_sin(moby->fF8);
    e->x = d->x * s + d->y * c;
    s = fast_cos(moby->fF8);
    c = fast_sin(moby->fF8);
    e->y = d->y * s - d->x * c;
    e->z = d->z;
    moby->fF0 = angle_l39_approach(moby->fF0, -fast_atan2(sqrt_asm(e->x * e->x + e->z * e->z), e->y), rate);
    moby->fF4 = angle_l39_approach(moby->fF4, fast_atan2(e->z, e->x), rate);
}

/* Puts a stuck shot back into flight: stops its sound, sets the arming timer to 100 and clears
   its vertical speed. */
static __inline__ void detach_00537B28(MineShotMobyMp *moby, MineShotVarsMp *vars) {
    moby->b20 = 1;
    if (vars->i68 != -1) {
        u8 *e = mp_sound_state + vars->i68 * 128;
        if (*(MineShotMobyMp **)(e + 0xDC) == moby && e[0xD0] != 0) {
            sound_stop_mp(vars->i68);
        }
    }
    vars->i68 = -1;
    vars->h34 = 100;
    vars->vel.z = 0.0f;
}

/* Returns the weapon table entry for item item_id of the player, or the upgraded entry it links
   to when the player has the upgrade. */
static __inline__ MineWeaponRowMp *row_00537B28(u8 *player, s32 item_id) {
    MineWeaponRowMp *e;

    if (hero_weapon_upgraded_mp(player, item_id)) {
        e = &mp_weapon_table[((MineWeaponRowMp *)((u8 *)mp_weapon_table + (item_id << 7)))->b21];
    } else {
        e = (MineWeaponRowMp *)((u8 *)mp_weapon_table + (item_id << 7));
    }
    return e;
}

/* Per-tick update of a shot (class 0x1099, probably a mine). Shots not lobbed by a vehicle or
   turret go to `mine_thrown_update_mp`. A lobbed one falls under gravity, damages what it hits, sinks
   in water, bounces or sticks, homes on a target, and finally explodes with particles and is
   removed. */
void mine_update_mp(MineShotMobyMp *moby) {
    MineShotVarsMp *pvars;

    pvars = moby->vars;
    if (pvars->b51 == 0) {
        mine_thrown_update_mp(moby);
        return;
    }
    {
    u8 *player;
    u8 *moving_surface;
    vu0_v4 v10 = { 0.0f, 0.0f, 0.040000003f, 0.0f };
    vu0_v4 prev_pos;
    vu0_v4 v30 = { 0.0f, 0.0f, 1.0f, 0.0f };
    A_00537B28 damage;
    vu0_v4 t70;
    vu0_v4 t80;
    vu0_v4 t90;
    vu0_v4 tA0;
    A_00537B28 homing_damage;
    f32 player_dist;
    f32 turn_rate;

    moving_surface = 0;
    if (pvars->h7C >= 8) {
        moby_remove(moby);
        return;
    }
    player = mp_player_objects[(s16)pvars->h7C];
    moby->h34 &= ~0x100;
    prev_pos = moby->pos;
    if (!(moby->b20 & 4) && pvars->b51 != 0) {
        vec_add_ab(&moby->pos, &moby->pos, &pvars->vel);
        pvars->vel.z -= hover_bomb_gravity;
    }
    damage.p10 = moby;
    damage.i14 = 0x1030001;
    if (pvars->b51 != 0) {
        damage.f1C = hover_vehicle_bomb_damage;
    } else {
        damage.f1C = row_00537B28(player, 6)->f30;
    }
    damage.i20 = 1;
    *(vu0_q *)&damage.v0 = *(vu0_q *)&pvars->vel;
    set_vector_length_xy(&damage, &damage, 1.0f);
    damage.v0.w = 5627.9248f;
    damage.b18 = 2;
    damage.b19 = 3;
    damage.h1A = *(u16 *)&moby->hAA;
    damage.v0.z = 1.0f;
    if (pvars->b51 != 0) {
        damage.i28 = pvars->i74;
    }

    if (!(moby->b20 & 4) && coll_line((f32 *)&prev_pos, (u8 *)&moby->pos, 0x10, (u8 *)moby, 0)) {
        if (moby->iB8 == (s32)coll_result.p18 && pvars->b51 != 0) {
            return;
        }
        if (team_can_damage_moby(*(s32 *)(player + 0x2548), coll_result.p18, 0)) {
            damage_queue(coll_result.p18, &damage);
        }
        if (pvars->b51 != 0) {
            moby->bBC = 1;
            *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.v20;
            vec_reflect((f32 *)&v10, (f32 *)pvars, (f32 *)&coll_result.v40);
            vec_set_length(&v10, &v10, 0.040000003f);
            vec_set_length(&v30, &coll_result.v40, 1.0f);
        }
        if (pvars->b50 == 0 && collision_hit_material() == 0 && pvars->vel.z < 0.0f) {
            u8 *fx;
            s32 i;
            s32 n;

            water_grid_disturb(mp_water_tiles, mp_water_tile_count, 1, moby->pos.x, moby->pos.y, 0.5f, -0.35f);
            qzero(&pvars->vel);
            pvars->b50 = 1;
            pvars->vel.z = -0.030000001f;
            t70.x = moby->pos.x;
            t70.y = moby->pos.y;
            t70.z = coll_result.v20.z;
            fx = fx_ring_spawn_level(&t70, 3, 2.0f, 1.025f);
            if (fx != 0) {
                fx[0x23] = 0x70;
            }
            for (i = 0; i < 16; i++) {
                f32 ang = rand_angle_mp();
                f32 r = rand_range_mp(0.0f, 0.060000002f);
                t80.x = fast_cos(ang) * r;
                t80.y = fast_sin(ang) * r;
                t80.z = rand_range_mp(0.060000002f, 0.13000001f);
                n = rand_int_mp(0x5A, 0x78);
                particle_spawn_falling(&t70, &t80, rand_below_mp(2), n);
            }
        } else if (pvars->b50 != 0 || collision_hit_material() != 0) {
            if (coll_result.p18 != 0
                && team_can_damage_moby(*(s32 *)(player + 0x2548), coll_result.p18, 0)
                && coll_result.p18->hAA != moby->hAA
                && player != 0
                && coll_result.p18 != *(MineShotMobyMp **)(player + 0x2524)
                && coll_result.p18 != (MineShotMobyMp *)moby->iB8) {
                moby->bBC = 1;
                if (moby->b20 != 1) {
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.v20;
                    moby->pos.z = raycast_down_height_front(&moby->pos, 0, 0, 0.5f);
                }
            } else if (coll_result.p18 != 0 && coll_result.p18->hAA == moby->hAA) {
                vec_sub_ba(&coll_result.v40, &moby->pos, &coll_result.p18->pos);
                if (pvars->vel.z < -0.19600002f) {
                    moby->bBC = 1;
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.v20;
                    vec_reflect((f32 *)&v10, (f32 *)pvars, (f32 *)&coll_result.v40);
                    vec_set_length(&v10, &v10, 0.040000003f);
                    vec_set_length(&v30, &coll_result.v40, 1.0f);
                } else {
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.v20;
                    vec_set_length(&t70, &coll_result.v40, 0.0038800002f);
                    turn_rate = 0.05235988f;
                    vec_add_ba(&moby->pos, &moby->pos, &t70);
                    vec_reflect((f32 *)pvars, (f32 *)pvars, (f32 *)&coll_result.v40);
                    vec_scale((f32 *)pvars, pvars, 0.4f);
                    vec_set_length(&t70, &coll_result.v40, 1.0f);
                    vec3_dot(&t70, &v30);
                    face_00537B28(moby, &t80, &t90, &coll_result.v40, turn_rate);
                }
            } else if ((coll_result.p18 != 0 && player != 0
                        && coll_result.p18 != *(MineShotMobyMp **)(player + 0x2524)
                        && coll_result.p18 != (MineShotMobyMp *)moby->iB8)
                       || coll_result.i1C > 0) {
                if (pvars->b50 != 0 || collision_hit_material() == 0 || pvars->vel.z < -0.19600002f) {
                    moby->bBC = 1;
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.v20;
                    vec_reflect((f32 *)&v10, (f32 *)pvars, (f32 *)&coll_result.v40);
                    vec_set_length(&v10, &v10, 0.040000003f);
                    vec_set_length(&v30, &coll_result.v40, 1.0f);
                } else {
                    if (coll_result.p18 != 0) {
                        moving_surface = moby_moving_collision(coll_result.p18);
                    }
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result.v20;
                    vec_set_length(&t70, &coll_result.v40, 0.0038800002f);
                    vec_add_ba(&moby->pos, &moby->pos, &t70);
                    *(vu0_q *)&tA0 = *(vu0_q *)&pvars->vel;
                    vec_reflect((f32 *)pvars, (f32 *)pvars, (f32 *)&coll_result.v40);
                    vec_scale((f32 *)pvars, pvars, 0.6f);
                    pvars->vel.z *= 0.5f;
                    if (pvars->f6C == 0.0f) {
                        f32 a;
                        pvars->f6C = fabs_asm(tA0.z) * 2.0f;
                        a = -2.3561945f;
                        if (0.0f < tA0.z) {
                            a = 0.7853982f;
                        }
                        pvars->f70 = a;
                        pvars->i74 = frame_count_mp;
                    }
                    vec_set_length(&t70, &coll_result.v40, 1.0f);
                    if (vec3_dot(&t70, &v30) > 0.707f && tA0.z < 0.0f) {
                        f32 h = raycast_down_height_front(&moby->pos, 0, 0, 0.5f);
                        if (moby->pos.z < h) {
                            moby->pos.z = h;
                        }
                        pvars->vel.z = -pvars->vel.z;
                        if (vec_length(pvars) < 0.010000001f || moving_surface != 0) {
                            qzero(&pvars->vel);
                            moby->b20 |= 4;
                            if (moby->b43 != 2) {
                                moby_anim_blend(moby, 2, 0, 10);
                            }
                            moby->i98 = *(s32 *)(moby->cls + 0x10);
                            moby->i9C = 0;
                            if (coll_result.p18 != 0 && moving_surface != 0) {
                                pvars->p4C = coll_result.p18;
                            }
                        }
                    }
                    turn_rate = 0.05235988f;
                    face_00537B28(moby, &t80, &t90, &coll_result.v40, turn_rate);
                }
            }
        }
    } else if (moby->b20 & 4) {
        f32 h;
        s32 flag;

        approach_float(moby->v2C, *(f32 *)(moby->cls + 0x24) * 1.25f, *(f32 *)(moby->cls + 0x24) * 0.05f);
        h = raycast_down_height_front(&moby->pos, 0, 0, 0.5f);
        if (pvars->p4C != 0) {
            MineShotMobyMp *o = pvars->p4C;
            if (o->b20 == 0xFE || pvars->p4C->b20 == 0xFD) {
                moby->bBC = 1;
                pvars->p4C = 0;
            } else if (coll_result.p18 != 0) {
                moving_surface = moby_moving_collision(coll_result.p18);
                if (moving_surface != 0) {
                    moby_carry_pose(moby, pvars->p4C, &moby->pos, &moby->fF0, &moby->pos, &moby->fF0);
                }
            }
            if (moving_surface == 0) {
                detach_00537B28(moby, pvars);
                pvars->p4C = 0;
            }
        } else if (!(moby->b20 & 0x10)) {
            if (moby->pos.z - h < 0.016f) {
                moby->pos.z = h;
                pvars->h34 = 0;
                if (coll_result.p18 != 0 && moby_moving_collision(coll_result.p18) != 0) {
                    pvars->p4C = coll_result.p18;
                }
            } else {
                detach_00537B28(moby, pvars);
            }
        }

        flag = 0;
        if (pvars->p54 != 0) {
            u8 *r = (u8 *)moby_get_guber(pvars->p54);
            u8 *q = 0;
            if (r != 0 && (r[3] & 0xF) == 0) {
                q = r;
            }
            if (q != 0) {
                if ((decode_00537B28(q + 0x19E6, (MineDecodeBufferMp *)&t70) ^ 0x14) == 0
                    || (decode_00537B28(q + 0x19E4, (MineDecodeBufferMp *)&t70) ^ 0x7A) == 0) {
                    flag = 1;
                }
            }
        }
        if (pvars->p54 == 0 || pvars->p54->b20 == 0xFE || pvars->p54->b20 == 0xFD || flag != 0
            || !(pvars->p54->h34 & 0x1000)) {
            if (moby->b20 & 0x10) {
                detach_00537B28(moby, pvars);
                pvars->p54 = 0;
            }
        }
        if (pvars->p54 != 0 && (moby->b20 & 0x10)) {
            MineWeaponRowMp *row;

            *(vu0_q *)&t80 = *(vu0_q *)&moby->pos;
            if (sound_slot_is_playing_mp(moby, pvars->i68) == 0) {
                pvars->i68 = moby_play_sound_mp(1, 4, moby);
            }
            pvars->f40 += 0.0032000002f;
            if (pvars->f40 > 0.16000001f) {
                pvars->f40 = 0.16000001f;
            }
            if (pvars->h52 == 1) {
                moby->pos.z += 0.060000002f;
                if (timer_tick(&pvars->i48)) {
                    pvars->i48 = 6;
                    pvars->h52 = 2;
                }
            } else if (pvars->h52 == 2) {
                moby->pos.z -= 0.060000002f;
                if (timer_tick(&pvars->i48)) {
                    pvars->h52 = 0;
                }
            }
            vec_sub_ba(&t70, &pvars->p54->pos, &moby->pos);
            vec_set_length(&t70, &t70, pvars->f40);
            vec_add_ab(&moby->pos, &moby->pos, &t70);
            if (player != 0 ? hero_weapon_upgraded_mp(player, 6) : hero_weapon_upgraded_mp(hero_local_get(0), 6)) {
                row = mp_weapon_table + mp_weapon_table[6].b21;
            } else {
                row = mp_weapon_table;
                row += 6;
            }
            damage_info_fill(&homing_damage, moby, 0x30001, row->f30, &t70);
            if (pvars->b51 != 0) {
                homing_damage.b19 = 3;
            }
            *(vu0_q *)&t90 = *(vu0_q *)&moby->pos;
            t90.z += 0.35f;
            if (ball_damage(&t90, 0x10, moby, &homing_damage, 0.35f) && coll_result.p18 != 0
                && (coll_result.p18->h34 & 0x1000)
                && coll_result.p18->hAA != 0x363 && coll_result.p18->hAA != 0x1099
                && coll_result.p18->hAA != 0x458 && coll_result.p18->hAA != 0x365
                && coll_result.p18->hAA != 0x367) {
                moby->bBC = 1;
            }
            *(vu0_q *)&t90 = *(vu0_q *)&moby->pos;
            t90.z += 0.25f;
            if (coll_sphere_push(&t90, 0, moby, 0.25f)) {
                vec_sub_ba(&tA0, &coll_result.v30, &t90);
                vec_add_ba(&moby->pos, &moby->pos, &tA0);
            }
            if (timer_tick(&pvars->i58)) {
                moby->bBC = 1;
            }
        }
        moby_wobble(moby, pvars->v60, pvars->v64, 0.5235988f, 0.010471976f, 0.0059341197f);
        if (moby->b20 & 4) {
            vec_sub_ba(&t80, &moby->pos, &prev_pos);
            *(vu0_q *)&t70 = *(vu0_q *)&t80;
            *(vu0_q *)&pvars->vel = *(vu0_q *)&t70;
        }
    }
    if (moby->bBC != 0 && player != 0) {
        player_dist = vec_distance_xy(&moby->pos, player + 0x23A0);
        if (pvars->b50 == 0) {
            s32 r;
            MineWeaponRowMp *row;
            f32 f;

            r = ball_damage(&moby->pos, 0x10, moby, 0, pvars->b51 != 0 ? hover_vehicle_bomb_blast_radius : 2.0f);
            row = row_00537B28(player, 6);
            f = row->f30;
            *(vu0_q *)&t70 = *(vu0_q *)&moby->pos;
            blast_damage_apply(moby, &t70, coll_query_moby_list, r, pvars->b51 != 0 ? moby->iB8 : 0, 0x1010001, 4, 3, -1,
                              pvars->b51 != 0 ? hover_vehicle_bomb_damage : f, 0.25f, 1.5f);
        }
        if (pvars->b50 != 0) {
            f32 gz;
            s32 i;
            s32 j;
            s32 k;
            s32 r;
            s32 g;
            s32 b;

            *(vu0_q *)&t70 = *(vu0_q *)&moby->pos;
            t70.z += 3.5f;
            gz = raycast_down_height_front(&t70, 0, 0, 0.5f);
            for (i = 0; i < 150; i++) {
                *(vu0_q *)&t90 = 0;
                t90.x = rand_range_mp(-1.0f, 1.0f);
                t90.y = rand_range_mp(-1.0f, 1.0f);
                t90.z = rand_range_mp(-0.5f, -2.0f);
                *(vu0_q *)&t80 = *(vu0_q *)&t90;
                vec_set_length(&t80, &t80, rand_range_mp(0.080000006f, 0.16000001f));
                particle_type_34_spawn_mp(&moby->pos, &t80, rand_range_mp(0.05f, 0.1f) * 210000.0f, gz, 0x88A0A0A0);
            }
            r = 0x60;
            g = 0x60;
            b = 0x7F;
            for (j = 0; j < 150; j++) {
                f32 rr;
                f32 ang;
                *(vu0_q *)&t90 = 0;
                t90.x = rand_range_mp(-0.015000001f, 0.015000001f);
                t90.y = rand_range_mp(-0.015000001f, 0.015000001f);
                t90.z = rand_range_mp(0.080000006f, 0.32000002f);
                *(vu0_q *)&t80 = *(vu0_q *)&t90;
                rr = rand_range_mp(0.0f, 0.35f);
                ang = rand_angle_mp();
                t90.x = fast_cos(ang) * rr;
                t90.y = fast_sin(ang) * rr;
                t90.z = 0.0f;
                vec_add_ba(&t90, &t90, &moby->pos);
                t90.z = gz + 0.5f;
                t80.z -= rr * 0.020000001f * 8.0f;
                particle_type_64_spawn_mp(&t90, &t80, 0, rand_range_mp(0.35f, 1.25f), gz, 0.008f, ((0x16 << 24) | (b << 16) | (g << 8) | r), ((b << 16) | (g << 8) | r), 1);
            }
            for (k = 0; k < 20; k++) {
                s32 ca;
                s32 cb;
                f32 life;
                s32 n;
                ca = func_L01_00447470(0x7F000000, ((0x7F << 24) | (b << 16) | (g << 8) | r), rand_range_mp(0.25f, 1.0f));
                cb = func_L01_00447470(0, (((b / 2) << 16) | ((g / 2) << 8) | (r / 2)), rand_range_mp(0.5f, 1.0f));
                t90.x = rand_range_mp(-3.0f, 3.0f);
                t90.y = rand_range_mp(-3.0f, 3.0f);
                t90.z = rand_range_mp(0.080000006f, 0.28000003f);
                vec_set_length(&t90, &t90, rand_range_mp(1.5f, 3.0f) * 0.020000001f);
                t90.z = rand_range_mp(3.0f, 6.0f) * 0.020000001f;
                *(vu0_q *)&t80 = *(vu0_q *)&moby->pos;
                t80.z = gz;
                ca = colour_swap_channels(ca, 0);
                cb = colour_swap_channels(cb, 0);
                life = rand_range_mp(31500.002f, 52500.0f);
                n = rand_int_mp(0x4B, 0x7D);
                particle_spawn_with_velocity_mp(&t80, &t90, ca, cb, life, n, 1, *particle_texture_table[11], -1, 0);
            }
        } else {
            mine_blast_spawn(&moby->pos, pvars->b51 != 0 ? D_L39_0024AD9C : 1.0f, 2.0f, 1.0f, 0, 1.4f, 0x7F, 0x30,
                              mine_blast_duration_a, mine_blast_duration_b, 0);
        }
        moby->bBC = 0;
        moby_play_sound_mp(2, 0, moby);
        if (player != 0 && player[0x1A14] != 0) {
            MineCameraViewMp *e = &mp_game_cameras[player[0x24C9]];
            if (player_dist < 8.0f) {
                e->f20 = 0.55f - player_dist * 0.0225f;
            } else {
                e->f20 = 0.100000024f;
            }
            (mp_game_cameras + player[0x24C9])->i28 = 0x36;
            (mp_game_cameras + player[0x24C9])->i2C = 0;
        }
        RemoveMobyFromIndexList(moby, player_mine_lists_mp[*(s32 *)(player + 0x2544)]);
        moby_remove(moby);
    } else {
        blob_shadow_add(moby, 0.25f);
    }
    }
}
/* localdecomp:end func_L39_00537B28 */
