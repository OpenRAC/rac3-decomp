#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00525690 (src/levels/shared/L39_00524E00.c): 60 Hz values (15 and 0x17 frames, 1/60 s steps) */
/* localdecomp:start func_L39_005251E8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005251E8;
typedef union { u8 b[16]; u32 w[4]; u16 h[8]; } MpScrambledValue;
typedef struct { V_005251E8 r[4]; } MorphAimMatrix;
typedef struct { u8 pad0[0x2F8]; u32 w2F8; } P2528_005251E8;
typedef struct { u8 pad0[0x27B]; u8 b27B; } MorphPlayerVehicle;
typedef struct MorphRayPlayer MorphRayPlayer;
typedef struct { u8 pad0[0x34]; void (*f34)(MorphRayPlayer *, s32, s32, s32, s32); } MorphRayPlayerVTable;
struct MorphRayPlayer {
    u8 pad0[0x14];
    MorphRayPlayerVTable *vt;
    u8 pad18[0x380 - 0x18];
    u8 m380[0x1078 - 0x380];
    void *p1078;
    u8 pad107C[0x122C - 0x107C];
    u8 *p122C;
    u8 pad1230[0x1250 - 0x1230];
    f32 f1250;
    u8 pad1254[0x1310 - 0x1254];
    s32 w1310;
    u8 pad1314[0x1338 - 0x1314];
    u8 m1338[4];
    u8 m133C[0x19E4 - 0x133C];
    u8 b19E4;
    u8 pad19E5[0x1A07 - 0x19E5];
    u8 b1A07;
    u8 b1A08;
    u8 pad1A09[0x1A14 - 0x1A09];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 m1A40;
    u8 b1A41;
    u8 pad1A42[0x23C0 - 0x1A42];
    u8 m23C0[0x2460 - 0x23C0];
    MorphRayPlayer *p2460;
    u8 b2464;
    u8 pad2465[0x24C9 - 0x2465];
    u8 b24C9;
    u8 pad24CA[0x2524 - 0x24CA];
    void *p2524;
    P2528_005251E8 *p2528;
    u8 pad252C[0x2530 - 0x252C];
    MorphPlayerVehicle *p2530;
    u8 pad2534[0x2544 - 0x2534];
    s32 w2544;
    s32 w2548;
    void *p254C;
};
typedef struct {
    V_005251E8 pos;
    u8 *p10;
    f32 f14;
    f32 f18;
    s16 h1C;
    s16 h1E;
    u8 pad20[0x38 - 0x20];
    f32 f38;
    u8 pad3C[0x44 - 0x3C];
    s32 w44;
    f32 f48;
    f32 f4C;
    s32 w50;
    MorphRayPlayer *g;
    u8 b58;
    s8 b59;
    u8 b5A;
    u8 pad5B;
    s32 w5C;
} MorphRayVars;
typedef struct {
    u8 pad0[0x10];
    V_005251E8 pos;
    u8 b20;
    u8 pad21[0x43 - 0x21];
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    MorphRayVars *v;
    u8 pad6C[0xC0 - 0x6C];
    V_005251E8 mC0;
    V_005251E8 mD0;
} MorphRayMoby;
typedef struct { f32 f0; s16 h4; u8 pad6[0xE - 6]; u8 bE; u8 padF[0x17 - 0xF]; u8 b17; } MorphTargetRecord;
typedef struct { u8 pad0[0x21]; s8 b21; u8 pad22[0x30 - 0x22]; f32 f30; u8 pad34[0x80 - 0x34]; } MorphWeaponRow;
typedef struct { u8 pad0[0xD0]; u8 bD0; u8 padD1[0xDC - 0xD1]; void *pDC; u8 padE0[0x80 - 0xE0 + 0x80]; } MorphSoundSlot;

extern s32 frame_count_mp_us;
__asm__(".extern D_L39_0024AB10, 4");
extern s32 morph_ray_update_frame_mp_us;
__asm__(".extern D_L39_0024AB14, 4");
extern void *morph_ray_held_moby_mp_us;
extern u8 hero_value_decode_table_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern MorphRayPlayer *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern void *coll_query_moby_list_us[];
extern MorphWeaponRow mp_weapon_table_us[];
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
extern s32 func_003883C8(void *);
extern s32 gadget_event_take(void *, s32, s32, s32);
extern s32 gadget_event_firing_active(void *, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void hero_fire_anim_start_mp(void *, s32);
extern void func_003BDA38(void *, s32, void *);
extern void func_00388E78(void *, void *);
extern void func_003888F0(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_003887A0(void *);
extern void mp_hero_target_apply(void *);
extern f32 func_003887C8(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 func_003CF790(void *, f32, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern s32 func_00388398(void *);
extern u8 *func_0037E0B8(void *);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern f32 func_003BEB48(f32, f32, f32);
extern s32 colour_pulse_step(void *, s32, s32, f32);
extern void mp_hud_morph_victim_meter_set(s32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 rand_int_mp_us(s32, s32);
extern void morphed_critter_spawn_mp(void *, void *);
extern u8 *morph_creature_spawn(u8 *, s32);
extern void morph_beam_update(void *);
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


static __inline__ MorphWeaponRow *ent_005251E8(MorphRayPlayer *g, s32 id) {
    return hero_weapon_upgraded_mp((u8 *)g, id) ? &mp_weapon_table_us[mp_weapon_table_us[id].b21] : &mp_weapon_table_us[id];
}

static __inline__ MorphRayPlayer *pl_005251E8(void *m) {
    u8 *x = (u8 *)moby_get_guber(m);
    if (x != 0 && (x[3] & 0xF) == 0) return (MorphRayPlayer *)x;
    return 0;
}

void morph_ray_update(MorphRayMoby *o) {
    MorphRayVars *v = o->v;
    MorphRayPlayer *g = v->g;
    void *target = 0;
    MorphTargetRecord *info = 0;
    MorphRayPlayer *h1;
    s32 one;
    MorphRayPlayer *h2;
    MorphRayPlayer *h3;

    morph_ray_update_frame_mp_us = frame_count_mp_us;
    morph_ray_held_moby_mp_us = o;
    if (o->b20 == 0) {
        v->f38 = 1.0f;
        mp_player_find_by_moby(o, &v->g);
        g = v->g;
        o->b20 = 1;
        v->b59 = -1;
        v->w5C = -1;
        v->b5A = 0;
        if (v->g->b1A14) mp_hud_morph_meter_set(0, 0.0f, v->g->b24C9);
    }
    if (hero_camera_option_active_mp_us(g)) {
        u8 hit;
        s32 r = pulse_color_step_us(150.0f, (f32 *)g->m1338, (s32 *)g->m133C, hit = g->f1250 >= 0.7f && mp_is_valid_target(g->p122C, g->w2548));
        if (g->b1A14) {
            reticle_marker_add(g->b24C9, o, r, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    func_003883C8(&v->h1C);
    one = 1;
    gadget_event_take(&g->m1A40, 0, one, 0);
    if ((u8)gadget_event_firing_active(&g->m1A40, 0)) {
        if (o->b43 != 2) func_003BE4F0(o, 2, 0, 0);
        if (g->b1A07 == 0) hero_fire_anim_start_mp(g, -1);
        if (v->h1E == 0) v->h1E = one;
        if (v->h1C == 0) v->h1C = 15;
        func_003BDA38(o, 0, v);
        if ((dec_005251E8(&g->b19E4) ^ 1) == 0) g->vt->f34(g, 0x1D, 1, 0, 1);
        {
        V_005251E8 dir;
        *(vu0_q *)&dir = 0;
        {
            if ((dec_005251E8(&g->b19E4) ^ 0x1D) == 0) {
                MorphAimMatrix m;
                func_00388E78(&m, g->m23C0);
                dir.z = 1.0f;
                func_003888F0(&dir, &dir, &m);
            } else if (g->b1A08 == 1) {
                func_003886E8(&dir, &o->mD0, -1.0f);
            } else {
                dir.x = 1.0f;
                func_003888C8(&dir, &dir, g->m380);
            }
        }
        v->f48 = func_00388A28(dir.x, dir.y);
        v->f4C = func_00388A28(func_003887A0(&dir), dir.z);
        if (g->b1A14 == 0) {
            mp_hero_target_apply(g);
            if (g->p1078 != 0 && mp_is_valid_target(g->p1078, g->w2548)) target = g->p1078;
        }
        {
        if (v->g->w1310 != 0 && v->g->b1A14 != 0) {
            if (v->g->p122C != 0) {
                if (g->f1250 > 0.7f && func_003887C8(v, v->g->p122C + 0x10) < 12.0f) {
                    if (mp_is_valid_target(g->p122C, g->w2548)) target = v->g->p122C;
                } else if (vec_distance_squared(v, v->g->p122C + 0x10) < 6.25f) {
                    V_005251E8 a;
                    V_005251E8 b;
                    void *p;
                    MorphRayPlayer *e;
                    s32 id;
                    s32 n, i;
                    void **pp;

                    func_003886E8(&a, &o->mD0, -1.35f);
                    vec_add_ba(&a, &a, &o->pos);
                    func_003886E8(&b, &o->mC0, -0.275f);
                    vec_add_ab(&a, &a, &b);
                    p = g->p2524;
                    id = g->w2544;
                    e = mp_player_objects_us[id];
                    id = e != 0 ? e->w2548 : -1;
                    player_moby_lists_coll_on(id);
                    n = func_003CF790(&a, 1.5f, 1, p, 0);
                    player_moby_lists_coll_off();
                    pp = coll_query_moby_list_us;
                    for (i = 0; i < n; i++) {
                        if (*pp != g->p2524 && mp_is_valid_target(*pp, g->w2548)) {
                            target = *pp;
                            break;
                        }
                        pp++;
                    }
                }
            }
        } else if (target == 0) {
            V_005251E8 tmp = v->pos;
            target = mp_aim_target_search(o, &tmp, &v->f48, &v->f4C);
        }
        }
        func_00388398(&v->w44);
        if (v->p10 != 0) {
            u8 host;
            h1 = pl_005251E8(v->p10);
            if (v->p10 == 0 || v->p10[0x20] == 0xFE || v->p10[0x20] == 0xFD
                || (h1 != 0 && ((h1->p2528 != 0 && !(h1->p2528->w2F8 & 0x4000000))
                    || (host = h1->p2530 != 0 ? (h1->p2530->b27B != 0 && (dec_005251E8(&h1->b19E4) ^ 0x31) == 0) : 0)))) {
                v->p10 = 0;
                v->w44 = 0;
            }
        }
        if (target != 0 || v->w44 != 0) {
            MorphWeaponRow *e;
            if (target != 0) {
                info = (MorphTargetRecord *)func_0037E0B8(target);
                if (target != v->p10 && v->w44 == 0) {
                    v->p10 = target;
                    v->f14 = info->h4;
                    v->f18 = info->f0;
                    v->w44 = 0x17;
                    if (v->f14 <= 1.0f) v->f18 = 0.0f;
                }
                g->p1078 = target;
            }
            {
            f32 rate = 1.2f;
            e = ent_005251E8(g, 9);
            v->f18 -= e->f30 * 0.016666668f * rate;
            }
            if (v->f18 < 0.0f) v->f18 = 0.0f;
            v->f38 = v->f18 / v->f14;
        } else {
            v->f38 = 1.0f;
        }
        {
            s32 r = colour_pulse_step(&v->w50, D_L39_0024AB30_005251E8, D_L39_0024AB34_005251E8,
                                      func_003BEB48(morph_meter_spin_speed_min_us, morph_meter_spin_speed_max_us, v->f38) * 0.017453292f * 0.016666668f);
            if (g->b1A14) mp_hud_morph_meter_set(r, v->f38, g->b24C9);
        }
        h2 = pl_005251E8(v->p10);
        if (h2 != 0 && h2->b1A14) mp_hud_morph_victim_meter_set(h2->b24C9, v->f38);
        if (v->p10 != 0 && v->f18 <= 0.0f) {
            moby_play_sound_mp(3, 0, o);
            h3 = pl_005251E8(v->p10);
            if (h3 != 0) {
                if (((h3->p2528 == 0 && h3->p254C == 0) || (h3->p2528 != 0 && (h3->p2528->w2F8 & 0x4000000))) && info != 0) {
                    u8 *q;
                    u16 bits;
                    info->b17 = 9;
                    q = &g->b1A41;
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
                    h3->p2460 = g;
                    h3->b2464 = (bits >> 9) & 1;
                    if (info->bE == 1) {
                        if (rand_int_mp_us(1, 2) == 1) info->bE = 4;
                        else info->bE = 2;
                    }
                }
            } else {
                s32 ok = 1;
                if (info != 0 && info->bE == 2) ok = 0;
                if (ok) {
                    if (rand_int_mp_us(1, 2) == 1) morphed_critter_spawn_mp(v->p10, g);
                    else morph_creature_spawn(v->p10, (s32)g);
                }
                v->p10 = 0;
            }
        }
        morph_beam_update(o);
        if (sound_slot_is_playing_mp(o, v->w5C) == 0) v->w5C = moby_play_sound_mp(1, 4, o);
        }
    } else {
        v->b58 = one;
        v->p10 = 0;
        v->h1E = 0;
        v->w44 = 0;
        if (v->w5C >= 0) {
            s32 id = v->w5C;
            if (id != -1 && ((MorphSoundSlot *)(mp_sound_state_us + (id << 7)))->pDC == o && ((MorphSoundSlot *)(mp_sound_state_us + (id << 7)))->bD0 != 0) {
                sound_stop_mp(id);
            }
            v->w5C = -1;
        }
        if (o->b60 & 2) moby_anim_blend_flags((u8 *)o, 1, 0, 1, 0);
        hero_fire_anim_stop_mp(g);
        if (g->b1A14) {
            f32 t = func_003BEB48(morph_meter_spin_speed_min_us, morph_meter_spin_speed_max_us, v->f38) * 0.017453292f * 0.016666668f;
            s32 r = colour_pulse_step(&v->w50, D_L39_0024AB30_005251E8, D_L39_0024AB34_005251E8, t);
            mp_hud_morph_meter_set(r, 1.0f, g->b24C9);
        }
    }
}
/* localdecomp:end func_L39_005251E8 */
