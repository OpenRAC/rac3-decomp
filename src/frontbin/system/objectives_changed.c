#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/objectives_changed.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 objectives_refresh_all();
extern void hero_gear_invalidate();
/* --- end of declarations from other files --- */

/* declarations of 39E5E0.c's earlier functions */
extern void copy_memory_aligned();
extern u8 level_visited_flags[8];

extern s32 D_001D4B60[];
extern s32 wrench_current_look[];
extern s32 clank_texture_state[];
extern u8 D_0016C580[];
/* localdecomp:start func_0039EED8 */
typedef struct { u8 pad[0x18]; s32 a; u8 pad2[0x14]; s32 b; } T_0039EED8;
extern T_0039EED8 D_0016C580_0039EED8;
extern s32 D_001D4B60_0039EED8;
extern s32 wrench_current_look_0039EED8;
extern s32 clank_texture_state_0039EED8;
__asm__(".extern D_001D4B60_0039EED8, 16");
__asm__(".extern D_001D4B90_0039EED8, 16");
__asm__(".extern D_001D4BA0_0039EED8, 16");
/* Sets D_001D4B60, `wrench_current_look`, `clank_texture_state` and two words of the block at D_0016C580 to -1. */
void hero_gear_invalidate(void) {
    s32 minus_one = -1;
    D_001D4B60_0039EED8 = minus_one;
    wrench_current_look_0039EED8 = minus_one;
    clank_texture_state_0039EED8 = minus_one;
    D_0016C580_0039EED8.b = minus_one;
    D_0016C580_0039EED8.a = minus_one;
}
/* localdecomp:end func_0039EED8 */

/* localdecomp:start func_0039EF08 */
extern u8 objectives_changed_flag;
/* Returns the flag that records that an objective changed state. */
u8 objectives_changed(void) { return objectives_changed_flag; }
/* localdecomp:end func_0039EF08 */

/* localdecomp:start func_0039EF10 */
extern u8 objectives_changed_flag;
/* Clears the objective changed flag. */
void objectives_clear_changed(void) {
    objectives_changed_flag = 0;
}
/* localdecomp:end func_0039EF10 */

/* localdecomp:start func_0039EF18 */
extern u8 objectives_changed_flag;
/* Sets the objective changed flag. */
void objectives_set_changed(void) {
    objectives_changed_flag = 1;
}
/* localdecomp:end func_0039EF18 */

/* localdecomp:start func_0039EF28 */
typedef struct { u8 pad[0x410]; s32 level; } S_399F90;
extern S_399F90 D_0022CF80;
extern s32 objective_level_update();
extern s32 objective_table_select();
/* Re-evaluates the objectives of every level, the current one first, repeating up to five times
   while anything changes, then selects the current level's table. Returns the current level's
   result. */
s32 objectives_refresh_all(void) {
    s32 passes_left = 5;
    s32 j;
    s32 level;
    s32 all_done;
    for (;;) {
        j = passes_left - 1;
        objectives_clear_changed();
        all_done = objective_level_update(D_0022CF80.level);
        for (level = 0; level < 60; level++) {
            if (level != D_0022CF80.level) objective_level_update(level);
        }
        passes_left = j;
        if (passes_left < 0) break;
        if (objectives_changed() == 0) break;
    }
    objective_table_select(D_0022CF80.level);
    return all_done;
}
/* localdecomp:end func_0039EF28 */

/* localdecomp:start func_0039EFD8 */
typedef struct { s16 order_and_category; u8 p0[0x16]; u16 flags; u8 p1[0x12]; s16 state; u8 p2[2]; } E39A040;
extern E39A040 *objective_tables_0039EFD8[];
extern u8 objective_log_open_category1[];
extern u8 objective_log_open_other[];
extern u8 D_143CB0_0039EFD8[];
extern s32 objective_list_insert(u8 *, s32, s32);
extern s32 objective_list_remove(u8 *, s32, s32);
/* Adds objective index of a level to the objective log list for its state: open objectives go to
   one of two lists chosen by the high byte of the first field, completed ones move to the
   completed list. Hidden objectives are skipped. */
