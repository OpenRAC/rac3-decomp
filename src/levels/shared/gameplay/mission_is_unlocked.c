#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/mission_is_unlocked.h"

typedef struct {
    u8 pad0[0x120];
    s32 x120[16];
    s32 x160[16];
    u8 pad1[0x140];
    u16 x2E0[16];
    u8 x300[16][3];
} MissionPoolStats;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[12];
    void (*fn)(u8 *);
} Vt003254A8;
typedef void (*Func00325CE8Cb)(void *, s32, s32);
typedef struct {
    u8 pad0[8];
    s32 (*check)(s32);
} EnemyClassVtable;
typedef struct {
    s32 unk0;
    s32 next;
} EnemyPoolLink;
typedef struct {
    u8 pad0[352];
    EnemyClassVtable *vt[16];
    s32 free[32];
    s32 count[16];
    s32 stamp[16];
    s32 head[16];
} EnemyPools;
typedef struct { u8 p0[0x86]; s16 h86; } P_00325F68;
typedef struct { u8 p0[0x14]; f32 f14; u8 p18[0x50 - 0x18]; P_00325F68 *p50; } MissionFollowCamera;
typedef struct { u8 p0[0x70]; s32 w70; } MissionCameraVars;
typedef struct {
    u8 pad0[36];
    s32 w36;
    u8 pad28[68];
    s32 w108;
    u8 pad70[6];
    s16 h118;
    u8 pad78[28];
    s32 w148;
    s16 h152;
    u8 pad9A[4];
    s16 h158;
} SoundStreamState;
typedef struct {
    s32 w0;
    u8 pad4[32];
    s32 w36;
} HelpState;
typedef struct {
    u8 pad0[132];
    s32 w132;
    s32 w136;
    s32 w140;
    s32 arr144[16];
    s32 arr208[16];
} MissionVoiceQueue;
typedef struct { u8 p0[0x20]; u8 b20; u8 p1[3]; s32 w24; u8 p2[0xC]; u16 h34; u8 p3[0x62]; s32 w98; } M_326F30;
typedef struct {
    char pad0[0x58];
    void (*fn88)(int);
    char pad5C[0x60 - 0x5C];
    void (*fn96)(int);
} Iface;
typedef struct {
    char pad0[0x14];
    int index;
} Vars;
typedef struct {
    char pad0[0x68];
    Vars *vars;
} Obj;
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
typedef struct { u8 pad[0x30]; s32 x30; } MissionActiveData;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x13]; u16 h34; } M_329358;
typedef struct {
    int w[4];
    char pad10[0x21 - 0x10];
    unsigned char b33;
    char pad22[0xA0 - 0x22];
    unsigned char b160[4];
    int w164;
} Sub;
typedef struct {
    char pad0[0x20];
    unsigned char b32;
    char pad21[0x30 - 0x21];
    unsigned char b48;
    char pad31[0x34 - 0x31];
    unsigned short h52;
    char pad36[0x68 - 0x36];
    Sub *p104;
} DebrisMoby;
typedef int s128_329AA8 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x20];
    s32 (*fn20)(u8 *);
} Vt_00327608;

typedef struct {
    u8 p0[0x14];
    s32 index;
    s32 w18;
} MissionLinkVars;
typedef struct {
    u8 p0[0x68];
    MissionLinkVars *vars;
} MissionLinkMoby;
typedef struct {
    u8 p0[0x28];
    void (*fn)(s32, s32, s32);
} Iface_00327678;

typedef struct {
    u8 pad0[0x40];
    s32 (*fn40)(u8 *);
} Vt_00327968;

typedef struct { u8 pad0[0x14]; s32 index; s32 w18; } V_003279D8;
typedef struct { u8 pad0[0x68]; V_003279D8 *vars; } O_003279D8;
typedef struct { u8 pad0[0x44]; s32 (*fn44)(s32, s32); } I_003279D8;

typedef struct { u8 p0[0x14]; s32 index; } Vars_00327A78;
typedef struct { u8 p0[0x68]; Vars_00327A78 *vars; } Obj_00327A78;
typedef struct { u8 p0[0x48]; s32 (*fn48)(s32); } Iface_00327A78;

typedef struct {
    u8 p0[8];
    s32 w8;
    u8 p12[0x53 - 12];
    u8 b53;
} MissionVars;
typedef struct {
    u8 p0[12];
    s32 w12;
    u8 p16[40];
} MissionTableEntry;

