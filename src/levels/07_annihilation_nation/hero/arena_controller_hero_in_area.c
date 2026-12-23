#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/hero/arena_controller_hero_in_area.h"

typedef struct { f32 f0; s16 h4; } EnemyDamageRecord;

typedef struct ArenaAnnouncerVars {
    u8 pad[0xA4];
    u16 flags;
} ArenaAnnouncerVars;

/* localdecomp:start func_L07_003BAC00 */
/* Returns whether the hero is inside the controller's cuboid paired with key; 0 unless the
   controller is in state 3. */
s32 arena_controller_hero_in_area(u8 *controller, s32 key) {
    u8 *vars = *(u8 **)(controller + 0x68);
    s32 i;

    if (controller[0x20] != 3) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (*(s32 *)(vars + 0x20 + i * 4) == key) {
            return (vars[0xAF] >> i) & 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003BAC00 */

/* localdecomp:start func_L07_003BAC58 */
extern s32 arena_hover_enemy_is_inactive(void *);
extern s32 laser_bot_is_done(void *);
extern s32 arena_blade_enemy_is_inactive(void *);
extern s32 beam_turret_is_inactive(void *);
extern s32 arena_enemy_161e_is_inactive(void *);
extern s32 blade_bot_is_inactive(void *);

/* localdecomp:start func_L07_003BAC58 */
/* Returns whether an enemy moby is in its class's inactive (or finished) state; other classes
   always count as such. */
s32 arena_enemy_is_done(u8 *moby) {
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1A85:
    case 0x19D2:
    case 0x1D88:
        return arena_hover_enemy_is_inactive(moby);
    case 0x19BD:
    case 0x1ADB:
    case 0x1D8A:
        return laser_bot_is_done(moby);
    case 0x19BE:
    case 0x1A9B:
    case 0x1D89:
        return arena_blade_enemy_is_inactive(moby);
    case 0x19DA:
        return beam_turret_is_inactive(moby);
    case 0x161E:
        return arena_enemy_161e_is_inactive(moby);
    case 0x1769:
    case 0x1B36:
    case 0x1D8B:
        return blade_bot_is_inactive(moby);
    }
    return 1;
}
/* localdecomp:end func_L07_003BAC58 */
/* localdecomp:end func_L07_003BAC58 */

/* localdecomp:start func_L07_003BADA8 */
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id;
__asm__(".extern D_L07_001DF458, 16");
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");

s32 arena_enemy_is_done(u8 *e);

/* Returns 1 if every member of the moby group is in its inactive or finished state. */
s32 arena_group_is_done(s32 group) {
    u16 *entry;
    u8 *member;

    entry = annihilation_group_members[group];
    if ((group & 0xFF) != 0xFF && group <= annihilation_last_group_id && entry != 0) {
        do {
            member = annihilation_moby_base + ((*entry & 0x7FFF) << 8);
            if (member == 0) {
                break;
            }
            if (arena_enemy_is_done(member) == 0) {
                return 0;
            }
            entry++;
            if ((group & 0xFF) == 0xFF || group > annihilation_last_group_id || entry == 0) {
                break;
            }
        } while ((s16)entry[-1] >= 0 || entry == annihilation_group_members[group]);
    }
    return 1;
}
/* localdecomp:end func_L07_003BADA8 */

/* localdecomp:start func_L07_003BAEA0 */
/* Returns the queue record inside an enemy's pvars (+0x240 or +0x440, by class), or 0 for other
   classes. */
u8 *arena_enemy_queue_record(u8 *moby) {
    u8 *vars;

    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1A85:
    case 0x19D2:
    case 0x1D88:
        vars = *(u8 **)(moby + 0x68);
        return vars + 0x240;
    case 0x19BD:
    case 0x1ADB:
    case 0x1D8A:
        vars = *(u8 **)(moby + 0x68);
        return vars + 0x440;
    default:
        return 0;
    }
}
/* localdecomp:end func_L07_003BAEA0 */

/* localdecomp:start func_L07_003BAF28 */
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id_sda;
__asm__(".extern D_001DF458_sda, 4");
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");

u8 *arena_enemy_queue_record(u8 *a0);

/* Returns the enemy's place in its group's attack queue: the one it already holds, else one more
   than the highest held by the other members. */
s32 arena_enemy_queue_slot(u8 *moby) {
    s16 next_slot;
    u16 *entry;
    u8 *member;
    u8 *record;
    s16 held_slot;

    held_slot = *(s16 *)(arena_enemy_queue_record(moby) + 0x20);
    if (held_slot != -1) {
        return held_slot;
    }
    next_slot = 0;
    entry = annihilation_group_members[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= annihilation_last_group_id_sda && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == annihilation_group_members[moby[0x21]])) {
        member = annihilation_moby_base + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (member != moby) {
            record = arena_enemy_queue_record(member);
            if (*(s16 *)(record + 0x20) >= next_slot) {
                next_slot = *(u16 *)(record + 0x20) + 1;
            }
        }
        entry++;
    }
    return next_slot;
}
/* localdecomp:end func_L07_003BAF28 */

