#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern f32 rand_range_mp_us(f32, f32);
extern s32 frame_count_mp_us;

/* NTSC-U counterpart of func_L39_00537B28 (src/levels/shared/L39_00537B28.c). */
/* localdecomp:start func_L39_00537398 */
#include "vu0.h"

typedef struct MineShotVarsMp MineShotVarsMp;

typedef struct MineShotMobyMp {
    u8 pad0[0x10];
    vu0_v4 pos;              /* 0x10 */
    u8 b20;                  /* 0x20 */
    u8 pad21[3];
    u8 *cls;                 /* 0x24 */
    u8 pad28[4];
    f32 scale;
    u8 pad30[4];             /* 0x30 */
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
    vu0_v4 rotation;         /* 0xF0 */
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
    f32 f60;               /* 0x60 */
    f32 f64;               /* 0x64 */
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

extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20, 32");
extern f32 hover_bomb_gravity_us;
extern f32 hover_vehicle_bomb_damage_us;
__asm__(".extern D_L39_0024AEA4, 4");
extern f32 D_L39_0024AEA8;
__asm__(".extern D_L39_0024AEA8, 4");
extern f32 D_L39_0024AEAC;
__asm__(".extern D_L39_0024AEAC, 4");
extern s16 mine_blast_duration_a_us;
__asm__(".extern D_L39_0024AEB0, 2");
extern s16 mine_blast_duration_b_us;
__asm__(".extern D_L39_0024AEB4, 2");
extern void *D_L39_0024CBF0_00538C08;
__asm__(".extern D_L39_0024CBF0_00538C08, 4");
extern s32 D_L39_0024CBF8_00538C08;
extern MineWeaponRowMp mp_weapon_table_us[];
extern MineCollResultMp coll_result_mp_us;
extern u8 mp_sound_state_us[];
extern u8 hero_value_decode_table_us[];
extern MineShotMobyMp *coll_query_moby_list_us[];
extern MineCameraViewMp mp_game_cameras_us[];
extern u16 player_mine_lists_mp_us[][64];
extern u8 *particle_texture_table_mp_us[];

extern void mine_thrown_update_mp(MineShotMobyMp *);
extern s32 team_can_damage_moby(s32, MineShotMobyMp *, void *);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void func_00388880(void *, void *, f32);
extern s32 func_003CE740(f32 *, u8 *, s32, u8 *, void *);
extern void damage_queue(void *, void *);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void func_00388830(void *, void *, f32);
extern s32 func_003D00C0(void);
extern void water_grid_disturb(void *, s32, s32, f32, f32, f32, f32);
extern u8 *fx_ring_spawn_level(void *, u8, f32, f32);
extern f32 rand_angle_mp_us(void);
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 rand_below_mp_us(s32);
extern void *particle_spawn_falling_us(void *, void *, s32, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern s32 func_003BF7E8(MineShotMobyMp *);
extern void func_003886E8(f32 *, void *, f32);
extern f32 func_00388730(void *, void *);
extern f32 func_00388770(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 angle_l39_approach(f32, f32, f32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern s32 moby_carry_pose(s32, u8 *, vu0_q *, vu0_q *, vu0_q *, vu0_q *);
extern void sound_stop_mp(s32);
extern s32 moby_get_guber(void *);
extern s32 sound_slot_is_playing_mp(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 func_00388398(void *);
extern u8 *hero_local_get(s32);
extern void damage_info_fill(void *, s32, s32, f32, void *);
extern s32 func_003CF790(void *, s32, void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void moby_wobble(void *, f32 *, f32 *, f32, f32, f32);
extern f32 func_00388800(void *, void *);
extern void blast_damage_apply(MineShotMobyMp *, vu0_v4 *, MineShotMobyMp **, s32, MineShotMobyMp *, s32, s32, s32, s32, f32, f32, f32);
extern u8 *particle_type_34_spawn_mp_us(void *, f32 *, f32, f32, s32);
extern void *particle_type_64_spawn_mp(void *, void *, s32, f32, f32, f32, u32, u32, s32);
extern s32 func_L01_00444338(s32, s32, f32);
extern u32 colour_swap_channels(u32, s32);
typedef struct FirePuff_465738 FirePuff_465738;
extern FirePuff_465738 *func_L39_005C5838(vu0_q *, vu0_q *, s32, s32, f32, s32, s32, s32, s32, s32);
extern void mine_blast_spawn_us(void *, f32, f32, f32, s32, f32, u8, u8, s16, s16, s32);
extern void RemoveMobyFromIndexList(s32, u16 *);
extern void func_003BD360(s32);
extern void blob_shadow_add(void *, f32);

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
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf->w[0] ^= (u32)p;
    buf->w[1] ^= buf->w[0];
    return buf->w[1];
}

static __inline__ void face_00537B28(MineShotMobyMp *moby, vu0_v4 *d, vu0_v4 *e, vu0_v4 *dir, f32 rate) {
    f32 s;
    f32 c;

    *(vu0_q *)d = *(vu0_q *)dir;
    s = func_00388960(moby->rotation.z);
    c = func_00388978(moby->rotation.z);
    e->x = d->x * s + d->y * c;
    s = func_00388960(moby->rotation.z);
    c = func_00388978(moby->rotation.z);
    e->y = d->y * s - d->x * c;
    e->z = d->z;
    moby->rotation.x = angle_l39_approach(moby->rotation.x, -func_00388A28(sqrt_asm(e->x * e->x + e->z * e->z), e->y), rate);
    moby->rotation.y = angle_l39_approach(moby->rotation.y, func_00388A28(e->z, e->x), rate);
}

static __inline__ void detach_00537B28(MineShotMobyMp *moby, MineShotVarsMp *vars) {
    moby->b20 = 1;
    if (vars->i68 != -1) {
        u8 *e = mp_sound_state_us + vars->i68 * 128;
        if (*(MineShotMobyMp **)(e + 0xDC) == moby && e[0xD0] != 0) {
            sound_stop_mp(vars->i68);
        }
    }
    vars->i68 = -1;
    vars->h34 = 120;
    vars->vel.z = 0.0f;
}

static __inline__ MineWeaponRowMp *row_00537B28(u8 *player, s32 mode) {
    MineWeaponRowMp *e;

    if (hero_weapon_upgraded_mp(player, mode)) {
        e = &mp_weapon_table_us[((MineWeaponRowMp *)((u8 *)mp_weapon_table_us + (mode << 7)))->b21];
    } else {
        e = (MineWeaponRowMp *)((u8 *)mp_weapon_table_us + (mode << 7));
    }
    return e;
}

void func_L39_00537398(MineShotMobyMp *moby) {
    MineShotVarsMp *vars;

    vars = moby->vars;
    if (vars->b51 == 0) {
        mine_thrown_update_mp(moby);
        return;
    }
    {
    u8 *player;
    s32 grab;
    vu0_v4 v10 = { 0.0f, 0.0f, 0.033333335f, 0.0f };
    vu0_v4 saved;
    vu0_v4 v30 = { 0.0f, 0.0f, 1.0f, 0.0f };
    A_00537B28 args;
    vu0_v4 t70;
    union {
        vu0_v4 v;
        f32 xyz[4];
    } t80;
    vu0_v4 t90;
    vu0_v4 tA0;
    A_00537B28 hb;
    f32 dist;
    f32 rate;

    grab = 0;
    if (vars->h7C >= 8) {
        func_003BD360((s32)moby);
        return;
    }
    player = mp_player_objects_us[(s16)vars->h7C];
    moby->h34 &= ~0x100;
    saved = moby->pos;
    if (!(moby->b20 & 4) && vars->b51 != 0) {
        vec_add_ab(&moby->pos, &moby->pos, &vars->vel);
        vars->vel.z -= hover_bomb_gravity_us;
    }
    args.p10 = moby;
    args.i14 = 0x1030001;
    if (vars->b51 != 0) {
        args.f1C = hover_vehicle_bomb_damage_us;
    } else {
        args.f1C = row_00537B28(player, 6)->f30;
    }
    args.i20 = 1;
    *(vu0_q *)&args.v0 = *(vu0_q *)&vars->vel;
    func_00388880(&args, &args, 1.0f);
    args.v0.w = 5627.9248f;
    args.b18 = 2;
    args.b19 = 3;
    args.h1A = *(u16 *)&moby->hAA;
    args.v0.z = 1.0f;
    if (vars->b51 != 0) {
        args.i28 = vars->i74;
    }

    if (!(moby->b20 & 4) && func_003CE740((f32 *)&saved, (u8 *)&moby->pos, 0x10, (u8 *)moby, 0)) {
        if (moby->iB8 == (s32)coll_result_mp_us.p18 && vars->b51 != 0) {
            return;
        }
        if (team_can_damage_moby(*(s32 *)(player + 0x2548), coll_result_mp_us.p18, 0)) {
            damage_queue(coll_result_mp_us.p18, &args);
        }
        if (vars->b51 != 0) {
            moby->bBC = 1;
            *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result_mp_us.v20;
            vec_reflect((f32 *)&v10, (f32 *)vars, (f32 *)&coll_result_mp_us.v40);
            func_00388830(&v10, &v10, 0.033333335f);
            func_00388830(&v30, &coll_result_mp_us.v40, 1.0f);
        }
        if (vars->b50 == 0 && func_003D00C0() == 0 && vars->vel.z < 0.0f) {
            u8 *fx;
            s32 i;
            s32 n;

            water_grid_disturb(D_L39_0024CBF0_00538C08, D_L39_0024CBF8_00538C08, 1, moby->pos.x, moby->pos.y, 0.5f, -0.35f);
            qzero(&vars->vel);
            vars->b50 = 1;
            vars->vel.z = -0.025000002f;
            t70.x = moby->pos.x;
            t70.y = moby->pos.y;
            t70.z = coll_result_mp_us.v20.z;
            fx = fx_ring_spawn_level(&t70, 3, 2.0f, 1.025f);
            if (fx != 0) {
                fx[0x23] = 0x70;
            }
            for (i = 0; i < 16; i++) {
                f32 ang = rand_angle_mp_us();
                f32 r = rand_range_mp_us(0.0f, 0.050000004f);
                t80.v.x = func_00388960(ang) * r;
                t80.v.y = func_00388978(ang) * r;
                t80.v.z = rand_range_mp_us(0.050000004f, 0.10833334f);
                n = rand_int_mp_us(0x5A, 0x78);
                particle_spawn_falling_us(&t70, &t80, rand_below_mp_us(2), n);
            }
        } else if (vars->b50 != 0 || func_003D00C0() != 0) {
            if (coll_result_mp_us.p18 != 0
                && team_can_damage_moby(*(s32 *)(player + 0x2548), coll_result_mp_us.p18, 0)
                && coll_result_mp_us.p18->hAA != moby->hAA
                && player != 0
                && coll_result_mp_us.p18 != *(MineShotMobyMp **)(player + 0x2524)
                && coll_result_mp_us.p18 != (MineShotMobyMp *)moby->iB8) {
                moby->bBC = 1;
                if (moby->b20 != 1) {
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result_mp_us.v20;
                    moby->pos.z = func_003BE7F0(&moby->pos, 0, 0, 0.5f);
                }
            } else if (coll_result_mp_us.p18 != 0 && coll_result_mp_us.p18->hAA == moby->hAA) {
                vec_sub_ba(&coll_result_mp_us.v40, &moby->pos, &coll_result_mp_us.p18->pos);
                if (vars->vel.z < -0.16333334f) {
                    moby->bBC = 1;
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result_mp_us.v20;
                    vec_reflect((f32 *)&v10, (f32 *)vars, (f32 *)&coll_result_mp_us.v40);
                    func_00388830(&v10, &v10, 0.033333335f);
                    func_00388830(&v30, &coll_result_mp_us.v40, 1.0f);
                } else {
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result_mp_us.v20;
                    func_00388830(&t70, &coll_result_mp_us.v40, 0.0026944445f);
                    rate = 0.05235988f;
                    vec_add_ba(&moby->pos, &moby->pos, &t70);
                    vec_reflect((f32 *)vars, (f32 *)vars, (f32 *)&coll_result_mp_us.v40);
                    func_003886E8((f32 *)vars, vars, 0.4f);
                    func_00388830(&t70, &coll_result_mp_us.v40, 1.0f);
                    func_00388730(&t70, &v30);
                    face_00537B28(moby, &t80.v, &t90, &coll_result_mp_us.v40, rate);
                }
            } else if ((coll_result_mp_us.p18 != 0 && player != 0
                        && coll_result_mp_us.p18 != *(MineShotMobyMp **)(player + 0x2524)
                        && coll_result_mp_us.p18 != (MineShotMobyMp *)moby->iB8)
                       || coll_result_mp_us.i1C > 0) {
                if (vars->b50 != 0 || func_003D00C0() == 0 || vars->vel.z < -0.16333334f) {
                    moby->bBC = 1;
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result_mp_us.v20;
                    vec_reflect((f32 *)&v10, (f32 *)vars, (f32 *)&coll_result_mp_us.v40);
                    func_00388830(&v10, &v10, 0.033333335f);
                    func_00388830(&v30, &coll_result_mp_us.v40, 1.0f);
                } else {
                    if (coll_result_mp_us.p18 != 0) {
                        grab = func_003BF7E8(coll_result_mp_us.p18);
                    }
                    *(vu0_q *)&moby->pos = *(vu0_q *)&coll_result_mp_us.v20;
                    func_00388830(&t70, &coll_result_mp_us.v40, 0.0026944445f);
                    vec_add_ba(&moby->pos, &moby->pos, &t70);
                    *(vu0_q *)&tA0 = *(vu0_q *)&vars->vel;
                    vec_reflect((f32 *)vars, (f32 *)vars, (f32 *)&coll_result_mp_us.v40);
                    func_003886E8((f32 *)vars, vars, 0.6f);
                    vars->vel.z *= 0.5f;
                    if (vars->f6C == 0.0f) {
                        f32 a;
                        vars->f6C = fabs_asm(tA0.z) * 2.0f;
                        a = -2.3561945f;
                        if (0.0f < tA0.z) {
                            a = 0.7853982f;
                        }
                        vars->f70 = a;
                        vars->i74 = frame_count_mp_us;
                    }
                    func_00388830(&t70, &coll_result_mp_us.v40, 1.0f);
                    if (func_00388730(&t70, &v30) > 0.707f && tA0.z < 0.0f) {
                        f32 h = func_003BE7F0(&moby->pos, 0, 0, 0.5f);
                        if (moby->pos.z < h) {
                            moby->pos.z = h;
                        }
                        vars->vel.z = -vars->vel.z;
                        if (func_00388770(vars) < 0.008333334f || grab != 0) {
                            qzero(&vars->vel);
                            moby->b20 |= 4;
                            if (moby->b43 != 2) {
                                func_003BE4F0(moby, 2, 0, 10);
                            }
                            moby->i98 = *(s32 *)(moby->cls + 0x10);
                            moby->i9C = 0;
                            if (coll_result_mp_us.p18 != 0 && grab != 0) {
                                vars->p4C = coll_result_mp_us.p18;
                            }
                        }
                    }
                    rate = 0.05235988f;
                    face_00537B28(moby, &t80.v, &t90, &coll_result_mp_us.v40, rate);
                }
            }
        }
    } else if (moby->b20 & 4) {
        f32 h;
        s32 flag;

        func_003BEBF8(&moby->scale, *(f32 *)(moby->cls + 0x24) * 1.25f, *(f32 *)(moby->cls + 0x24) * 0.05f);
        h = func_003BE7F0(&moby->pos, 0, 0, 0.5f);
        if (vars->p4C != 0) {
            MineShotMobyMp *o = vars->p4C;
            if (o->b20 == 0xFE || vars->p4C->b20 == 0xFD) {
                moby->bBC = 1;
                vars->p4C = 0;
            } else if (coll_result_mp_us.p18 != 0) {
                grab = func_003BF7E8(coll_result_mp_us.p18);
                if (grab != 0) {
                    moby_carry_pose((s32)moby, (u8 *)vars->p4C, (vu0_q *)&moby->pos, (vu0_q *)&moby->rotation,
                                      (vu0_q *)&moby->pos, (vu0_q *)&moby->rotation);
                }
            }
            if (grab == 0) {
                detach_00537B28(moby, vars);
                vars->p4C = 0;
            }
        } else if (!(moby->b20 & 0x10)) {
            if (moby->pos.z - h < 0.011111111f) {
                moby->pos.z = h;
                vars->h34 = 0;
                if (coll_result_mp_us.p18 != 0 && func_003BF7E8(coll_result_mp_us.p18) != 0) {
                    vars->p4C = coll_result_mp_us.p18;
                }
            } else {
                detach_00537B28(moby, vars);
            }
        }

        flag = 0;
        if (vars->p54 != 0) {
            u8 *r = (u8 *)moby_get_guber(vars->p54);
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
        if (vars->p54 == 0 || vars->p54->b20 == 0xFE || vars->p54->b20 == 0xFD || flag != 0
            || !(vars->p54->h34 & 0x1000)) {
            if (moby->b20 & 0x10) {
                detach_00537B28(moby, vars);
                vars->p54 = 0;
            }
        }
        if (vars->p54 != 0 && (moby->b20 & 0x10)) {
            MineWeaponRowMp *row;

            *(vu0_q *)&t80 = *(vu0_q *)&moby->pos;
            if (sound_slot_is_playing_mp((s32)moby, vars->i68) == 0) {
                vars->i68 = moby_play_sound_mp(1, 4, moby);
            }
            vars->f40 += 0.0022222223f;
            if (vars->f40 > 0.13333334f) {
                vars->f40 = 0.13333334f;
            }
            if (vars->h52 == 1) {
                moby->pos.z += 0.05f;
                if (func_00388398(&vars->i48)) {
                    vars->i48 = 7;
                    vars->h52 = 2;
                }
            } else if (vars->h52 == 2) {
                moby->pos.z -= 0.05f;
                if (func_00388398(&vars->i48)) {
                    vars->h52 = 0;
                }
            }
            vec_sub_ba(&t70, &vars->p54->pos, &moby->pos);
            func_00388830(&t70, &t70, vars->f40);
            vec_add_ab(&moby->pos, &moby->pos, &t70);
            if (player != 0 ? hero_weapon_upgraded_mp(player, 6) : hero_weapon_upgraded_mp(hero_local_get(0), 6)) {
                row = mp_weapon_table_us + mp_weapon_table_us[6].b21;
            } else {
                row = mp_weapon_table_us;
                row += 6;
            }
            damage_info_fill(&hb, (s32)moby, 0x30001, row->f30, &t70);
            if (vars->b51 != 0) {
                hb.b19 = 3;
            }
            *(vu0_q *)&t90 = *(vu0_q *)&moby->pos;
            t90.z += 0.35f;
            if (func_003CF790(&t90, 0x10, moby, &hb, 0.35f) && coll_result_mp_us.p18 != 0
                && (coll_result_mp_us.p18->h34 & 0x1000)
                && coll_result_mp_us.p18->hAA != 0x363 && coll_result_mp_us.p18->hAA != 0x1099
                && coll_result_mp_us.p18->hAA != 0x458 && coll_result_mp_us.p18->hAA != 0x365
                && coll_result_mp_us.p18->hAA != 0x367) {
                moby->bBC = 1;
            }
            *(vu0_q *)&t90 = *(vu0_q *)&moby->pos;
            t90.z += 0.25f;
            if (coll_sphere_push(&t90, 0, moby, 0.25f)) {
                vec_sub_ba(&tA0, &coll_result_mp_us.v30, &t90);
                vec_add_ba(&moby->pos, &moby->pos, &tA0);
            }
            if (func_00388398(&vars->i58)) {
                moby->bBC = 1;
            }
        }
        moby_wobble(moby, &vars->f60, &vars->f64, 0.5235988f, 0.008726647f, 0.0049451f);
        if (moby->b20 & 4) {
            vec_sub_ba(&t80, &moby->pos, &saved);
            *(vu0_q *)&t70 = *(vu0_q *)&t80;
            *(vu0_q *)&vars->vel = *(vu0_q *)&t70;
        }
    }
    if (moby->bBC != 0 && player != 0) {
        dist = func_00388800(&moby->pos, player + 0x23A0);
        if (vars->b50 == 0) {
            s32 r;
            MineWeaponRowMp *row;
            f32 f;

            r = func_003CF790(&moby->pos, 0x10, moby, 0, vars->b51 != 0 ? D_L39_0024AEA8 : 2.0f);
            row = row_00537B28(player, 6);
            f = row->f30;
            *(vu0_q *)&t70 = *(vu0_q *)&moby->pos;
            blast_damage_apply(moby, &t70, coll_query_moby_list_us, r, vars->b51 != 0 ? (MineShotMobyMp *)moby->iB8 : 0, 0x1010001, 4, 3, -1,
                              vars->b51 != 0 ? hover_vehicle_bomb_damage_us : f, 0.25f, 1.5f);
        }
        if (vars->b50 != 0) {
            f32 gz;
            s32 i;
            s32 j;
            s32 k;
            s32 r;
            s32 g;
            s32 b;

            *(vu0_q *)&t70 = *(vu0_q *)&moby->pos;
            t70.z += 3.5f;
            gz = func_003BE7F0(&t70, 0, 0, 0.5f);
            for (i = 0; i < 150; i++) {
                *(vu0_q *)&t90 = 0;
                t90.x = rand_range_mp_us(-1.0f, 1.0f);
                t90.y = rand_range_mp_us(-1.0f, 1.0f);
                t90.z = rand_range_mp_us(-0.5f, -2.0f);
                *(vu0_q *)&t80 = *(vu0_q *)&t90;
                func_00388830(&t80, &t80, rand_range_mp_us(0.06666667f, 0.13333334f));
                particle_type_34_spawn_mp_us(&moby->pos, t80.xyz, rand_range_mp_us(0.05f, 0.1f) * 210000.0f, gz, 0x88A0A0A0);
            }
            r = 0x60;
            g = 0x60;
            b = 0x7F;
            for (j = 0; j < 150; j++) {
                f32 rr;
                f32 ang;
                *(vu0_q *)&t90 = 0;
                t90.x = rand_range_mp_us(-0.012500001f, 0.012500001f);
                t90.y = rand_range_mp_us(-0.012500001f, 0.012500001f);
                t90.z = rand_range_mp_us(0.06666667f, 0.26666668f);
                *(vu0_q *)&t80 = *(vu0_q *)&t90;
                rr = rand_range_mp_us(0.0f, 0.35f);
                ang = rand_angle_mp_us();
                t90.x = func_00388960(ang) * rr;
                t90.y = func_00388978(ang) * rr;
                t90.z = 0.0f;
                vec_add_ba(&t90, &t90, &moby->pos);
                t90.z = gz + 0.5f;
                t80.v.z -= rr * 0.016666668f * 8.0f;
                particle_type_64_spawn_mp(&t90, &t80, 0, rand_range_mp_us(0.35f, 1.25f), gz, 0.0055555557f, ((0x16 << 24) | (b << 16) | (g << 8) | r), ((b << 16) | (g << 8) | r), 1);
            }
            for (k = 0; k < 20; k++) {
                s32 ca;
                s32 cb;
                f32 size;
                s32 life;
                ca = func_L01_00444338(0x7F000000, ((0x7F << 24) | (b << 16) | (g << 8) | r), rand_range_mp_us(0.25f, 1.0f));
                cb = func_L01_00444338(0, (((b / 2) << 16) | ((g / 2) << 8) | (r / 2)), rand_range_mp_us(0.5f, 1.0f));
                t90.x = rand_range_mp_us(-3.0f, 3.0f);
                t90.y = rand_range_mp_us(-3.0f, 3.0f);
                t90.z = rand_range_mp_us(0.06666667f, 0.23333335f);
                func_00388830(&t90, &t90, rand_range_mp_us(1.5f, 3.0f) * 0.016666668f);
                t90.z = rand_range_mp_us(3.0f, 6.0f) * 0.016666668f;
                *(vu0_q *)&t80 = *(vu0_q *)&moby->pos;
                t80.v.z = gz;
                ca = colour_swap_channels(ca, 0);
                cb = colour_swap_channels(cb, 0);
                size = rand_range_mp_us(31500.002f, 52500.0f);
                life = rand_int_mp_us(90, 150);
                func_L39_005C5838((vu0_q *)&t80, (vu0_q *)&t90, ca, cb, size, life, 1, *particle_texture_table_mp_us[11], -1, 0);
            }
        } else {
            mine_blast_spawn_us(&moby->pos, vars->b51 != 0 ? D_L39_0024AEAC : 1.0f, 2.0f, 1.0f, 0, 1.4f, 0x7F, 0x30,
                              mine_blast_duration_a_us, mine_blast_duration_b_us, 0);
        }
        moby->bBC = 0;
        moby_play_sound_mp(2, 0, moby);
        if (player != 0 && player[0x1A14] != 0) {
            MineCameraViewMp *e = &mp_game_cameras_us[player[0x24C9]];
            if (dist < 8.0f) {
                e->f20 = 0.55f - dist * 0.0225f;
            } else {
                e->f20 = 0.100000024f;
            }
            (mp_game_cameras_us + player[0x24C9])->i28 = 65;
            (mp_game_cameras_us + player[0x24C9])->i2C = 0;
        }
        RemoveMobyFromIndexList((s32)moby, player_mine_lists_mp_us[*(s32 *)(player + 0x2544)]);
        func_003BD360((s32)moby);
    } else {
        blob_shadow_add(moby, 0.25f);
    }
    }
}
/* localdecomp:end func_L39_00537398 */
