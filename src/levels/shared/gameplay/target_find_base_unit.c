#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/target_find_base_unit.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_0053DE38 */
typedef struct {
    s32 slot;
    s32 alt_slot;
    s32 part_group;
} SiegeBaseSlot;


extern SiegeBaseSlot base_slot_table[];
extern struct SiegeMatchState siege_match_state;
extern u8 *moby_array;
extern f32 vec_distance_squared(void *, void *);
extern s32 base_nearest_part_uid(f32 radius, s32 a0, u8 *a1, u8 a2);

/*
 * Fallback search of target_find for the Siege bases. Walks the 15 entries of `base_slot_table`
 * and, for an entry whose slot belongs to another team and lies within the squared radius of the
 * searching unit, looks for a target on it with base_nearest_part_uid (team is the searching
 * unit's team code). Returns that UID or -1.
 */
s32 target_find_base_unit(f32 radius, s32 team, u8 *unit) {
    s32 i;
    s32 uid;

    for (i = 0; i < 15; i++) {
        if (base_slot_table[i].slot == -1 && base_slot_table[i].alt_slot == -1) {
            return -1;
        }
        if (base_slot_table[i].slot != -1) {
            struct SiegeMatchStateUnk20C *bases = siege_match_state.bases;
            if (bases->slot_team[base_slot_table[i].slot] != team) {
                if (vec_distance_squared(unit + 0x10, moby_array + (bases->slot_moby[base_slot_table[i].slot] << 8) + 0x10) < radius) {
                    uid = base_nearest_part_uid(radius, team, unit, base_slot_table[i].part_group);
                    if (uid != -1 && uid != 0) {
                        return uid;
                    }
                }
            }
        } else if (base_slot_table[i].alt_slot != -1) {
            struct SiegeMatchStateUnk20C *bases = siege_match_state.bases;
            if (bases->alt_slot_team[base_slot_table[i].alt_slot] != team) {
                if (vec_distance_squared(unit + 0x10, moby_array + (bases->alt_slot_moby[base_slot_table[i].alt_slot] << 8) + 0x10) < radius) {
                    return base_nearest_part_uid(radius, team, unit, base_slot_table[i].part_group);
                }
            }
        }
    }
    return -1;
}
/* localdecomp:end func_L40_0053DE38 */

/* localdecomp:start func_L40_0053E000 */
extern u16 *moby_group_table[];
extern s32 moby_group_last_index;
extern s32 moby_guber_uid(void *);

/*
 * Finds the live part of a base nearest to the searching unit, going through the moby list
 * `moby_group_table`[group] (live means state 2 to 4, or to 5 for class 0x1A63). Returns its guber
 * UID when the squared distance is within 0.75 of radius, else -1. radius is squared and team is
 * not used.
 */
s32 base_nearest_part_uid(f32 radius, s32 a0, u8 *unit, u8 group) {
    u16 *list_entry;
    struct Moby *part;
    u8 *nearest;
    f32 nearest_distance;
    f32 distance;
    u32 usable;

    nearest = 0;
    nearest_distance = 99999.0f;
    list_entry = moby_group_table[group];
    if (group != 0xFF && group <= moby_group_last_index && list_entry != 0) {
        do {
            part = moby_array + ((*list_entry & 0x7FFF) << 8);
            if (part == 0) break;
            if (part->oclass == 0x1A63) {
                usable = (u8)(part->state - 2) < 4;
            } else {
                usable = (u8)(part->state - 2) < 3;
            }
            if (usable) {
                distance = vec_distance_squared(unit + 0x10, &part->position);
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = part;
                }
            }
            list_entry++;
            if (group == 0xFF || group > moby_group_last_index || list_entry == 0) break;
        } while ((s16)list_entry[-1] >= 0 || list_entry == moby_group_table[group]);
    }
    if (nearest != 0) {
        if (!(radius * 0.75f < nearest_distance)) {
            return moby_guber_uid(nearest);
        }
    }
    return -1;
}
/* localdecomp:end func_L40_0053E000 */

/* localdecomp:start func_L40_0053E1A8 */
#include "vu0.h"
typedef union TargetFindScrambleBuf {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} TargetFindScrambleBuf;
extern u8 scramble_table[];
extern struct TargetRegistry target_registry[];
extern u8 *mp_player_table[] __attribute__((section(".sdata")));
extern struct MpMatchSettings *mp_match_settings_l40[] __attribute__((section(".sdata")));
extern u8 *team_code_table[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ void *unk_2D0;
} MpHeroVehicle;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} TargetRegistryGuber;

typedef struct {
    /* 0x00 */ u8 pad_00[0xB4];
    /* 0xB4 */ s32 computer_index;
} TargetFindBaseUnitMobyArray;