/* declared by functions of L01_003241A0.c, which this file was cut from */
extern u8 *moby_array;
extern s32 level_current;
extern MissionTableEntry mission_table[];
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
extern s32 mission_menu_option_pressed(u8 *, u8 *);
extern s32 mission_menu_confirm_pressed(u8 *a0, u8 *a1);
extern s32 mission_is_unlocked(u8 *);
extern s32 mission_second_objective_open(u8 *);

/* localdecomp:start func_L01_00328F00 */
extern s32 level_current;
extern s32 level_current_00328F00;
__asm__(".extern D_001D545C_00328F00, 16");
extern u8 progress_flags[];
extern u8 story_flags[];
extern MissionTableEntry mission_table[];
/* Returns non-zero when a mission is unlocked: its progress flag (pvars +4) or its table entry's
   flag at +8 is set, or it has neither condition. */
s32 mission_is_unlocked(u8 *mission) {
    u8 *pvars = *(u8 **)(mission + 0x68);
    u8 *entry;
    s32 progress_flag;
    s32 story_flag;
    if (pvars[0x53] == 0xFF) {
        s32 flag_index = *(s32 *)(pvars + 4);
        if (flag_index == -1) return 1;
        return progress_flags[flag_index + level_current * 16] >> 7;
    }
    progress_flag = *(s32 *)(pvars + 4);
    entry = (u8 *)&mission_table[pvars[0x53]];
    if (progress_flag == -1) {
        s32 story_flag2 = *(s32 *)(entry + 8);
        if (story_flag2 == 0) return 1;
        return story_flags[story_flag2] != 0;
    }
    if (progress_flags[progress_flag + level_current_00328F00 * 16] & 0x80) return 1;
    story_flag = *(s32 *)(entry + 8);
    if (story_flag != 0 && story_flags[story_flag] != 0) return 1;
    return 0;
}
/* localdecomp:end func_L01_00328F00 */

/* localdecomp:start func_L01_00328FE8 */
/* Returns 1 when the mission has something that records its completion: a progress flag (pvars
   +8) or a table entry flag at +0xC. */
s32 mission_has_completion(u8 *mission) {
    MissionVars *pvars = *(MissionVars **)(mission + 0x68);
    MissionTableEntry *entry;
    u8 table_index;

    if (pvars->w8 != -1) {
        return 1;
    }
    if (pvars->b53 == 0xFF) {
        return 0;
    }
    table_index = pvars->b53;
    entry = (MissionTableEntry *)((u8 *)mission_table + table_index * 56);
    return entry->w12 != 0;
}
/* localdecomp:end func_L01_00328FE8 */

/* localdecomp:start func_L01_00329038 */
extern s32 level_current;
extern u8 progress_flags[];
extern MissionTableEntry mission_table[];
extern u8 story_flags[];

/* Returns 1 when the mission is completed: its progress flag (pvars +8) or its table entry's
   completion byte is set. */
s32 mission_is_completed(u8 *mission) {
    MissionVars *pvars = *(MissionVars **)(mission + 0x68);
    u8 table_index;
    MissionTableEntry *entry;
    if (pvars->w8 != -1) {
        if (progress_flags[pvars->w8 + level_current * 16] & 0x80) {
            return 1;
        }
    }
    if (pvars->b53 == 0xFF) {
        return 0;
    }
    table_index = pvars->b53;
    entry = (MissionTableEntry *)((u8 *)mission_table + table_index * 56);
    if (entry->w12 == 0) {
        return 0;
    }
    return story_flags[entry->w12] != 0;
}
/* localdecomp:end func_L01_00329038 */

/* localdecomp:start func_L01_003290D0 */
extern s32 level_current;
extern MissionTableEntry mission_table[];
extern u8 story_flags[];
extern u8 progress_flags[];
extern u8 level_progress_flags_copy[] __attribute__((section(".sdata")));
/* Returns 1 when the mission has just been completed for the first time: its completion byte is
   exactly 1, or its progress flag is set but not yet copied to `level_progress_flags_copy`. */