/* localdecomp:start func_L07_003BB038 */
extern u8 *arena_enemy_queue_record(u8 *);
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id_sda;
__asm__(".extern D_001DF458_sda, 4");
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");

/* Gives up the enemy's place in the attack queue and moves the members behind it up by one. */
void arena_enemy_queue_leave(u8 *moby) {
    u8 *record;
    u16 *entry;
    u8 *member;
    u8 *other_record;

    record = arena_enemy_queue_record(moby);
    if (*(s16 *)(record + 0x20) == -1) {
        return;
    }
    entry = annihilation_group_members[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= annihilation_last_group_id_sda && entry != 0) {
        if ((s16)entry[-1] < 0 && entry != annihilation_group_members[moby[0x21]]) {
            break;
        }
        member = annihilation_moby_base + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (member != moby) {
            other_record = arena_enemy_queue_record(member);
            if (*(s16 *)(other_record + 0x20) >= *(s16 *)(record + 0x20)) {
                *(u16 *)(other_record + 0x20) = *(u16 *)(other_record + 0x20) - 1;
            }
        }
        entry++;
    }
    *(s16 *)(record + 0x20) = -1;
}
/* localdecomp:end func_L07_003BB038 */

/* localdecomp:start func_L07_003BB148 */
void sound_stop(u32);
int sound_slot_active_for_moby(int, int);

/* Stops whichever of the 52 sound slots are playing for the moby. */
void moby_stop_all_sound_slots(s32 moby) {
    s32 slot;

    slot = 0;
    do {
        if (sound_slot_active_for_moby(moby, slot) != 0) {
            sound_stop(slot);
        }
        slot += 1;
    } while (slot < 0x34);
}
/* localdecomp:end func_L07_003BB148 */

/* localdecomp:start func_L07_003BB1A8 */
extern EnemyDamageRecord *moby_damage_record(u8 *);

/* Resets the status bytes of the enemy's damage record and clears mode bits 2 and 4, as it is
   brought into play. */
void arena_l07_enemy_activate(u8 *moby) {
    u8 *damage_record = (u8 *)moby_damage_record(moby);
    u16 mode_flags;

    damage_record[0xE] = 1;
    damage_record[0x30] = 0;
    damage_record[0x2F] = 0;
    damage_record[0x2E] = 0;
    mode_flags = *(u16 *)(moby + 0x34);
    mode_flags &= 0xFFF9;
    *(u16 *)(moby + 0x34) = mode_flags;
}
/* localdecomp:end func_L07_003BB1A8 */

/* localdecomp:start func_L07_003BB1F0 */
extern EnemyDamageRecord *moby_damage_record(u8 *);
extern u8 *moby_reaction_vars(u8 *);
extern u8 *moby_target_info(u8 *);
extern void moby_sounds_stop(u8 *, s32);
extern void moby_stop_all_sound_slots(s32);
extern u8 *annihilation_arena_controller;

/* Puts an enemy away: refills its health, clears pulses and sounds, hides it without collision
   and adds one to the arena controller's counter at pvars +0xAC. */
void arena_l07_enemy_deactivate(u8 *moby) {
    EnemyDamageRecord *damage_record;
    u8 *color_pulse;
    u8 *target_info;
    u8 *controller_vars;
    u8 *controller;
    u16 mode_flags;

    damage_record = moby_damage_record(moby);
    damage_record->f0 = (f32)damage_record->h4;
    color_pulse = moby_reaction_vars(moby);
    if (color_pulse != 0) {
        *(s16 *)(color_pulse + 0x38) = 0;
        *(u8 *)(color_pulse + 7) = 0;
        *(u8 *)(color_pulse + 9) = 0;
        *(u8 *)(color_pulse + 8) = 0;
    }
    target_info = moby_target_info(moby);
    *(s16 *)(target_info + 0x14) = 0;
    moby_stop_all_sound_slots((s32)moby);
    mode_flags = *(u16 *)(moby + 0x34);
    *(u8 *)(moby + 0x7F) = 0;
    *(u8 *)(moby + 0xA8) = 0xFF;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    mode_flags = *(u16 *)(moby + 0x34) | 6;
    controller = annihilation_arena_controller;
    *(u16 *)(moby + 0x34) = mode_flags;
    controller_vars = *(u8 **)(controller + 0x68);
    *(u16 *)(controller_vars + 0xAC) += 1;
}
/* localdecomp:end func_L07_003BB1F0 */