typedef struct {
    /* 0x000 */ u8 pad_00[0x264];
    /* 0x264 */ s32 unk_264;
} TargetFindRecordUnk68;


/* Reads a value the game keeps scrambled: the key byte at q selects eight bytes of
   `scramble_table`, which are XORed with q's address and with each other. Returns the second word
   as an integer, or 0 when the key byte is 0. */
static __inline__ u32 DecU_0053E1A8(u8 *key) {
    TargetFindScrambleBuf decoded;
    u32 first_word;
    s32 key_value;
    s32 shift;
    s32 column;
    s32 i;
    u8 *out_byte;

    if (*key == 0) {
        return 0;
    }
    key_value = *key;
    shift = ((u32)key - key_value) & 7;
    column = key_value + 1;
    out_byte = decoded.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = scramble_table[column + ((shift + i) & 7) * 255];
    }
    first_word = decoded.w[0] ^ (u32)key;
    decoded.w[0] = first_word;
    decoded.w[1] ^= first_word;
    return decoded.w[1];
}

/* Same decoding as DecU, but returns the second word as a float, or 0 when the key byte is 0. */
static __inline__ f32 DecF_0053E1A8(u8 *key) {
    TargetFindScrambleBuf decoded;
    u32 first_word;
    s32 key_value;
    s32 shift;
    s32 column;
    s32 i;
    u8 *out_byte;

    if (*key == 0) {
        return 0.0f;
    }
    key_value = *key;
    shift = ((u32)key - key_value) & 7;
    column = key_value + 1;
    out_byte = decoded.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = scramble_table[column + ((shift + i) & 7) * 255];
    }
    first_word = decoded.w[0] ^ (u32)key;
    decoded.w[0] = first_word;
    decoded.w[1] ^= first_word;
    return decoded.f[1];
}

/* Returns 1 when the scrambled float at q is greater than v. */
static __inline__ s32 GtF_0053E1A8(u8 *key, f32 threshold) {
    return DecF_0053E1A8(key) > threshold;
}

/*
 * The shared AI target finder (Ranger, Ball Bot, Shock Droid and turrets). Looks through the
 * target registry and the 8 players (on foot or in a vehicle) for the closest enemy within radius,
 * with twice the range for current_target and an optional height_limit (-1 for none). It skips the
 * other squad's leader and, in Siege, also considers the enemy base computer. When nothing is
 * found and use_fallback is set it asks target_find_base_unit, with fallback_radius (-1 to reuse
 * radius). Returns a UID or -1. Some player fields are stored scrambled and are decoded first.
 */
