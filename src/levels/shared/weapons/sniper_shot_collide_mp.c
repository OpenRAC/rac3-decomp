#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/weapons/sniper_shot_collide_mp.h"

/* localdecomp:start func_L39_00550D48 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0xE];
    f32 f30;
    u8 pad34[0x4C];
} MpWeaponRow;

typedef struct {
    u8 pad0[0x18];
    u8 *f18;
    u8 pad1C[4];
    vu0_v4 v20;
} CollResult;

typedef struct {
    vu0_q v0;
    void *p10;
    s32 i14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} __attribute__((aligned(16))) A_00550D48;

extern MpWeaponRow mp_weapon_table_00550D48[];
extern CollResult coll_result_00550D48;
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void player_moby_lists_coll_on(void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 moby_damageable(char *);
extern u8 *moby_get_guber(void *);
extern void sniper_shot_send_hit_mp(u8 *, u8 *);
extern void damage_queue_add(void *, u8 *, s32, void *, void *, f32);
extern void sniper_shot_impact_mp(u8 *, void *);
extern void player_moby_lists_coll_off(void);
extern void moby_play_sound_mp(s32, s32, void *);

/* Returns the guber of a moby only when its type nibble is 0, which marks a player; else 0. */
static __inline__ u8 *live_00550D48(void *moby) {
    u8 *guber = moby_get_guber(moby);
    u8 *result = 0;

    if (guber != 0) {
        result = (guber[3] & 0xF) ? 0 : guber;
    }
    return result;
}

/* Collides the shot's step from its previous position to its current one. On a hit (or on
   passing the end point) it moves the shot near the impact, reports the hit, queues damage for a
   remote hero's untargeted shot, spawns the impact effects, plays sound 0 unless a player was
   hit, and returns 1; otherwise returns 0. */
s32 sniper_shot_collide_mp(u8 *moby, u8 *previous_pos) {
    u8 *shot = *(u8 **)(moby + 0x68);
    A_00550D48 damage;
    vu0_v4 pos;
    vu0_v4 back_step;
    vu0_v4 impact_pos;
    MpWeaponRow *weapon;
    s32 hit;
    s32 hit_player;

    damage.i14 = 0x10001;
    damage.p10 = moby;
    if (hero_weapon_upgraded_mp(*(void **)(shot + 0x3C), 3)) {
        MpWeaponRow *t = mp_weapon_table_00550D48;
        weapon = t + t[3].b21;
    } else {
        weapon = mp_weapon_table_00550D48;
        weapon += 3;
    }
    damage.f1C = weapon->f30;
    damage.i20 = 1;
    damage.v0 = *(vu0_q *)shot;
    vec_set_length(&damage, &damage, 1.0f);
    damage.b18 = 1;
    damage.b19 = 1;
    damage.h1A = *(u16 *)(moby + 0xAA);
    *(f32 *)((u8 *)&damage + 0xC) = 5627.9248f;
    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    player_moby_lists_coll_on(*(void **)(*(u8 **)(shot + 0x3C) + 0x2548));
    hit = coll_line(previous_pos, &pos, 0, *(void **)(*(u8 **)(shot + 0x3C) + 0x2524), shot[0x39] ? &damage : 0);
    if (hit == 0) {
        if (*(s16 *)(shot + 0x40) != 0) {
            if (*(f32 *)(shot + 0x50) < vec_distance_squared(shot + 0x10, &pos)) {
                *(vu0_q *)&coll_result_00550D48.v20 = *(vu0_q *)(shot + 0x20);
                coll_result_00550D48.f18 = 0;
                hit = 1;
            }
        }
        if (hit == 0) {
            goto fail;
        }
    }
    if (coll_result_00550D48.f18 != 0 && coll_result_00550D48.f18 != *(u8 **)(shot + 0x4C) &&
        (*(u8 **)(shot + 0x3C))[0x1A14] == 0 && moby_damageable((char *)coll_result_00550D48.f18) == 0) {
        if (*(u8 **)(shot + 0x4C) != 0) {
            goto fail;
        }
        if (live_00550D48(coll_result_00550D48.f18) != 0) {
            goto fail;
        }
    }
    vec_sub_ba(&back_step, previous_pos, &pos);
    vec_set_length(&back_step, &back_step, 0.25f);
    vec_add_ab(&impact_pos, &back_step, &coll_result_00550D48.v20);
    vec_set_length(&back_step, &back_step, -0.5f);
    vec_add_ba(moby + 0x10, &back_step, &coll_result_00550D48.v20);
    hit_player = live_00550D48(coll_result_00550D48.f18) != 0;
    if (*(u8 **)(shot + 0x3C) != 0 && (*(u8 **)(shot + 0x3C))[0x1A14] != 0 && shot[0x39] != 0 && shot[0x3B] == 0) {
        sniper_shot_send_hit_mp(moby, coll_result_00550D48.f18);
    }
    if (*(u8 **)(shot + 0x4C) == 0 && (*(u8 **)(shot + 0x3C))[0x1A14] == 0) {
        CollResult *collision = &coll_result_00550D48;

        if (collision->f18 != 0) {
            MpWeaponRow *entry;

            if (hero_weapon_upgraded_mp(*(void **)(shot + 0x3C), 3)) {
                MpWeaponRow *t = mp_weapon_table_00550D48;
                entry = t + t[3].b21;
            } else {
                entry = mp_weapon_table_00550D48;
                entry += 3;
            }
            damage_queue_add(collision->f18, moby, 0x10001, &coll_result_00550D48.v20, &damage, entry->f30);
        }
    }
    sniper_shot_impact_mp(moby, &impact_pos);
    player_moby_lists_coll_off();
    if (!hit_player) {
        moby_play_sound_mp(0, 0, moby);
    }
    return 1;
fail:
    player_moby_lists_coll_off();
    return 0;
}
/* localdecomp:end func_L39_00550D48 */

