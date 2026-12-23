#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00620638 */
typedef int u128_00620638 __attribute__((mode(TI)));

typedef struct {
    u128_00620638 q[1];
} V4_00620638;

typedef struct {
    u8 pad0[0x34];
    s32 (*fn34)(void *, s32, s32, s32, s32);
} HeroMorphVtable;

typedef struct {
    u8 pad0[0x68];
    u8 *p68;
} HeroMorphEffectMoby;

typedef struct {
    u8 pad0[0x27B];
    u8 b27B;
} HeroMorphStatus;

typedef struct {
    u8 pad0[0x14];
    HeroMorphVtable *p14;
    u8 pad18[0xA0 - 0x18];
    V4_00620638 vA0;
    s32 wB0;
    s32 wB4;
    u8 padB8[0x19E4 - 0xB8];
    u8 b19E4;
    u8 b19E5;
    u8 b19E6;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 b1A06;
    u8 pad1A07[0x1A0A - 0x1A07];
    u8 b1A0A;
    u8 pad1A0B[0x1A14 - 0x1A0B];
    u8 b1A14;
    u8 pad1A15[0x2450 - 0x1A15];
    s32 w2450;
    u8 pad2454[0x2458 - 0x2454];
    HeroMorphEffectMoby *p2458;
    u8 pad245C[0x24C9 - 0x245C];
    u8 b24C9;
    u8 pad24CA[0x2524 - 0x24CA];
    void *p2524;
    u8 pad2528[0x2530 - 0x2528];
    HeroMorphStatus *p2530;
    u8 pad2534[0x2544 - 0x2534];
    s32 w2544;
} HeroMorphView;

typedef struct {
    u32 w0;
    u32 w4;
} HeroMorphEventWords;

typedef union {
    u8 b[8];
    u32 w[2];
} Buf_00620638;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 pad4[4];
    u32 w8;
} HeroMorphKillMessage;

extern u8 hero_value_decode_table[];
typedef struct {
    u16 a;
    u16 b;
} MpWeaponKillCount;

typedef struct {
    u8 pad0[0x78];
    MpWeaponKillCount t[8][9];
} MpMorphScoreTable;

extern MpMorphScoreTable mp_score_table;
extern HeroMorphView *mp_player_objects[] __attribute__((section(".sdata")));
extern u8 *moby_damage_record(void *);
extern void guber_event_read(void *, void *, s32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern void hero_drop_weapons_mp(void *);
extern void hero_clear_weapons_mp(void *);
extern void camera_reset_follow_mp(s32, s32);
extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern void *mp_morph_creature_spawn(void *, void *, s32);
extern void *morphed_player_spawn_mp(void *, void *, s32);
extern s32 mp_source_to_stat_slot(s32);
extern void hero_count_weapon_kill_mp(void *, void *);

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 Dec_00620638(u8 *slot) {
    Buf_00620638 raw;
    u32 a;
    u32 b;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
    }
    a = raw.w[0] ^ (u32)slot;
    b = raw.w[1] ^ a;
    raw.w[0] = a;
    raw.w[1] = b;
    return b;
}

/* Handles a received hero event. Types 5 and 7 (probably the Morph-o-Ray) put a living hero into
   state 0x31 with a timed effect moby and count the death and the attacker's kill in the weapon
   statistics; types 6 and 8 end the effect with a result code. */