void objective_log_update(s32 level, s32 index) {
    E39A040 *objective = &objective_tables_0039EFD8[level][index];
    if (!(objective->flags & 2)) {
        if (objective->state == 1) {
            objective_list_insert(((objective->order_and_category & 0xFF00) >> 8) == 1 ? objective_log_open_category1 : objective_log_open_other, level, index);
        } else if (objective->state == 2) {
            objective_list_remove(((objective->order_and_category & 0xFF00) >> 8) == 1 ? objective_log_open_category1 : objective_log_open_other, level, index);
            objective_list_insert(D_143CB0_0039EFD8, level, index);
        }
    }
}
/* localdecomp:end func_0039EFD8 */

/* localdecomp:start func_0039F0C8 */
/* PAL candidate for `objective_table_select`.
   Retail reaches the destination global through lui $at/sw, not $gp: the
   assembler's expansion of a store to a global it does not know to be small.
   It is declared sized (gcc leaves the store to the assembler as one macro)
   with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md) (see `save_card_request_create`). */

extern s32 objective_tables[];
extern s32 current_objective_table;
__asm__(".extern D_001D9FC0, 16");

/* Selects a level's objective table as the current one. Returns 1 if the level has one. */
s32 objective_table_select(u32 level) {
    s32 found = 0;
    if (level < 0x3C) {
        s32 table = objective_tables[level];
        if (table != 0) {
            current_objective_table = table;
            found = 1;
        }
    }
    return found;
}
/* localdecomp:end func_0039F0C8 */

typedef struct { u8 p0[0x8]; s16 h8; s16 show_kind; s32 show_arg; s16 done_kind; u8 p1[2]; s32 done_arg; u16 flags; u8 p2[0xA]; s32 (*callback)(s32); s32 callback_arg; s16 state; s16 callback_value; } ObjectiveEntry;
extern ObjectiveEntry *objective_tables_0039F108[];
extern ObjectiveEntry *current_objective_table_0039F108;
extern s32 D_001D9FBC;
extern u8 level_visited_flags[8];
extern s32 objective_condition_met(s32, s32, s32);
/* localdecomp:start func_0039F108 */
extern void objectives_set_changed();
__asm__(".extern D_001D9FC0_0039F108, 16");
__asm__(".extern D_001D5570, 16");
typedef struct { s32 f0; s32 f4; } ObjectiveTotals;
extern ObjectiveTotals D_001D9FB8_0039F108;
__asm__(".extern D_001D9FB8_0039F108, 16");
static __inline__ u8 isEnd_0039F108(ObjectiveEntry *e) {
    s32 r = 1;
    if (e != 0 && e->h8 != 0) r = 0;
    return r;
}
/* from boot_elf's `vidcomic_level_flag` */
/* Updates the state of every objective of a level (hidden, open or completed) from its two
   conditions and runs their callbacks. Returns 1 when no listed objective is left open. */
s32 objective_level_update(u32 level) {
    ObjectiveEntry *objective, *f, *g;
    s32 index;
    s32 value;
    if (level >= 0x3C) return 0;
    if (objective_tables_0039F108[level] == 0) return 0;
    objective_table_select(level);
    if (current_objective_table_0039F108 == 0) return 0;
    for (index = 0; isEnd_0039F108(objective = &objective_tables_0039F108[level][index]) == 0; index++) {
        if ((objective->flags & 4) && level_visited_flags[level] == 0) {
            objective->state = 0;
            continue;
        }
        if (objective_condition_met(level, objective->show_kind, objective->show_arg) == 0) {
            if (objective->state != 0) objectives_set_changed();
            objective->state = 0;
            continue;
        }
        if (objective_condition_met(level, objective->done_kind, objective->done_arg) == 0) {
            if (objective->state != 1) {
                objective->state = 1;
                objective_log_update(level, index);
                objectives_set_changed();
            }
            continue;
        }
        if (objective->state != 2) {
            objectives_set_changed();
            objective->state = 2;
            objective_log_update(level, index);
        }
    }
    for (index = 0; isEnd_0039F108(f = &current_objective_table_0039F108[index]) == 0; index++) {
        if (f->callback != 0) {
            value = f->callback(f->callback_arg);
            current_objective_table_0039F108[index].callback_value = value;
        }
    }
    D_001D9FB8_0039F108.f4 = 0;
    for (g = current_objective_table_0039F108; isEnd_0039F108(g) == 0; g++) {
        if (g->state == 1 && !(g->flags & 2)) D_001D9FB8_0039F108.f4++;
    }
    return D_001D9FB8_0039F108.f4 == 0;
}
/* localdecomp:end func_0039F108 */

