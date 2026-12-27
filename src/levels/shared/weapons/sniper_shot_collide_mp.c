#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/weapons/sniper_shot_collide_mp.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/vector.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/globals_network.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00550D48 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x18];
    u8 *unk_18;
    u8 pad1C[4];
    vu0_v4 unk_20;
} CollResult;


extern struct MpWeaponTable mp_weapon_table_00550D48[];
extern CollResult coll_result_00550D48;
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void player_moby_lists_coll_on(void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 moby_damageable(char *);
extern u8 *moby_get_guber(void *);
extern void sniper_shot_send_hit_mp(struct Moby *, u8 *);
extern void damage_queue_add(void *, struct Moby *, s32, void *, void *, f32);
extern void sniper_shot_impact_mp(struct Moby *, void *);
extern void player_moby_lists_coll_off(void);
extern void moby_play_sound_mp(s32, s32, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} SniperShotCollideMpDamage;


/* Returns the guber of a moby only when its type nibble is 0, which marks a player; else 0. */
static __inline__ u8 *live_00550D48(struct Moby *moby) {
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
s32 sniper_shot_collide_mp(struct Moby *moby, u8 *previous_pos) {
    struct SniperVars *shot = moby->pvar;
    Coll damage;
    vu0_v4 pos;
    vu0_v4 back_step;
    vu0_v4 impact_pos;
    struct MpWeaponTable *weapon;
    s32 hit;
    s32 hit_player;

    damage.unk_14 = 0x10001;
    damage.moby = moby;
    if (hero_weapon_upgraded_mp(shot->ratchet, 3)) {
        struct MpWeaponTable *t = mp_weapon_table_00550D48;
        weapon = t + t[3].mp_weapon_index2;
    } else {
        weapon = mp_weapon_table_00550D48;
        weapon += 3;
    }
    damage.damage = weapon->damage;
    damage.unk_20 = 1;
    damage.unk_00 = *(vu0_q *)&shot->unk_00;
    vec_set_length(&damage, &damage, 1.0f);
    damage.unk_18 = 1;
    damage.unk_19 = 1;
    damage.oclass = moby->oclass;
    ((SniperShotCollideMpDamage *)(&damage))->unk_0C = 5627.9248f;
    pos = moby->position;
    player_moby_lists_coll_on((void *)((struct MpHero *)shot->ratchet)->team);
    hit = coll_line(previous_pos, &pos, 0, ((struct MpHero *)shot->ratchet)->body_moby, shot->unk_39 ? &damage : 0);
    if (hit == 0) {
        if (shot->unk_40 != 0) {
            if (shot->unk_50 < vec_distance_squared(&shot->unk_10, &pos)) {
                *(vu0_q *)&coll_result_00550D48.unk_20 = *(vu0_q *)&shot->unk_20;
                coll_result_00550D48.unk_18 = 0;
                hit = 1;
            }
        }
        if (hit == 0) {
            goto fail;
        }
    }
    if (coll_result_00550D48.unk_18 != 0 && coll_result_00550D48.unk_18 != shot->target &&
        ((struct MpHero *) shot->ratchet)->is_local == 0 && moby_damageable(coll_result_00550D48.unk_18) == 0) {
        if ((void *)shot->target != 0) {
            goto fail;
        }
        if (live_00550D48(coll_result_00550D48.unk_18) != 0) {
            goto fail;
        }
    }
    vec_sub_ba(&back_step, previous_pos, &pos);
    vec_set_length(&back_step, &back_step, 0.25f);
    vec_add_ab(&impact_pos, &back_step, &coll_result_00550D48.unk_20);
    vec_set_length(&back_step, &back_step, -0.5f);
    vec_add_ba(&moby->position, &back_step, &coll_result_00550D48.unk_20);
    hit_player = live_00550D48(coll_result_00550D48.unk_18) != 0;
    if ((u8 *)(void *)shot->ratchet != 0 && ((struct MpHero *) shot->ratchet)->is_local != 0 && shot->unk_39 != 0 && shot->unk_3B == 0) {
        sniper_shot_send_hit_mp(moby, coll_result_00550D48.unk_18);
    }
    if ((u8 *)(void *)shot->target == 0 && ((struct MpHero *) shot->ratchet)->is_local == 0) {
        CollResult *collision = &coll_result_00550D48;

        if (collision->unk_18 != 0) {
            struct MpWeaponTable *entry;

            if (hero_weapon_upgraded_mp(shot->ratchet, 3)) {
                struct MpWeaponTable *t = mp_weapon_table_00550D48;
                entry = t + t[3].mp_weapon_index2;
            } else {
                entry = mp_weapon_table_00550D48;
                entry += 3;
            }
            damage_queue_add(collision->unk_18, moby, 0x10001, &coll_result_00550D48.unk_20, &damage, entry->damage);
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


extern struct MpWeaponTable mp_weapon_table[];
extern struct CollResult coll_result;
extern u8 hero_weapon_bits_decode_table[];
extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern void particle_spawn_glare(void *, void *, s32, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);

/* Fills the segment with the impact point as its first end and the shot's position as its
   second. */
static __inline__ void init_005510B0(SniperShotImpactView *segment, vu0_v4 *shot_pos, vu0_q *impact_pos) {
    vu0_q *b = (vu0_q *)&segment->b;
    vu0_q t = *(vu0_q *)shot_pos;
    vu0_q u = *impact_pos;
    *b = t;
    segment->a = u;
}

/* Returns the weapon's bit of the hero's scrambled weapon-upgrade word. */
static __inline__ s32 chk_005510B0(struct MpHero *ratchet, s32 weapon_id) {
    u32 buf[2];
    u8 *p;
    u8 *dst;
    u32 n, m, base, t, a, b, q;
    s32 i;
    u16 x;

    p = &ratchet->unk_1A41;
    if (ratchet->unk_1A41 == 0) {
        x = 0;
    } else {
        n = ratchet->unk_1A41;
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
        x = *(u16 *)&buf[1];
    }
    return ((s16)x >> weapon_id) & 1;
}

/* Impact of the shot: if the spot is in view (or the shot's mode is 1) it spawns an explosion
   and two glare particles thrown towards the camera. It also does splash damage with radius 2
   when the weapon is upgraded, or when the shot had a target other than what it hit. */
void sniper_shot_impact_mp(struct Moby *moby, void *impact_pos) {
    SniperShotImpactView segment;
    struct SniperVars *shot;
    struct MpWeaponTable *weapon;
    s32 i;
    s32 target;

    init_005510B0(&segment, &moby->position, (vu0_q *)impact_pos);
    shot = moby->pvar;
    segment.b.w = 1.5f;
    if (sphere_in_view_mp(&segment.b, 0, 96.0f) >= 0 || shot->unk_38 == 1) {
        vu0_v4 to_camera;

        explosion_spawn(&segment, 0, 0xC, 4, 5, 5, 0, 0, 0.13f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF20FF, 0xFF8F00,
                          0xFF6430, 0x7FFFA0FF, 0x28FF00FF, 0xFF6430, 0);

        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(moby->position));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(((struct MpHero *)shot->ratchet)->camera_pos));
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
    target = (s32)(void *)shot->target;
    if ((target == 0 || target == (s32)coll_result.moby) && !chk_005510B0(shot->ratchet, 3)) {
        return;
    }
    {
    Coll damage;
    damage.moby = moby;
    damage.unk_14 = 0x1010001;
    if (hero_weapon_upgraded_mp(shot->ratchet, 3)) {
        struct MpWeaponTable *table = mp_weapon_table;
        weapon = table + table[3].mp_weapon_index2;
    } else {
        weapon = mp_weapon_table;
        weapon += 3;
    }
    damage.damage = weapon->damage2;
    damage.unk_20 = 1;
    damage.unk_00 = *(vu0_q *)&shot->unk_00;
    vec_set_length(&damage, &damage, 1.0f);
    damage.unk_18 = 3;
    ((SniperShotCollideMpDamage *)(&damage))->unk_0C = 5627.9248f;
    damage.unk_19 = 2;
    damage.oclass = (u16)moby->oclass;
    ball_damage(&segment, 1, ((struct MpHero *)shot->ratchet)->body_moby, &damage, 2.0f);
    }
}
/* localdecomp:end func_L39_005510B0 */

/* localdecomp:start func_L39_005514A0 */
#include "vu0.h"

typedef struct {
    s16 unk_00;
    u8 header;
    u8 unk_03;
    s32 time;
    u32 unk_08;
    Vec3f c;
    Vec3f a;
} SniperShotMessage;
extern struct MpNetworkState mp_network_state;
extern s32 mp_app_channel_14;
extern s32 moby_guber_uid(void *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Copies x, y and z from src to dst. */
static __inline__ void v3copy_005514A0(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Sends the shot's result to the other consoles: the shooter's player index, the time, the UID
   of the moby hit (or none) with the offset from it (else the shot position), and the start
   point. Marks the shot as reported. */
void sniper_shot_send_hit_mp(struct Moby *moby, u8 *hit_moby) {
    SniperShotMessage msg;
    vu0_v4 offset;
    struct SniperVars *shot;
    struct MpHero *ratchet;
    u8 header;

    shot = moby->pvar;
    ratchet = shot->ratchet;
    msg.time = mp_network_state.time;
    msg.unk_00 = 3;
    msg.unk_03 = 8;
    header = (u8)ratchet->player_index | 0x40;
    msg.header = header;
    if (shot->unk_38 == 1) {
        msg.header = header | 0x80;
    }
    msg.unk_08 = moby_guber_uid(hit_moby);
    if (msg.unk_08 != 0xFFFFFFFF && hit_moby != 0) {
        vec_sub_ab(&offset, &moby->position, hit_moby + 0x10);
        v3copy_005514A0(&msg.a, (Vec3f *)&offset);
    } else {
        v3copy_005514A0(&msg.a, &moby->position);
    }
    v3copy_005514A0(&msg.c, &shot->unk_10);
    if (mp_network_state.offline == 0) {
        dme_send_app(mp_network_state.reliable | 0x80, mp_network_state.connection, -1, mp_app_channel_14, 0x24, &msg);
    }
    shot->unk_3B = 1;
}
/* localdecomp:end func_L39_005514A0 */