s32 target_find(struct Moby *unit, s32 team, s32 use_fallback, s32 current_target, f32 radius, f32 fallback_radius, f32 height_limit) {
    extern f32 dist2_xy(void *, void *);
    extern s32 mp_hero_is_connected(void *);
    extern s32 *moby_get_guber(void *);
    extern s32 target_find_base_unit(f32, s32, u8 *);
    f32 radius_sq;
    f32 unit_distance;
    f32 other_distance;
    struct MpHero *player;
    struct HeroRemoteVehicle *vehicle;
    struct Moby *computer;
    s32 *computer_guber;
    s32 best_unit;
    s32 best_uid;
    s32 in_range;
    s32 i;
    s32 computer_slot;
    s32 computer_index;

    radius_sq = radius * radius;
    best_unit = -1;
    unit_distance = 999999.0f;
    for (i = 0; i < 40; i++) {
        f32 distance;

        if (target_registry[i].id == 0) {
            continue;
        }
        if (target_registry[i].guber[0x31] != 1) {
            continue;
        }
        if (*(s32 *)target_registry[i].guber != target_registry[i].id) {
            continue;
        }
        if (target_registry[i].team == team) {
            continue;
        }
        if (((struct TargetFindRecord *)((TargetRegistryGuber *)target_registry[i].guber)->unk_1C)->oclass == 0x109D
            && ((TargetFindRecordUnk68 *)((struct TargetFindRecord *)((TargetRegistryGuber *)target_registry[i].guber)->unk_1C)->pvar)->unk_264 == 0x539) {
            continue;
        }
        distance = dist2_xy(&unit->position, ((TargetRegistryGuber *)target_registry[i].guber)->unk_1C + 0x10);
        in_range = 0;
        if (*(s32 *)&((TargetRegistryGuber *)target_registry[i].guber)->unk_1C == current_target) {
            if (distance < radius_sq * 4.0f) {
                in_range = 1;
            }
        } else {
            if (distance < radius_sq) {
                in_range = 1;
            }
        }
        if (height_limit != -1.0f) {
            if (height_limit < __builtin_fabsf(unit->position.z - ((struct TargetFindRecord *)((TargetRegistryGuber *)target_registry[i].guber)->unk_1C)->unk_18)) {
                in_range = 0;
            }
        }
        if (in_range == 0) {
            continue;
        }
        if (distance < unit_distance) {
            unit_distance = distance;
            best_unit = i;
        }
    }

    best_uid = -1;
    other_distance = 9999.0f;
    for (i = 0; i < 8; i++) {

        player = mp_player_table[i];
        if (player == 0) {
            continue;
        }
        if (mp_hero_is_connected(player) == 0) {
            continue;
        }
        if (player->team == team) {
            continue;
        }
        if ((DecU_0053E1A8(player->state_type) ^ 0x14) == 0) {
            continue;
        }
        if (!(u8)GtF_0053E1A8(player->health, 0.0f)) {
            continue;
        }
        {
            vu0_v4 player_pos;
            f32 distance;
            s32 in_range;

            vehicle = player->vehicle;
            if (vehicle != 0 && vehicle->unk_2D0 != 0) {
                *(vu0_q *)&player_pos = *(vu0_q *)&(((struct Moby *)((MpHeroVehicle *)player->vehicle)->unk_2D0))->position;
            } else if (player->net_data != 0 && player->body_moby != 0) {
                player_pos = player->body_moby->position;
            } else {
                qzero(&player_pos);
            }
            distance = dist2_xy(&unit->position, &player_pos);
            in_range = 0;
            if ((player->vehicle != 0 && current_target == (s32)((struct HeroRemoteVehicle *)player->vehicle)->unk_2D0)
                || (s32)player->body_moby == current_target) {
                if (distance < radius_sq * 4.0f) {
                    in_range = 1;
                }
            } else {
                if (distance < radius_sq) {
                    in_range = 1;
                }
            }
            if (height_limit != -1.0f) {
                if (height_limit < __builtin_fabsf(unit->position.z - player_pos.z)) {
                    in_range = 0;
                }
            }
            if (in_range == 0) {
                continue;
            }
            if (distance < other_distance) {
                best_uid = player->collector_uid;
                other_distance = distance;
            }
        }
    }

    if (mp_match_settings_l40[0]->mode == 0) {
        if (team == 0) {
            computer_slot = ((struct TargetFindTeamCodeTable *)team_code_table[0])->computer_slot2;
        } else {
            computer_slot = ((struct TargetFindTeamCodeTable *)team_code_table[0])->computer_slot;
        }
        if (computer_slot != -1) {
            computer_index = ((TargetFindBaseUnitMobyArray *)(((struct Moby *)moby_array)[computer_slot].pvar))->computer_index;
            if (computer_index != -1) {
                f32 distance;

                computer = moby_array + (computer_index << 8);
                distance = dist2_xy(&computer->position, &unit->position);
                if (distance < radius_sq && distance < other_distance) {
                    if (__builtin_fabsf(computer->position.z - unit->position.z) < 15.0f) {
                        computer_guber = moby_get_guber(computer);
                        if (computer_guber != 0) {
                            best_uid = *computer_guber;
                            other_distance = distance;
                        }
                    }
                }
            }
        }
    }

    if (best_unit == -1 && best_uid == -1) {
        if (use_fallback == 0) {
            return -1;
        }
        if (fallback_radius == -1.0f) {
            return target_find_base_unit(radius_sq, team, unit);
        }
        return target_find_base_unit(fallback_radius * fallback_radius, team, unit);
    }
    return other_distance < unit_distance ? best_uid : target_registry[best_unit].id;
}
/* localdecomp:end func_L40_0053E1A8 */

/* localdecomp:start func_L40_0053E760 */
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad21[0x1F];
    /* 0x40 */ s32 team;
} TargetResolveMoby;
typedef struct TargetResolveGuber TargetResolveGuber;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ TargetResolveMoby *(*get)(TargetResolveGuber *);
} TargetResolveGuberVtable;
struct TargetResolveGuber {
    u8 pad0[0x14];
    TargetResolveGuberVtable *vt;
};
extern struct ClassL40_0053e760Record *guber_find_unit(s32);
extern struct ClassL40_0053e760Player *guber_find_player(s32);
extern TargetResolveGuber *guber_find(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *team_info;
} ClassL40_0053e760PlayerUnk2558;


/* Reads a value the game keeps scrambled: the key byte at q selects eight bytes of
   `scramble_table`, which are XORed with q's address and with each other. Returns the second word
   as an integer, or 0 when the key byte is 0. */