/* localdecomp:start func_L39_005510B0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x12];
    f32 f34;
    u8 pad38[0x48];
} S_005510B0;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} G_005510B0;

typedef struct {
    vu0_q v0;
    void *p10;
    s32 i14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} __attribute__((aligned(16))) A_005510B0;

typedef struct {
    vu0_q a;
    vu0_v4 b;
} __attribute__((aligned(16))) L_005510B0;

extern S_005510B0 mp_weapon_table[];
extern G_005510B0 coll_result;
extern u8 hero_weapon_bits_decode_table[];
extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern s32 ball_damage(void *, s32, void *, void *, f32);

/* Fills the segment with the impact point as its first end and the shot's position as its
   second. */
static __inline__ void init_005510B0(L_005510B0 *segment, vu0_v4 *shot_pos, vu0_q *impact_pos) {
    vu0_q *b = (vu0_q *)&segment->b;
    vu0_q t = *(vu0_q *)shot_pos;
    vu0_q u = *impact_pos;
    *b = t;
    segment->a = u;
}

/* Returns the weapon's bit of the hero's scrambled weapon-upgrade word at +0x1A41. */
static __inline__ s32 chk_005510B0(u8 *ratchet, s32 weapon_id) {
    u32 buf[2];
    u8 *p;
    u8 *dst;
    u32 n, m, base, t, a, b, q;
    s32 i;
    u16 x;

    p = ratchet + 0x1A41;
    if (ratchet[0x1A41] == 0) {
        x = 0;
    } else {
        n = ratchet[0x1A41];
        m = n + 1;
        base = ((u32)p - n) & 7;
        dst = (u8 *)buf;
        i = 0;
        do {
            t = (base + i) & 7;
            i += 3;
            *dst++ = hero_weapon_bits_decode_table[t * 209 + m];
        } while (i < 24);
        a = buf[0] ^ (u32)p;
        b = buf[1] ^ a;
        buf[0] = a;
        q = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        buf[1] = q;
        x = *(u16 *)(buf + 1);
    }
    return ((s16)x >> weapon_id) & 1;
}

/* Impact of the shot: if the spot is in view (or the shot's mode is 1) it spawns an explosion
   and two glare particles thrown towards the camera. It also does splash damage with radius 2
   when the weapon is upgraded, or when the shot had a target other than what it hit. */