void hero_morph_event_mp(HeroMorphView *ratchet, HeroMorphEventWords *event) {
    u8 attacker, delay_secs, result_a, result_b, result_c, result_d;
    u8 blocked;
    u8 *anim_block;
    s32 end_time;
    s32 weapon_slot;

    switch (event->w0 & 0xF) {
    case 5:
    case 7:
        if ((Dec_00620638(&ratchet->b19E6) ^ 0x14) == 0
            || (blocked = ratchet->p2530 != 0 ? (ratchet->p2530->b27B != 0 && (Dec_00620638(&ratchet->b19E4) ^ 0x31) == 0) : 0)) {
            return;
        }
        guber_event_read(event, &attacker, 1);
        guber_event_read(event, &delay_secs, 1);
        anim_block = moby_damage_record(ratchet->p2524);
        anim_block[0xE] = 3;
        if (ratchet->b1A14 != 0) {
            V4_00620638 saved_position = ratchet->vA0;
            hero_raise_along_up(ratchet, &ratchet->vA0, &ratchet->vA0, 0.7f);
            hero_drop_weapons_mp(ratchet);
            ratchet->vA0 = saved_position;
        }
        hero_clear_weapons_mp(ratchet);
        ratchet->p14->fn34(ratchet, 0x31, 1, 0, 1);
        ratchet->p2530->b27B = 1;
        ratchet->b1A06 = 0;
        ratchet->w2450 = 0;
        if (ratchet->b1A14 != 0) {
            camera_reset_follow_mp(ratchet->b24C9, 1);
        }
        ratchet->b1A0A = 1;
        end_time = event->w4 + (event->w0 >> 13) + delay_secs * 1000;
        ratchet->wB0 = 0;
        ratchet->wB4 = 0;
        if ((event->w0 & 0xF) == 5) {
            if (mp_profile_flag_test(ratchet, 0x18) == 0) {
                help_show_mp(ratchet, 0x18);
            }
            ratchet->p2458 = mp_morph_creature_spawn(ratchet->p2524, ratchet, end_time);
        } else {
            if (mp_profile_flag_test(ratchet, 0x17) == 0) {
                help_show_mp(ratchet, 0x17);
            }
            ratchet->p2458 = morphed_player_spawn_mp(ratchet->p2524, ratchet, end_time);
        }
        anim_block = moby_damage_record(ratchet->p2524);
        if (anim_block != 0) {
            anim_block[0xE] = 3;
        }
        weapon_slot = mp_source_to_stat_slot(9);
        mp_score_table.t[ratchet->w2544][weapon_slot].b++;
        if (attacker != 0xFF) {
            HeroMorphView *attacker_hero;
            mp_score_table.t[attacker][weapon_slot].a++;
            attacker_hero = mp_player_objects[attacker];
            if (attacker_hero != 0 && attacker_hero->b1A14 != 0) {
                HeroMorphKillMessage message;
                message.b1 = 0x39;
                message.b2 = ratchet->w2544;
                message.w8 = *(u32 *)attacker_hero;
                message.b0 = attacker_hero->w2544;
                message.b3 = 9;
                hero_count_weapon_kill_mp(attacker_hero, &message);
            }
        }
        break;
    case 6:
        guber_event_read(event, &result_a, 1);
        guber_event_read(event, &result_b, 1);
        anim_block = moby_damage_record(ratchet->p2524);
        if (anim_block != 0) {
            anim_block[0xE] = 1;
        }
        if (ratchet->p2458 != 0) {
            u8 *q = ratchet->p2458->p68;
            if (result_a) {
                *(s32 *)(q + 0x84) = 2;
            } else if (result_b) {
                *(s32 *)(q + 0x84) = 3;
            } else {
                *(s32 *)(q + 0x84) = 1;
            }
        }
        ratchet->p2458 = 0;
        break;
    case 8:
        guber_event_read(event, &result_c, 1);
        guber_event_read(event, &result_d, 1);
        anim_block = moby_damage_record(ratchet->p2524);
        if (anim_block != 0) {
            anim_block[0xE] = 1;
        }
        if (ratchet->p2458 != 0) {
            u8 *q = ratchet->p2458->p68;
            if (result_c) {
                *(s32 *)(q + 0x84) = 2;
            } else if (result_d) {
                *(s32 *)(q + 0x84) = 3;
            } else {
                *(s32 *)(q + 0x84) = 1;
            }
        }
        ratchet->p2458 = 0;
        break;
    }
}
/* localdecomp:end func_L39_00620638 */