s32 mission_is_newly_completed(s32 mission) {
    MissionVars *pvars = *(MissionVars **)((u8 *)mission + 0x68);
    s32 progress_flag;
    u8 table_index;
    MissionTableEntry *entry;
    if (pvars->b53 != 255) {
        table_index = pvars->b53;
        entry = (MissionTableEntry *)((u8 *)mission_table + table_index * 56);
        if (entry->w12 != 0 && story_flags[entry->w12] == 1) return 1;
    }
    progress_flag = pvars->w8;
    if (progress_flag != -1 && (progress_flags[progress_flag + level_current * 16] & 128) && !(level_progress_flags_copy[progress_flag] & 128)) return 1;
    return 0;
}
/* localdecomp:end func_L01_003290D0 */

/* localdecomp:start func_L01_00329180 */
extern MissionTableEntry mission_table[];

/* Returns 1 when the mission has a second objective: a progress flag at pvars +0xC or a table
   entry flag at +0x10. */
s32 mission_has_second_objective(u8 *mission) {
    u8 *pvars = *(u8 **)(mission + 0x68);
    u8 table_index;
    u8 *entry;

    if (*(s32 *)(pvars + 0xC) != -1) {
        return 1;
    }
    if (pvars[0x53] == 0xFF) {
        return 0;
    }
    table_index = pvars[0x53];
    entry = (u8 *)mission_table + table_index * 56;
    return *(s32 *)(entry + 0x10) != 0;
}
/* localdecomp:end func_L01_00329180 */

/* localdecomp:start func_L01_003291D0 */
extern s32 level_current;
extern f32 D_L01_001DAA3C;
extern u8 story_flags[];
extern f32 mission_reward_level_scales[];
extern u8 progress_flags[];
extern MissionTableEntry mission_table[];
extern s32 challenge_mode_active(void);
/* Returns the mission's bolt reward (probably): the base value at pvars +0x54, scaled per level
   in challenge mode, then divided by 3 after one completion or by 10 after more (or when only
   the progress flag records it), rounded down to hundreds with a minimum of 100. */