/* localdecomp:start func_0039F348 */
typedef struct { s32 p[3]; s32 fC; } E_39A3B0;
extern u8 item_owned_flags[8];
__asm__(".extern D_1D5530_0039F348, 16");
extern u8 item_owned_short[];
extern u8 item_new[];
extern E_39A3B0 map_saved_icon_positions[];
extern u8 story_flags_short[];
extern u32 movie_seen_flags[];
extern u8 D_1BBB18[];
extern u8 level_visited_flags_short[];
extern s32 func_00381D48_0039F348(s32, s32);
/* Tests one objective condition: kind selects the flag table or check (level visited, item
   owned, bit set, callback and so on) and arg is its index or argument. Returns non-zero when it
   holds. */
s32 objective_condition_met(level, kind, arg)
    s32 level;
    s16 kind;
    s32 arg;
{
    switch (kind) {
    case 1:
        return item_owned_flags[arg] != 0;
    case 2:
        return item_owned_short[arg] != 0;
    case 3:
        return item_new[arg] != 0;
    case 4:
        if (arg < 0x72) return map_saved_icon_positions[arg].fC != 0;
        return 0;
    case 5:
        if (arg < 0x72) return map_saved_icon_positions[arg].fC >= 2;
        return 0;
    case 6:
        return story_flags_short[arg] != 0;
    case 7:
        if (arg != 0) return ((s32 (*)())arg)() != 0;
    case 9:
        { u32 w = movie_seen_flags[(u32)arg >> 2]; return (w & (1 << (arg & 0x1F))) != 0; }
    case 8:
        return D_1BBB18[(arg & 0xFFFF) + (arg >> 16) * 8] != 0;
    case 10:
        return func_00381D48_0039F348(level, arg);
    case 11:
        return level_visited_flags_short[arg] != 0;
    case 12:
        break;
    }
    return 0;
}
/* localdecomp:end func_0039F348 */

/* localdecomp:start func_0039F4B0 */
/* Returns 1 if the first byte of an entry is zero, which marks an empty entry in an objective
   list. */
s32 objective_slot_empty(u8 *entry) {
    return *entry == 0;
}
/* localdecomp:end func_0039F4B0 */

LINKER_REMNANT("asm/remnants", func_0039F4C0);

/* localdecomp:start func_0039F4E8 */
extern u8 vidcomic_done_flags[];

/* For level ids 31 to 35 (Vid-Comics) returns that issue's bit of the byte at `vidcomic_done_flags`,
   probably whether it is completed; 0 for any other level. */