static __inline__ u32 DecU_0053E760(u8 *key) {
    TargetFindScrambleBuf decoded;
    u32 first_word;
    s32 key_value;
    s32 shift;
    s32 column;
    s32 i;
    u8 *out_byte;

    if (*key == 0) {
        return 0;
    }
    key_value = *key;
    shift = ((u32)key - key_value) & 7;
    column = key_value + 1;
    out_byte = decoded.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = scramble_table[column + ((shift + i) & 7) * 255];
    }
    first_word = decoded.w[0] ^ (u32)key;
    decoded.w[0] = first_word;
    decoded.w[1] ^= first_word;
    return decoded.w[1];
}

/* Same decoding as DecU, but returns the second word as a float, or 0 when the key byte is 0. */
static __inline__ f32 DecF_0053E760(u8 *key) {
    TargetFindScrambleBuf decoded;
    u32 first_word;
    s32 key_value;
    s32 shift;
    s32 column;
    s32 i;
    u8 *out_byte;

    if (*key == 0) {
        return 0.0f;
    }
    key_value = *key;
    shift = ((u32)key - key_value) & 7;
    column = key_value + 1;
    out_byte = decoded.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = scramble_table[column + ((shift + i) & 7) * 255];
    }
    first_word = decoded.w[0] ^ (u32)key;
    decoded.w[0] = first_word;
    decoded.w[1] ^= first_word;
    return decoded.f[1];
}

/* Returns 1 when the scrambled float at q is greater than v. */
static __inline__ s32 GtF_0053E760(u8 *key, f32 threshold) {
    return DecF_0053E760(key) > threshold;
}

/* Looks up the guber with this UID and returns the moby its virtual get method gives, or 0 when
   there is no such guber. */
static __inline__ TargetResolveMoby *Get_0053E760(s32 uid) {
    TargetResolveGuber *guber = guber_find(uid);
    if (guber != 0) {
        return guber->vt->get(guber);
    }
    return 0;
}

/*
 * Turns a target UID into its position and returns its moby: for a registered unit its moby (squad
 * bots are raised by 0.35), for a player the vehicle moby (or the hero) when alive and not on the
 * excluded team, otherwise the moby of a guber of other types (state 2 to 5) when a3 is set.
 * Writes the position to out. The static decoders read values the game keeps scrambled in the
 * player struct.
 * @param a0 the UID.
 * @param out receives the position.
 * @param a2 a team code to skip (-1 for none).
 * @param a3 1 to allow other guber types.
 * @return the moby, or 0.
 */
void *target_resolve(s32 uid, vu0_q *out, s32 skip_team, s32 allow_other) {
    struct ClassL40_0053e760Record *entry;
    struct ClassL40_0053e760Player *player;
    struct TargetResolveVehicle *vehicle;
    TargetResolveMoby *team_info;

    entry = guber_find_unit(uid);
    if (entry == 0) {
        player = guber_find_player(uid);
        if (player != 0 && (DecU_0053E760(player->unk_19E4) ^ 0x39) != 0 && (DecU_0053E760(player->unk_19E6) ^ 0x14) != 0
            && (u8)GtF_0053E760(player->unk_2476, 0.0f) && player->unk_2558 != 0
            && (team_info = (((ClassL40_0053e760PlayerUnk2558 *)player->unk_2558)->team_info)) != 0 && team_info->team != skip_team) {
            vehicle = player->vehicle;
            if (vehicle != 0 && vehicle->unk_2D0 != 0) {
                if (vehicle->unk_308 <= 0.0f) {
                    return 0;
                }
                *out = (*(TargetResolveMoby **)&vehicle->unk_2D0)->unk_10;
                return ((struct HeroRemoteVehicle *)player->vehicle)->unk_2D0;
            }
            *out = ((TargetResolveMoby *)player->unk_2524)->unk_10;
            return player->unk_2524;
        }
        {
            struct Moby *target_moby = Get_0053E760(uid);
            if (target_moby != 0) {
                *out = *(vu0_q *)&target_moby->position;
                return target_moby;
            }
        }
        if (allow_other != 0 && player == 0) {
            struct Moby *target_moby = Get_0053E760(uid);
            if (target_moby != 0 && (u32)(target_moby->state - 2) < 4) {
                *out = *(vu0_q *)&target_moby->position;
                return target_moby;
            }
        }
        return 0;
    }
    if (entry->unk_31 != 0 && entry->unk_18 != skip_team && ((struct TargetResolveRecord *)entry->unk_1C)->collision != 0) {
        *out = ((TargetResolveMoby *)entry->unk_1C)->unk_10;
        if (((struct TargetResolveRecord *)entry->unk_1C)->oclass == 0x109D) {
            ((vu0_v4 *) out)->z += 0.35f;
        }
        return entry->unk_1C;
    }
    if (allow_other != 0 && entry == 0) {
        struct Moby *target_moby = Get_0053E760(uid);
        if (target_moby != 0) {
            *out = *(vu0_q *)&target_moby->position;
            return target_moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L40_0053E760 */
