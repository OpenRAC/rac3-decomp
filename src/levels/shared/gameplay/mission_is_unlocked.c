#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/mission_is_unlocked.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"

typedef void (*Func00325CE8Cb)(void *, s32, s32);
typedef struct MissionListNode {
    u8 pad[104];
    struct MissionListNode *link;
    struct MissionListNode *next;
} MissionListNode;
typedef struct {
    s32 pad0;
    MissionListNode *head;
    MissionListNode *found;
    s32 index;
} MissionList;
typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ s32 mission;
} MissionActiveData;


typedef struct {
    u8 unk_00[8];
    s32 unk_08;
    s32 unk_0C;
    u8 pad_10[0x43];
    u8 unk_53;
} MissionVars;

/* declared by functions of L01_003241A0.c, which this file was cut from */
extern u8 *moby_array;
extern s32 level_current;
extern struct MissionTable mission_table[];
extern s32 class_vtable_get(s32, s32, s32);
extern s32 moby_pool_link(void *);
extern u8 *moby_damage_record(void *);
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
extern u8 story_flags[];
extern void mission_list_skip_completed(s32 x, MissionActiveData *o);
extern void hero_change_state(s32, s32);
extern s32 hero_state[];
extern void timer_tick(s32 *);
extern s32 mission_select_by_id(s32 a, MissionList *l, s32 key);
extern s32 mission_select_by_id(s32, MissionList *, s32);
extern u8 progress_flags[];
extern s32 mission_menu_option_pressed(u8 *, struct MissionMenuVars *);
extern s32 mission_menu_confirm_pressed(u8 *a0, struct MissionMenuVars *a1);
extern s32 mission_is_unlocked(struct Mission2Vars *);
extern s32 mission_second_objective_open(struct Mission2Vars *);

/* localdecomp:start func_L01_00328F00 */
extern s32 level_current_00328F00;
__asm__(".extern D_001D545C_00328F00, 16");
/* Returns non-zero when a mission is unlocked: its progress flag (pvars +4) or its table entry's
   flag at +8 is set, or it has neither condition. */
s32 mission_is_unlocked(struct Mission2Vars *mission) {
    struct MissionVars2 *pvars = mission->prev;
    struct MissionHasSecondObjectiveEntry *entry;
    s32 progress_flag;
    s32 story_flag;
    if (pvars->mission_index == 0xFF) {
        s32 flag_index = pvars->flag_index;
        if (flag_index == -1) return 1;
        return progress_flags[flag_index + level_current * 16] >> 7;
    }
    progress_flag = pvars->flag_index;
    entry = (struct MissionHasSecondObjectiveEntry *)&mission_table[pvars->mission_index];
    if (progress_flag == -1) {
        s32 story_flag2 = entry->story_flag;
        if (story_flag2 == 0) return 1;
        return story_flags[story_flag2] != 0;
    }
    if (progress_flags[progress_flag + level_current_00328F00 * 16] & 0x80) return 1;
    story_flag = entry->story_flag;
    if (story_flag != 0 && story_flags[story_flag] != 0) return 1;
    return 0;
}
/* localdecomp:end func_L01_00328F00 */

/* localdecomp:start func_L01_00328FE8 */
/*
 * Returns 1 when the mission has something that records its completion: a progress flag (pvars +8)
 * or a table entry flag.
 */
s32 mission_has_completion(struct Mission2Vars *mission) {
    MissionVars *pvars = mission->prev;
    struct MissionTable *entry;
    u8 table_index;

    if (pvars->unk_08 != -1) {
        return 1;
    }
    if (pvars->unk_53 == 0xFF) {
        return 0;
    }
    table_index = pvars->unk_53;
    entry = (struct MissionTable *)((u8 *)mission_table + table_index * 56);
    return entry->story_flag_index != 0;
}
/* localdecomp:end func_L01_00328FE8 */

/* localdecomp:start func_L01_00329038 */

/* Returns 1 when the mission is completed: its progress flag (pvars +8) or its table entry's
   completion byte is set. */