s32 vidcomic_level_flag(s32 level) {
    if ((u32)(level - 0x1F) < 5) {
        level -= 0x1E;
        if ((u32)level < 8) {
            return (vidcomic_done_flags[0] >> level) & 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0039F4E8 */

/* localdecomp:start func_0039F528 */
extern u8 vidcomic_done_flags[];
/* Returns 1 if bits 1 to 4 of the Vid-Comic flag byte are all set, that is the flags of the
   first four issues. */
s32 vidcomic_first_four_done(void) {
    s32 bits = vidcomic_done_flags[0] & 0x1e;
    return bits == 0x1e;
}
/* localdecomp:end func_0039F528 */

/* localdecomp:start func_0039F540 */
extern s32 vidcomic_level_flag();
/* Looks up the Vid-Comic flag of level 33 and discards the result. */
void vidcomic_issue_3_test(void) {
    vidcomic_level_flag(0x21);
}
/* localdecomp:end func_0039F540 */

/* localdecomp:start func_0039F560 */
extern s32 vidcomic_level_flag();
/* Returns the Vid-Comic flag of level 34. */
s32 vidcomic_issue4_flag(void) {
    return vidcomic_level_flag(0x22);
}
/* localdecomp:end func_0039F560 */

extern u8 vidcomic_issue_2_available[];
/* localdecomp:start func_0039F580 */
extern u8 vidcomic_issue_2_available_0039F580;
__asm__(".extern D_001D5550_0039F580, 16");
extern s32 vidcomic_issue4_flag();
/* Returns 1 if the byte at `vidcomic_issue_2_available` is non-zero and the Vid-Comic flag of level 34 is set. */
s32 func_0039F580(void) {
    s32 result = 0;
    if (vidcomic_issue_2_available_0039F580 != 0) result = vidcomic_issue4_flag() != 0;
    return result;
}
/* localdecomp:end func_0039F580 */

/* localdecomp:start func_0039F5B8 */
extern s32 vidcomic_level_flag();
/* Looks up the Vid-Comic flag of level 32 and discards the result. */
void vidcomic_issue_2_test(void) {
    vidcomic_level_flag(0x20);
}
/* localdecomp:end func_0039F5B8 */

/* localdecomp:start func_0039F5D8 */
extern s32 D_001D68B8[2];
extern u8 item_owned[];
extern u32 D_00142C34[];
extern s32 five_listed_items_owned();
extern s32 func_00381C88(s32, s32);
/* When bit 0x200000 of D_00142C34 is set, returns 1 if the five items listed at D_001D68B8 are
   all owned, or if func_00381C88 accepts one that is not owned yet. Returns 0 otherwise. */
s32 listed_items_mission_met(void) {
    s32 i;
    s32 *item_id;
    if ((D_00142C34[0] & 0x200000) == 0) return 0;
    if (five_listed_items_owned()) return 1;
    i = 0;
    item_id = D_001D68B8;
    for (; i < 5; i++, item_id++) {
        if (func_00381C88(*item_id, -1) && item_owned[*item_id] == 0) return 1;
    }
    return 0;
}
/* localdecomp:end func_0039F5D8 */

/* localdecomp:start func_0039F678 */
extern u8 item_owned_short[];
extern s32 D_001D68B8[2];
/* Returns 1 if all five items listed at D_001D68B8 are owned. */
s32 five_listed_items_owned(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (item_owned_short[D_001D68B8[i]] == 0) return 0;
    }
    return 1;
}
/* localdecomp:end func_0039F678 */

/* localdecomp:start func_0039F6B8 */
extern u8 D_001427B2[];
 
/* Returns bit 0 of the flag byte at D_001427B2. */
s32 func_0039F6B8(void) {
    return D_001427B2[0] & 1;
}
/* localdecomp:end func_0039F6B8 */

/* localdecomp:start func_0039F6C8 */
extern u8 D_001427B2[];
 
/* Returns bit 1 of the flag byte at D_001427B2 (as 0 or 2). */
s32 func_0039F6C8(void) {
    return D_001427B2[0] & 2;
}
/* localdecomp:end func_0039F6C8 */

/* localdecomp:start func_0039F6D8 */
typedef struct { u8 pad[0x25]; u8 f25; u8 pad2[0x0d]; u8 f33; } StoryFlagBytes;
extern StoryFlagBytes story_flags;
/* Returns 1 if the bytes at offsets 0x25 and 0x33 of the flag table at `story_flags` are both
   non-zero. */
s32 func_0039F6D8(void) {
    return story_flags.f25 != 0 && story_flags.f33 != 0;
}
/* localdecomp:end func_0039F6D8 */

/* localdecomp:start func_0039F700 */
extern s32 D_00142C4C[];
/* Returns 1 if bit 0x4000 of the word at D_00142C4C is set. */
s32 func_0039F700(void) {
    s32 bit = D_00142C4C[0] & 0x4000;
    return bit != 0;
}
/* localdecomp:end func_0039F700 */

/* localdecomp:start func_0039F718 */
extern u16 D_001A8E74[];
extern u8 D_00142CBF[];
/* Returns 1 if the halfword at D_001A8E74 is non-zero and the byte at D_00142CBF is zero. */
s32 func_0039F718(void) {
    if (D_001A8E74[0] != 0) {
        return D_00142CBF[0] == 0;
    }
    return 0;
}
/* localdecomp:end func_0039F718 */

LINKER_REMNANT("asm/remnants", func_0039F740);

/* localdecomp:start func_0039F748 */
/* Searches an objective list of byte pairs (level + 1, objective index) from position pos for
   objective index of level. Returns its position or -1. */
s32 objective_list_find(u8 *list, s32 level, s32 index, s32 pos) {
    for (; pos < 0x60; pos++) {
        if (list[pos * 2] - 1 == level && list[pos * 2 + 1] == index) return pos;
    }
    return -1;
}
/* localdecomp:end func_0039F748 */

/* localdecomp:start func_0039F790 */
extern s32 objective_slot_empty(u8 *);
extern s32 objective_list_find(u8 *, s32, s32, s32);
extern void copy_memory_aligned(u8 *, u8 *, s32);
/* Inserts objective index of level into an objective list, ordered by the low byte of each
   objective's first field. Returns 1 if inserted, 0 if already listed or there is no room. */
s32 objective_list_insert(u8 *list, s32 level, s32 index) {
    s32 pos;
    s32 offset;
    u8 *entry;
    for (pos = 0; pos < 0x5F && !(list[pos * 2] - 1 == level && list[pos * 2 + 1] == index); pos++) {
        offset = pos * 2;
        entry = list + offset;
        if (objective_slot_empty(entry) == 0) {
            if (objective_slot_empty(entry) != 0) continue;
            if ((objective_tables_0039EFD8[entry[0] - 1][entry[1]].order_and_category & 0xFF) < (objective_tables_0039EFD8[level][index].order_and_category & 0xFF)) continue;
        }
        if (objective_list_find(list, level, index, pos) != -1) continue;
        copy_memory_aligned((u8 *)0x70000000, entry, (0x5F - pos) * 2);
        entry[1] = index;
        entry[0] = level + 1;
        copy_memory_aligned(&list[offset + 2], (u8 *)0x70000000, (0x5F - pos) * 2);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039F790 */

/* localdecomp:start func_0039F918 */
extern s32 objective_list_find(u8 *, s32, s32, s32);
extern void copy_memory_aligned(u8 *, u8 *, s32);
/* Removes objective index of level from an objective list and closes the gap. Returns 1 if it
   was there. */
s32 objective_list_remove(u8 *list, s32 level, s32 index) {
    s32 pos = objective_list_find(list, level, index, 0);
    if (pos >= 0) {
        copy_memory_aligned(&list[pos * 2], &list[pos * 2 + 2], (0x5F - pos) * 2);
        list[0xBE] = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039F918 */

/* localdecomp:start func_0039F978 */
extern u8 story_flags_0039F978[];
extern s32 objectives_refresh_all();
/* Sets bit number bit in the bit array at `story_flags` + 0x40, refreshes the objectives and
   returns the bit's previous value. */
s32 game_bit_set(s32 bit) {
    s32 shift = bit % 8;
    s32 byte = bit / 8;
    s32 was_set;
    if ((u32)shift < 8) { was_set = (story_flags_0039F978[0x40 + byte] >> shift) & 1; } else { was_set = 0; }
    if ((u32)shift < 8) { story_flags_0039F978[0x40 + byte] |= 1 << shift; }
    objectives_refresh_all();
    return was_set;
}
/* localdecomp:end func_0039F978 */

LINKER_REMNANT("asm/remnants", func_0039FA18);