s32 mission_reward(u8 *mission) {
    u8 *pvars = *(u8 **)(mission + 0x68);
    s32 reward = *(s32 *)(pvars + 0x54);
    s32 repeat_divisor = 1;
    if (challenge_mode_active()) {
        s32 scaled = reward * (level_current == 7 && story_flags[0x7B] ? D_L01_001DAA3C : mission_reward_level_scales[level_current]);
        reward = scaled;
        if (level_current == 4) reward = scaled * 15;
    }
    if (pvars[0x53] == 255 || mission_table[pvars[0x53]].w12 == 0) {
        s32 progress_flag = *(s32 *)(pvars + 8);
        if (progress_flag != -1) {
            if (progress_flags[progress_flag + level_current * 16] & 128) repeat_divisor = 10;
        }
    } else {
        MissionTableEntry *entry = &mission_table[pvars[0x53]];
        u8 times_done = story_flags[entry->w12];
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
extern s32 level_current;
extern u8 progress_flags[];
extern u8 story_flags[];
extern MissionTableEntry mission_table[];
/* Returns 1 when a completed mission with a second objective has that objective still open. */
s32 mission_second_objective_open(u8 *mission) {
    extern s32 mission_has_completion(u8 *);
    extern s32 mission_has_second_objective(u8 *);
    extern s32 mission_is_completed(u8 *);
    u8 *pvars=*(u8 **)(mission+0x68);
    s32 progress_flag,still_open,story_flag;
    u8 *entry;
    if(!mission_has_completion(mission) || !mission_has_second_objective(mission) || !mission_is_completed(mission)) return 0;
    progress_flag=*(s32 *)(pvars+0xC);
    still_open=1;
    if(progress_flag!=-1) {
        if(progress_flags[progress_flag+level_current*16]&0x80) still_open=0;
    }
    if(pvars[0x53]==255) return still_open;
    entry=(u8 *)mission_table+pvars[0x53]*56;
    story_flag=*(s32 *)(entry+0x10);
    if(!story_flag) return still_open;
    if(progress_flag!=-1) return still_open && story_flags[story_flag]==0;
    return story_flags[story_flag]==0;
}
/* localdecomp:end func_L01_00329338 */

/* localdecomp:start func_L01_00329438 */
extern s32 mission_is_unlocked(u8 *);
/* Selects the first unlocked mission of the list and stores its row. */
void mission_select_first(void *controller, u8 *data) {
    s32 row = 0;
    u8 *mission = *(u8 **)(data + 4);
    while (mission != 0 && !mission_is_unlocked(mission)) {
        row++;
        mission = *(u8 **)(*(u8 **)(mission + 104) + 108);
    }
    *(u8 **)(data + 8) = mission;
    *(s32 *)(data + 12) = row;
}
/* localdecomp:end func_L01_00329438 */

/* localdecomp:start func_L01_003294A0 */
extern s32 mission_is_unlocked(u8 *);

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
        if (mission_is_unlocked((u8 *)mission) != 0) {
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
extern void mission_select_first(void *a0, u8 *a1);
extern s32 mission_is_completed(u8 *a0);
extern s32 mission_has_completion(u8 *);
extern s32 mission_is_unlocked(u8 *);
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
extern s32 mission_has_completion(u8 *);
extern s32 mission_is_newly_completed(s32);
/* If the active mission has just been completed for the first time, moves the selection to the
   next unfinished mission. */
void mission_list_skip_completed(s32 controller, MissionActiveData *data) {
    if (data->x30 != 0 && ((s32 (*)(s32))mission_has_completion)(data->x30) && mission_is_newly_completed(data->x30)) {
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
extern u8 *hero_pad;
extern u8 *moby_array;
extern s32 level_current;

/* Returns 1 when button 0x10 (probably triangle) is pressed, the linked moby offers its option
   (interface +0x18 or +0x1C) and the level is not 12, 18, 20, 26 or 29. */
s32 mission_menu_option_pressed(u8 *controller, u8 *data) {
    extern s32 class_vtable_get(s32, s32, s32);
    MissionLinkedIface *iface;
    u8 *moby;
    if (*(s32 *)(data + 0x14) != -1) {
        iface = (MissionLinkedIface *)class_vtable_get(0x1ADD, 0, 0x68);
        moby = moby_array + (*(s32 *)(data + 0x14) << 8);
        if ((*(s32 *)(hero_pad + 0x1C4) & 0x10) != 0 &&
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
extern void timer_tick(s32 *);
extern s32 hero_state[];
extern u8 *hero_pad;
extern s32 game_mode_stacked(u8 *a0);
extern void hero_change_state(s32 a0, s32 a1);

/* Ticks the menu's three timers and returns 1 when button 0x40 (probably cross) is pressed after
   the delay at data +0x44, putting the hero into state 116 first. */
s32 mission_menu_confirm_pressed(u8 *controller, u8 *data) {
    if (game_mode_stacked(controller) == 5) {
        return 0;
    }
    if (hero_state[0] != 116) {
        hero_change_state(116, 1);
    }
    ((s32 (*)(u8 *controller))timer_tick)(data + 72);
    ((s32 (*)(u8 *controller))timer_tick)(data + 76);
    if (((s32 (*)(u8 *controller))timer_tick)(data + 68) != 0 && (*(s32 *)(hero_pad + 452) & 0x40)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00329700 */

/* localdecomp:start func_L01_00329780 */
extern void challenge_message_update(s32);
/* Draw callback: for a moby in state 7, calls `challenge_message_update`(0) and returns 1. */
s32 mission_controller_draw(u8 *moby) {
    if (moby[32] == 7) {
        challenge_message_update(0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00329780 */

/* localdecomp:start func_L01_003297B0 */
extern s32 moby_pool_link(void *);

/* Returns 1 when the moby is hidden: mode flag 2 and state 0xFD. */
s32 moby_is_hidden(M_329358 *moby) {
    if (!(moby->h34 & 2)) return 0;
    ((void (*)(void))moby_pool_link)();
    return moby->b20 == 0xFD;
}
/* localdecomp:end func_L01_003297B0 */

/* localdecomp:start func_L01_003297F8 */
extern u8 *moby_damage_record(void *);
extern s32 moby_pool_link(void *);
/* Returns the moby's radar marker kind (probably): the override at pool link +0xD, else 0 when
   its health is 0 or less, else 2. */
s32 func_L01_003297F8(void *moby) {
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
extern u8 *moby_damage_record(void *);
extern s32 moby_pool_link(void *);
/* Returns the moby's radar marker kind (probably): the override at pool link +0xD, else 0 when
   its health is 0 or less, else 1. */
s32 func_L01_00329860(void *moby) {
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