s32 mission_is_completed(struct Mission2Vars *mission) {
    MissionVars *pvars = mission->prev;
    u8 table_index;
    struct MissionTable *entry;
    if (pvars->unk_08 != -1) {
        if (progress_flags[pvars->unk_08 + level_current * 16] & 0x80) {
            return 1;
        }
    }
    if (pvars->unk_53 == 0xFF) {
        return 0;
    }
    table_index = pvars->unk_53;
    entry = (struct MissionTable *)((u8 *)mission_table + table_index * 56);
    if (entry->story_flag_index == 0) {
        return 0;
    }
    return story_flags[entry->story_flag_index] != 0;
}
/* localdecomp:end func_L01_00329038 */

/* localdecomp:start func_L01_003290D0 */
extern u8 level_progress_flags_copy[] __attribute__((section(".sdata")));
/* Returns 1 when the mission has just been completed for the first time: its completion byte is
   exactly 1, or its progress flag is set but not yet copied to `level_progress_flags_copy`. */
s32 mission_is_newly_completed(s32 mission) {
    MissionVars *pvars = ((struct Mission2Vars *)mission)->prev;
    s32 progress_flag;
    u8 table_index;
    struct MissionTable *entry;
    if (pvars->unk_53 != 255) {
        table_index = pvars->unk_53;
        entry = (struct MissionTable *)((u8 *)mission_table + table_index * 56);
        if (entry->story_flag_index != 0 && story_flags[entry->story_flag_index] == 1) return 1;
    }
    progress_flag = pvars->unk_08;
    if (progress_flag != -1 && (progress_flags[progress_flag + level_current * 16] & 128) && !(level_progress_flags_copy[progress_flag] & 128)) return 1;
    return 0;
}
/* localdecomp:end func_L01_003290D0 */

/* localdecomp:start func_L01_00329180 */

/*
 * Returns 1 when the mission has a second objective: a progress flag at pvars +0xC or a table
 * entry flag.
 */
s32 mission_has_second_objective(struct Mission2Vars *mission) {
    struct MissionVars *pvars = mission->prev;
    u8 table_index;
    struct MissionHasSecondObjectiveEntry *entry;

    if (*(s32 *)pvars->unk_0C != -1) {
        return 1;
    }
    if (pvars->unk_48[11] == 0xFF) {
        return 0;
    }
    table_index = pvars->unk_48[11];
    entry = (struct MissionHasSecondObjectiveEntry *)((u8 *)mission_table + table_index * 56);
    return entry->story_flag2 != 0;
}
/* localdecomp:end func_L01_00329180 */

/* localdecomp:start func_L01_003291D0 */
extern f32 D_L01_001DAA3C;
extern f32 mission_reward_level_scales[];
extern s32 challenge_mode_active(void);
/* Returns the mission's bolt reward (probably): the base value at pvars +0x54, scaled per level
   in challenge mode, then divided by 3 after one completion or by 10 after more (or when only
   the progress flag records it), rounded down to hundreds with a minimum of 100. */
s32 mission_reward(struct Mission2Vars *mission) {
    struct MissionVars *pvars = mission->prev;
    s32 reward = pvars->triggered;
    s32 repeat_divisor = 1;
    if (challenge_mode_active()) {
        s32 scaled = reward * (level_current == 7 && story_flags[0x7B] ? D_L01_001DAA3C : mission_reward_level_scales[level_current]);
        reward = scaled;
        if (level_current == 4) reward = scaled * 15;
    }
    if (pvars->unk_48[11] == 255 || mission_table[pvars->unk_48[11]].story_flag_index == 0) {
        s32 progress_flag = (s32)pvars->mission;
        if (progress_flag != -1) {
            if (progress_flags[progress_flag + level_current * 16] & 128) repeat_divisor = 10;
        }
    } else {
        struct MissionTable *entry = &mission_table[pvars->unk_48[11]];
        u8 times_done = story_flags[entry->story_flag_index];
        if (times_done >= 2) repeat_divisor = 10;
        else if (times_done == 1) repeat_divisor = 3;
    }
    if (repeat_divisor >= 2) {
        s32 result = reward / repeat_divisor;
        result -= result % 100;
        if (result == 0) result = 100;
        return result;
    }
    return reward;
}
/* localdecomp:end func_L01_003291D0 */

