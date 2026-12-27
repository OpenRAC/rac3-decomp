#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00620638 */

typedef struct {
    vu0_q q[1];
} V4_00620638;

typedef struct {
    u8 pad0[0x34];
    s32 (*fn34)(void *, s32, s32, s32, s32);
} HeroMorphVtable;


/* The creature that a player was turned into. */
struct MorphedPlayerGuber {
    /* 0x000 */ u8 unk_00[0x27B];
    /* 0x27B */ u8 ended; /* the turn back has begun */
};

typedef struct {
    u8 pad0[0x14];
    HeroMorphVtable *vtable;
    u8 pad18[0xA0 - 0x18];
    V4_00620638 unk_A0;
    s32 unk_B0;
    s32 unk_B4;
    u8 padB8[0x19E4 - 0xB8];
    u8 state;
    u8 unk_19E5;
    u8 unk_19E6;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 gravity_mode;
    u8 pad1A07[0x1A0A - 0x1A07];
    u8 can_look;
    u8 pad1A0B[0x1A14 - 0x1A0B];
    u8 is_local;
    u8 pad1A15[0x2450 - 0x1A15];
    s32 camera_request;
    u8 pad2454[0x2458 - 0x2454];
    struct Moby *unk_2458;
    u8 pad245C[0x24C9 - 0x245C];
    u8 local_player;
    u8 pad24CA[0x2524 - 0x24CA];
    void *body_moby;
    u8 pad2528[0x2530 - 0x2528];
    struct MorphedPlayerGuber *own_camera;
    u8 pad2534[0x2544 - 0x2534];
    s32 player_index;
} HeroMorphView;

typedef struct {
    u32 unk_00;
    u32 unk_04;
} HeroMorphEventWords;


typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 pad4[4];
    u32 unk_08;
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
extern struct DamageRecord *moby_damage_record(void *);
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ s32 unk_84;
} HeroMorphEventMpData;


/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 Dec_00620638(u8 *slot) {
    MineLauncherUpdateView raw;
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
    struct DamageRecord *anim_block;
    s32 end_time;
    s32 weapon_slot;

    switch (event->unk_00 & 0xF) {
    case 5:
    case 7:
        if ((Dec_00620638(&ratchet->unk_19E6) ^ 0x14) == 0
            || (blocked = ratchet->own_camera != 0 ? (ratchet->own_camera->ended != 0 && (Dec_00620638(&ratchet->state) ^ 0x31) == 0) : 0)) {
            return;
        }
        guber_event_read(event, &attacker, 1);
        guber_event_read(event, &delay_secs, 1);
        anim_block = moby_damage_record(ratchet->body_moby);
        anim_block->life_state = 3;
        if (ratchet->is_local != 0) {
            V4_00620638 saved_position = ratchet->unk_A0;
            hero_raise_along_up(ratchet, &ratchet->unk_A0, &ratchet->unk_A0, 0.7f);
            hero_drop_weapons_mp(ratchet);
            ratchet->unk_A0 = saved_position;
        }
        hero_clear_weapons_mp(ratchet);
        ratchet->vtable->fn34(ratchet, 0x31, 1, 0, 1);
        ratchet->own_camera->ended = 1;
        ratchet->gravity_mode = 0;
        ratchet->camera_request = 0;
        if (ratchet->is_local != 0) {
            camera_reset_follow_mp(ratchet->local_player, 1);
        }
        ratchet->can_look = 1;
        end_time = event->unk_04 + (event->unk_00 >> 13) + delay_secs * 1000;
        ratchet->unk_B0 = 0;
        ratchet->unk_B4 = 0;
        if ((event->unk_00 & 0xF) == 5) {
            if (mp_profile_flag_test(ratchet, 0x18) == 0) {
                help_show_mp(ratchet, 0x18);
            }
            ratchet->unk_2458 = mp_morph_creature_spawn(ratchet->body_moby, ratchet, end_time);
        } else {
            if (mp_profile_flag_test(ratchet, 0x17) == 0) {
                help_show_mp(ratchet, 0x17);
            }
            ratchet->unk_2458 = morphed_player_spawn_mp(ratchet->body_moby, ratchet, end_time);
        }
        anim_block = moby_damage_record(ratchet->body_moby);
        if (anim_block != 0) {
            anim_block->life_state = 3;
        }
        weapon_slot = mp_source_to_stat_slot(9);
        mp_score_table.t[ratchet->player_index][weapon_slot].b++;
        if (attacker != 0xFF) {
            HeroMorphView *attacker_hero;
            mp_score_table.t[attacker][weapon_slot].a++;
            attacker_hero = mp_player_objects[attacker];
            if (attacker_hero != 0 && attacker_hero->is_local != 0) {
                HeroMorphKillMessage message;
                message.unk_01 = 0x39;
                message.unk_02 = ratchet->player_index;
                message.unk_08 = *(u32 *)attacker_hero;
                message.unk_00 = attacker_hero->player_index;
                message.unk_03 = 9;
                hero_count_weapon_kill_mp(attacker_hero, &message);
            }
        }
        break;
    case 6:
        guber_event_read(event, &result_a, 1);
        guber_event_read(event, &result_b, 1);
        anim_block = moby_damage_record(ratchet->body_moby);
        if (anim_block != 0) {
            anim_block->life_state = 1;
        }
        if (ratchet->unk_2458 != 0) {
            u8 *q = *(u8 **)&ratchet->unk_2458->pvar;
            if (result_a) {
                ((HeroMorphEventMpData *)q)->unk_84 = 2;
            } else if (result_b) {
                ((HeroMorphEventMpData *)q)->unk_84 = 3;
            } else {
                ((HeroMorphEventMpData *)q)->unk_84 = 1;
            }
        }
        ratchet->unk_2458 = 0;
        break;
    case 8:
        guber_event_read(event, &result_c, 1);
        guber_event_read(event, &result_d, 1);
        anim_block = moby_damage_record(ratchet->body_moby);
        if (anim_block != 0) {
            anim_block->life_state = 1;
        }
        if (ratchet->unk_2458 != 0) {
            u8 *q = *(u8 **)&ratchet->unk_2458->pvar;
            if (result_c) {
                ((HeroMorphEventMpData *)q)->unk_84 = 2;
            } else if (result_d) {
                ((HeroMorphEventMpData *)q)->unk_84 = 3;
            } else {
                ((HeroMorphEventMpData *)q)->unk_84 = 1;
            }
        }
        ratchet->unk_2458 = 0;
        break;
    }
}
/* localdecomp:end func_L39_00620638 */