void sniper_shot_impact_mp(u8 *moby, void *impact_pos) {
    L_005510B0 segment;
    u8 *shot;
    S_005510B0 *weapon;
    s32 i;
    s32 target;

    init_005510B0(&segment, (vu0_v4 *)(moby + 0x10), (vu0_q *)impact_pos);
    shot = *(u8 **)(moby + 0x68);
    segment.b.w = 1.5f;
    if (sphere_in_view_mp(&segment.b, 0, 96.0f) >= 0 || shot[0x38] == 1) {
        vu0_v4 to_camera;

        explosion_spawn(&segment, 0, 0xC, 4, 5, 5, 0, 0, 0.13f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF20FF, 0xFF8F00,
                          0xFF6430, 0x7FFFA0FF, 0x28FF00FF, 0xFF6430, 0);

        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(*(u8 **)(shot + 0x3C) + 0x23A0)));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(to_camera) : "j"(qr));
            vec_set_length(&to_camera, &to_camera, rand_range_mp(0.1f, 0.2f));
            for (i = 0; i < 2; i++) {
                to_camera.x += rand_range_mp(-0.05f, 0.05f);
                to_camera.y += rand_range_mp(-0.05f, 0.05f);
                to_camera.z += rand_range_mp(-0.05f, 0.05f);
                particle_spawn_glare(&segment, &to_camera, (rand_int_mp(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
            }
        }
    }
    target = *(s32 *)(shot + 0x4C);
    if ((target == 0 || target == coll_result.f18) && !chk_005510B0(*(u8 **)(shot + 0x3C), 3)) {
        return;
    }
    {
    A_005510B0 damage;
    damage.p10 = moby;
    damage.i14 = 0x1010001;
    if (hero_weapon_upgraded_mp(*(void **)(shot + 0x3C), 3)) {
        S_005510B0 *table = mp_weapon_table;
        weapon = table + table[3].b21;
    } else {
        weapon = mp_weapon_table;
        weapon += 3;
    }
    damage.f1C = weapon->f34;
    damage.i20 = 1;
    damage.v0 = *(vu0_q *)shot;
    vec_set_length(&damage, &damage, 1.0f);
    damage.b18 = 3;
    *(f32 *)((u8 *)&damage + 0xC) = 5627.9248f;
    damage.b19 = 2;
    damage.h1A = *(u16 *)(moby + 0xAA);
    ball_damage(&segment, 1, *(void **)(*(u8 **)(shot + 0x3C) + 0x2524), &damage, 2.0f);
    }
}
/* localdecomp:end func_L39_005510B0 */

/* localdecomp:start func_L39_005514A0 */
#include "vu0.h"

typedef struct { f32 x, y, z; } ShotVec3;
typedef struct {
    s16 h0;
    u8 b2;
    u8 b3;
    s32 w4;
    u32 w8;
    ShotVec3 c;
    ShotVec3 a;
} SniperShotMessage;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x128 - 8];
    s32 f128;
    u8 pad12C[0x170 - 0x12C];
    s32 f170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} MpNetworkState;
extern MpNetworkState mp_network_state;
extern s32 mp_app_channel_14;
extern s32 moby_guber_uid(void *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Copies x, y and z from src to dst. */
static __inline__ void v3copy_005514A0(ShotVec3 *dst, ShotVec3 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Sends the shot's result to the other consoles: the shooter's player index, the time, the UID
   of the moby hit (or none) with the offset from it (else the shot position), and the start
   point. Marks the shot as reported. */
void sniper_shot_send_hit_mp(u8 *moby, u8 *hit_moby) {
    SniperShotMessage msg;
    vu0_v4 offset;
    u8 *shot;
    u8 *ratchet;
    u8 header;

    shot = *(u8 **)(moby + 0x68);
    ratchet = *(u8 **)(shot + 0x3C);
    msg.w4 = mp_network_state.f128;
    msg.h0 = 3;
    msg.b3 = 8;
    header = ratchet[0x2544] | 0x40;
    msg.b2 = header;
    if (shot[0x38] == 1) {
        msg.b2 = header | 0x80;
    }
    msg.w8 = moby_guber_uid(hit_moby);
    if (msg.w8 != 0xFFFFFFFF && hit_moby != 0) {
        vec_sub_ab(&offset, moby + 0x10, hit_moby + 0x10);
        v3copy_005514A0(&msg.a, (ShotVec3 *)&offset);
    } else {
        v3copy_005514A0(&msg.a, (ShotVec3 *)(moby + 0x10));
    }
    v3copy_005514A0(&msg.c, (ShotVec3 *)(shot + 0x10));
    if (mp_network_state.f170 == 0) {
        dme_send_app(mp_network_state.b7D4 | 0x80, mp_network_state.f4, -1, mp_app_channel_14, 0x24, &msg);
    }
    shot[0x3B] = 1;
}
/* localdecomp:end func_L39_005514A0 */