/* localdecomp:start func_L01_00329338 */
/* Returns 1 when a completed mission with a second objective has that objective still open. */
s32 mission_second_objective_open(struct Mission2Vars *mission) {
    extern s32 mission_has_completion(struct Mission2Vars *);
    extern s32 mission_has_second_objective(struct Mission2Vars *);
    extern s32 mission_is_completed(struct Mission2Vars *);
    struct MissionVars *pvars=mission->prev;
    s32 progress_flag,still_open,story_flag;
    struct MissionHasSecondObjectiveEntry *entry;
    if(!mission_has_completion(mission) || !mission_has_second_objective(mission) || !mission_is_completed(mission)) return 0;
    progress_flag=*(s32 *)pvars->unk_0C;
    still_open=1;
    if(progress_flag!=-1) {
        if(progress_flags[progress_flag+level_current*16]&0x80) still_open=0;
    }
    if(pvars->unk_48[11]==255) return still_open;
    entry=((u8 *)mission_table+pvars->unk_48[11]*56);
    story_flag=entry->story_flag2;
    if(!story_flag) return still_open;
    if(progress_flag!=-1) return still_open && story_flags[story_flag]==0;
    return story_flags[story_flag]==0;
}
/* localdecomp:end func_L01_00329338 */

/* localdecomp:start func_L01_00329438 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x6C];
    /* 0x6C */ u8 *mission;
} Mission2VarsPrev;

/* Selects the first unlocked mission of the list and stores its row. */
void mission_select_first(void *controller, struct MissionSelectFirstRecord *data) {
    s32 row = 0;
    struct Mission2Vars *mission = data->mission_4;
    while (mission != 0 && !mission_is_unlocked(mission)) {
        row++;
        mission = ((Mission2VarsPrev *)mission->prev)->mission;
    }
    data->mission_8 = mission;
    data->row = row;
}
/* localdecomp:end func_L01_00329438 */

/* localdecomp:start func_L01_003294A0 */

/* Selects the unlocked mission with id mission_id and stores its row. Returns 1 when found, else
   0. */
s32 mission_select_by_id(s32 controller, MissionList *list, s32 mission_id) {
    s32 row = 0;
    MissionListNode *mission;
    MissionListNode *pvars;

    mission = list->head;
    while (mission != 0) {
        do {
            pvars = mission->link;
        } while (0);
        if (mission_is_unlocked(mission) != 0) {
            if (*(s32 *)pvars == mission_id) {
                list->found = mission;
                list->index = row;
                return 1;
            }
        }
        do {
            mission = pvars->next;
        } while (0);
        do {
            row++;
        } while (0);
    }
    return 0;
}
/* localdecomp:end func_L01_003294A0 */

/* localdecomp:start func_L01_00329530 */
extern void mission_select_first(void *a0, struct MissionSelectFirstRecord *a1);
extern s32 mission_is_completed(struct Mission2Vars *a0);
extern s32 mission_has_completion(struct Mission2Vars *);
/* Selects the first unlocked mission that can be completed and has not been; falls back to the
   first unlocked one. */
void mission_select_unfinished(s32 controller, MissionList *list) {
    MissionListNode *mission;
    MissionListNode *pvars;
    s32 row = 0;
    mission = list->head;
    goto check;
next:
    row++;
check:
    if (mission == 0) goto fail;
    pvars = mission->link;
    if (((s32 (*)(MissionListNode *))mission_is_unlocked)(mission) == 0) {
        mission = pvars->next;
        goto next;
    }
    if (((s32 (*)(MissionListNode *))mission_has_completion)(mission) == 0) {
        mission = pvars->next;
        goto next;
    }
    if (((s32 (*)(MissionListNode *))mission_is_completed)(mission) == 0) {
        list->found = mission;
        list->index = row;
        return;
    }
    mission = pvars->next;
    goto next;
fail:
    ((void (*)(s32, MissionList *))mission_select_first)(controller, list);
}
/* localdecomp:end func_L01_00329530 */

/* localdecomp:start func_L01_003295D8 */
extern void mission_select_unfinished(s32 a, MissionList *l);
extern s32 mission_is_newly_completed(s32);
/* If the active mission has just been completed for the first time, moves the selection to the
   next unfinished mission. */
void mission_list_skip_completed(s32 controller, MissionActiveData *data) {
    if (data->mission != 0 && ((s32 (*)(s32))mission_has_completion)(data->mission) && mission_is_newly_completed(data->mission)) {
        ((void (*)(s32, MissionActiveData *))mission_select_unfinished)(controller, data);
    }
}
/* localdecomp:end func_L01_003295D8 */

/* localdecomp:start func_L01_00329638 */
typedef struct {
    u8 pad[0x18];
    s32 (*check18)(u8 *);
    s32 (*check1C)(u8 *);
} MissionLinkedIface;
extern struct Pad *hero_pad;

/* Returns 1 when button 0x10 (probably triangle) is pressed, the linked moby offers its option
   (interface +0x18 or +0x1C) and the level is not 12, 18, 20, 26 or 29. */
s32 mission_menu_option_pressed(u8 *controller, struct MissionMenuVars *data) {
    extern s32 class_vtable_get(s32, s32, s32);
    MissionLinkedIface *iface;
    struct Moby *moby;
    if (data->moby_index != -1) {
        iface = (MissionLinkedIface *)class_vtable_get(0x1ADD, 0, 0x68);
        moby = moby_array + (data->moby_index << 8);
        if ((hero_pad->menu_pressed & 0x10) != 0 &&
            (iface->check18(moby) != 0 || iface->check1C(moby) != 0) &&
            level_current != 12 && level_current != 18 && level_current != 20 &&
            level_current != 26 && level_current != 29) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00329638 */

/* localdecomp:start func_L01_00329700 */
extern s32 game_mode_stacked(u8 *a0);
extern void hero_change_state(s32 a0, s32 a1);

/* Ticks the menu's three timers and returns 1 when button 0x40 (probably cross) is pressed after
   the delay at data +0x44, putting the hero into state 116 first. */
s32 mission_menu_confirm_pressed(u8 *controller, struct MissionMenuVars *data) {
    if (game_mode_stacked(controller) == 5) {
        return 0;
    }
    if (hero_state[0] != 116) {
        hero_change_state(116, 1);
    }
    ((s32 (*)(u8 *controller))timer_tick)(data->unk_48);
    ((s32 (*)(u8 *controller))timer_tick)(data->unk_4C);
    if (((s32 (*)(u8 *controller))timer_tick)(data->unk_44) != 0 && (hero_pad->menu_pressed & PAD_CONFIRM)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00329700 */

/* localdecomp:start func_L01_00329780 */
extern void challenge_message_update(s32);
/* Draw callback: for a moby in state 7, calls `challenge_message_update`(0) and returns 1. */
s32 mission_controller_draw(struct Moby *moby) {
    if (moby->state == 7) {
        challenge_message_update(0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00329780 */

/* localdecomp:start func_L01_003297B0 */

/* Returns 1 when the moby is hidden: mode flag 2 and state 0xFD. */
s32 moby_is_hidden(struct Moby *moby) {
    if (!(moby->mode_flags & 2)) return 0;
    ((void (*)(void))moby_pool_link)();
    return moby->state == 0xFD;
}
/* localdecomp:end func_L01_003297B0 */

/* localdecomp:start func_L01_003297F8 */
/* Returns the moby's radar marker kind (probably): the override at pool link +0xD, else 0 when
   its health is 0 or less, else 2. */
s32 mission_marker_kind_or_2(struct Moby *moby) {
    u8 *link = ((u8 * (*)(void *))moby_pool_link)(moby);
    f32 *health;
    if (link[13] != 255) {
        return link[13];
    }
    health = ((f32 * (*)(void *))moby_damage_record)(moby);
    if (health == 0) {
        return 2;
    }
    if (*health <= 0.0f) {
        return 0;
    }
    return 2;
}
/* localdecomp:end func_L01_003297F8 */

/* localdecomp:start func_L01_00329860 */
/* Returns the moby's radar marker kind (probably): the override at pool link +0xD, else 0 when
   its health is 0 or less, else 1. */
s32 mission_marker_kind_or_1(struct Moby *moby) {
    u8 *link = ((u8 * (*)(void *))moby_pool_link)(moby);
    f32 *health;
    if (link[13] != 255) {
        return link[13];
    }
    health = ((f32 * (*)(void *))moby_damage_record)(moby);
    if (health == 0) {
        return 1;
    }
    if (*health <= 0.0f) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00329860 */
