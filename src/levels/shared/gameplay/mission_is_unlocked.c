#include "common.h"

typedef struct {
    u8 pad0[0x120];
    s32 x120[16];
    s32 x160[16];
    u8 pad1[0x140];
    u16 x2E0[16];
    u8 x300[16][3];
} S_324F38;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[12];
    void (*fn)(u8 *);
} Vt003254A8;
typedef void (*Func00325CE8Cb)(void *, s32, s32);
typedef struct {
    u8 pad0[8];
    s32 (*check)(s32);
} VT_00325E48;
typedef struct {
    s32 unk0;
    s32 next;
} Node_00325E48;
typedef struct {
    u8 pad0[352];
    VT_00325E48 *vt[16];
    s32 free[32];
    s32 count[16];
    s32 stamp[16];
    s32 head[16];
} S_00325E48;
typedef struct { u8 p0[0x86]; s16 h86; } P_00325F68;
typedef struct { u8 p0[0x14]; f32 f14; u8 p18[0x50 - 0x18]; P_00325F68 *p50; } S_00325F68;
typedef struct { u8 p0[0x70]; s32 w70; } A_00325F68;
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
} S_001CCFD0;
typedef struct {
    s32 w0;
    u8 pad4[32];
    s32 w36;
} S_002E5F70;
typedef struct {
    u8 pad0[132];
    s32 w132;
    s32 w136;
    s32 w140;
    s32 arr144[16];
    s32 arr208[16];
} Obj_003260C8;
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
typedef struct Node_003290D8 {
    u8 pad[104];
    struct Node_003290D8 *link;
    struct Node_003290D8 *next;
} Node_003290D8;
typedef struct {
    s32 pad0;
    Node_003290D8 *head;
    Node_003290D8 *found;
    s32 index;
} List_003290D8;
typedef struct { u8 pad[0x30]; s32 x30; } O_329180;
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
} Obj_00329E70;
typedef int s128_329AA8 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x20];
    s32 (*fn20)(u8 *);
} Vt_00327608;

typedef struct {
    u8 p0[0x14];
    s32 index;
    s32 w18;
} Vars_00327678;
typedef struct {
    u8 p0[0x68];
    Vars_00327678 *vars;
} Obj_00327678;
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
} L_00329038;
typedef struct {
    u8 p0[12];
    s32 w12;
    u8 p16[40];
} E_00329038;

/* declared by functions of L01_003241A0.c, which this file was cut from */
extern u8 *D_L01_001E001C;
extern s32 D_001D545C;
extern E_00329038 D_L01_002AEA10[];
extern s32 func_L01_0043B568(s32, s32, s32);
extern s32 func_L01_00449050(void *);
extern u8 *func_00382348(void *);
extern s32 func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern u8 D_001426E0[];
extern void func_L01_003295D8(s32 x, O_329180 *o);
extern void func_L01_005003D0(s32, s32);
extern s32 D_001A71A4[];
extern void func_0038CAD0(s32 *);
extern s32 func_L01_003294A0(s32 a, List_003290D8 *l, s32 key);
extern s32 func_L01_003294A0(s32, List_003290D8 *, s32);
extern u8 D_001BBC40[];
extern s32 func_L01_00329638(u8 *, u8 *);
extern s32 func_L01_00329700(u8 *a0, u8 *a1);
extern s32 func_L01_00328F00(u8 *);
extern s32 func_L01_00329338(u8 *);

/* localdecomp:start func_L01_00328F00 */
extern s32 D_001D545C;
extern s32 D_001D545C_00328F00;
__asm__(".extern D_001D545C_00328F00, 16");
extern u8 D_001BBC40[];
extern u8 D_001426E0[];
extern E_00329038 D_L01_002AEA10[];
/* Returns non-zero when a mission is unlocked: its progress flag (pvars +4) or its table entry's
   flag at +8 is set, or it has neither condition. */
s32 func_L01_00328F00(u8 *mission) {
    u8 *pvars = *(u8 **)(mission + 0x68);
    u8 *entry;
    s32 progress_flag;
    s32 story_flag;
    if (pvars[0x53] == 0xFF) {
        s32 flag_index = *(s32 *)(pvars + 4);
        if (flag_index == -1) return 1;
        return D_001BBC40[flag_index + D_001D545C * 16] >> 7;
    }
    progress_flag = *(s32 *)(pvars + 4);
    entry = (u8 *)&D_L01_002AEA10[pvars[0x53]];
    if (progress_flag == -1) {
        s32 story_flag2 = *(s32 *)(entry + 8);
        if (story_flag2 == 0) return 1;
        return D_001426E0[story_flag2] != 0;
    }
    if (D_001BBC40[progress_flag + D_001D545C_00328F00 * 16] & 0x80) return 1;
    story_flag = *(s32 *)(entry + 8);
    if (story_flag != 0 && D_001426E0[story_flag] != 0) return 1;
    return 0;
}
/* localdecomp:end func_L01_00328F00 */

/* localdecomp:start func_L01_00328FE8 */
/* Returns 1 when the mission has something that records its completion: a progress flag (pvars
   +8) or a table entry flag at +0xC. */
s32 func_L01_00328FE8(u8 *mission) {
    L_00329038 *pvars = *(L_00329038 **)(mission + 0x68);
    E_00329038 *entry;
    u8 table_index;

    if (pvars->w8 != -1) {
        return 1;
    }
    if (pvars->b53 == 0xFF) {
        return 0;
    }
    table_index = pvars->b53;
    entry = (E_00329038 *)((u8 *)D_L01_002AEA10 + table_index * 56);
    return entry->w12 != 0;
}
/* localdecomp:end func_L01_00328FE8 */

/* localdecomp:start func_L01_00329038 */
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern E_00329038 D_L01_002AEA10[];
extern u8 D_001426E0[];

/* Returns 1 when the mission is completed: its progress flag (pvars +8) or its table entry's
   completion byte is set. */
s32 func_L01_00329038(u8 *mission) {
    L_00329038 *pvars = *(L_00329038 **)(mission + 0x68);
    u8 table_index;
    E_00329038 *entry;
    if (pvars->w8 != -1) {
        if (D_001BBC40[pvars->w8 + D_001D545C * 16] & 0x80) {
            return 1;
        }
    }
    if (pvars->b53 == 0xFF) {
        return 0;
    }
    table_index = pvars->b53;
    entry = (E_00329038 *)((u8 *)D_L01_002AEA10 + table_index * 56);
    if (entry->w12 == 0) {
        return 0;
    }
    return D_001426E0[entry->w12] != 0;
}
/* localdecomp:end func_L01_00329038 */

/* localdecomp:start func_L01_003290D0 */
extern s32 D_001D545C;
extern E_00329038 D_L01_002AEA10[];
extern u8 D_001426E0[];
extern u8 D_001BBC40[];
extern u8 D_L01_001DFE80[] __attribute__((section(".sdata")));
/* Returns 1 when the mission has just been completed for the first time: its completion byte is
   exactly 1, or its progress flag is set but not yet copied to D_L01_001DFE80. */
s32 func_L01_003290D0(s32 mission) {
    L_00329038 *pvars = *(L_00329038 **)((u8 *)mission + 0x68);
    s32 progress_flag;
    u8 table_index;
    E_00329038 *entry;
    if (pvars->b53 != 255) {
        table_index = pvars->b53;
        entry = (E_00329038 *)((u8 *)D_L01_002AEA10 + table_index * 56);
        if (entry->w12 != 0 && D_001426E0[entry->w12] == 1) return 1;
    }
    progress_flag = pvars->w8;
    if (progress_flag != -1 && (D_001BBC40[progress_flag + D_001D545C * 16] & 128) && !(D_L01_001DFE80[progress_flag] & 128)) return 1;
    return 0;
}
/* localdecomp:end func_L01_003290D0 */

/* localdecomp:start func_L01_00329180 */
extern E_00329038 D_L01_002AEA10[];

/* Returns 1 when the mission has a second objective: a progress flag at pvars +0xC or a table
   entry flag at +0x10. */
s32 func_L01_00329180(u8 *mission) {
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
    entry = (u8 *)D_L01_002AEA10 + table_index * 56;
    return *(s32 *)(entry + 0x10) != 0;
}
/* localdecomp:end func_L01_00329180 */

/* localdecomp:start func_L01_003291D0 */
extern s32 D_001D545C;
extern f32 D_L01_001DAA3C;
extern u8 D_001426E0[];
extern f32 D_L01_002F17E0[];
extern u8 D_001BBC40[];
extern E_00329038 D_L01_002AEA10[];
extern s32 func_L01_0041A4F0(void);
/* Returns the mission's bolt reward (probably): the base value at pvars +0x54, scaled per level
   in challenge mode, then divided by 3 after one completion or by 10 after more (or when only
   the progress flag records it), rounded down to hundreds with a minimum of 100. */
s32 func_L01_003291D0(u8 *mission) {
    u8 *pvars = *(u8 **)(mission + 0x68);
    s32 reward = *(s32 *)(pvars + 0x54);
    s32 repeat_divisor = 1;
    if (func_L01_0041A4F0()) {
        s32 scaled = reward * (D_001D545C == 7 && D_001426E0[0x7B] ? D_L01_001DAA3C : D_L01_002F17E0[D_001D545C]);
        reward = scaled;
        if (D_001D545C == 4) reward = scaled * 15;
    }
    if (pvars[0x53] == 255 || D_L01_002AEA10[pvars[0x53]].w12 == 0) {
        s32 progress_flag = *(s32 *)(pvars + 8);
        if (progress_flag != -1) {
            if (D_001BBC40[progress_flag + D_001D545C * 16] & 128) repeat_divisor = 10;
        }
    } else {
        E_00329038 *entry = &D_L01_002AEA10[pvars[0x53]];
        u8 times_done = D_001426E0[entry->w12];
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
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 D_001426E0[];
extern E_00329038 D_L01_002AEA10[];
/* Returns 1 when a completed mission with a second objective has that objective still open. */
s32 func_L01_00329338(u8 *mission) {
    extern s32 func_L01_00328FE8(u8 *);
    extern s32 func_L01_00329180(u8 *);
    extern s32 func_L01_00329038(u8 *);
    u8 *pvars=*(u8 **)(mission+0x68);
    s32 progress_flag,still_open,story_flag;
    u8 *entry;
    if(!func_L01_00328FE8(mission) || !func_L01_00329180(mission) || !func_L01_00329038(mission)) return 0;
    progress_flag=*(s32 *)(pvars+0xC);
    still_open=1;
    if(progress_flag!=-1) {
        if(D_001BBC40[progress_flag+D_001D545C*16]&0x80) still_open=0;
    }
    if(pvars[0x53]==255) return still_open;
    entry=(u8 *)D_L01_002AEA10+pvars[0x53]*56;
    story_flag=*(s32 *)(entry+0x10);
    if(!story_flag) return still_open;
    if(progress_flag!=-1) return still_open && D_001426E0[story_flag]==0;
    return D_001426E0[story_flag]==0;
}
/* localdecomp:end func_L01_00329338 */

/* localdecomp:start func_L01_00329438 */
extern s32 func_L01_00328F00(u8 *);
/* Selects the first unlocked mission of the list and stores its row. */
void func_L01_00329438(void *controller, u8 *data) {
    s32 row = 0;
    u8 *mission = *(u8 **)(data + 4);
    while (mission != 0 && !func_L01_00328F00(mission)) {
        row++;
        mission = *(u8 **)(*(u8 **)(mission + 104) + 108);
    }
    *(u8 **)(data + 8) = mission;
    *(s32 *)(data + 12) = row;
}
/* localdecomp:end func_L01_00329438 */

/* localdecomp:start func_L01_003294A0 */
extern s32 func_L01_00328F00(u8 *);

/* Selects the unlocked mission with id mission_id and stores its row. Returns 1 when found, else
   0. */
s32 func_L01_003294A0(s32 controller, List_003290D8 *list, s32 mission_id) {
    s32 row = 0;
    Node_003290D8 *mission;
    Node_003290D8 *pvars;

    mission = list->head;
    while (mission != 0) {
        do {
            pvars = mission->link;
        } while (0);
        if (func_L01_00328F00((u8 *)mission) != 0) {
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
extern void func_L01_00329438(void *a0, u8 *a1);
extern s32 func_L01_00329038(u8 *a0);
extern s32 func_L01_00328FE8(u8 *);
extern s32 func_L01_00328F00(u8 *);
/* Selects the first unlocked mission that can be completed and has not been; falls back to the
   first unlocked one. */
void func_L01_00329530(s32 controller, List_003290D8 *list) {
    Node_003290D8 *mission;
    Node_003290D8 *pvars;
    s32 row = 0;
    mission = list->head;
    goto check;
next:
    row++;
check:
    if (mission == 0) goto fail;
    pvars = mission->link;
    if (((s32 (*)(Node_003290D8 *))func_L01_00328F00)(mission) == 0) {
        mission = pvars->next;
        goto next;
    }
    if (((s32 (*)(Node_003290D8 *))func_L01_00328FE8)(mission) == 0) {
        mission = pvars->next;
        goto next;
    }
    if (((s32 (*)(Node_003290D8 *))func_L01_00329038)(mission) == 0) {
        list->found = mission;
        list->index = row;
        return;
    }
    mission = pvars->next;
    goto next;
fail:
    ((void (*)(s32, List_003290D8 *))func_L01_00329438)(controller, list);
}
/* localdecomp:end func_L01_00329530 */

/* localdecomp:start func_L01_003295D8 */
extern void func_L01_00329530(s32 a, List_003290D8 *l);
extern s32 func_L01_00328FE8(u8 *);
extern s32 func_L01_003290D0(s32);
/* If the active mission has just been completed for the first time, moves the selection to the
   next unfinished mission. */
void func_L01_003295D8(s32 controller, O_329180 *data) {
    if (data->x30 != 0 && ((s32 (*)(s32))func_L01_00328FE8)(data->x30) && func_L01_003290D0(data->x30)) {
        ((void (*)(s32, O_329180 *))func_L01_00329530)(controller, data);
    }
}
/* localdecomp:end func_L01_003295D8 */

/* localdecomp:start func_L01_00329638 */
typedef struct {
    u8 pad[0x18];
    s32 (*check18)(u8 *);
    s32 (*check1C)(u8 *);
} Iface_00329638;
extern u8 *D_001D52FC;
extern u8 *D_L01_001E001C;
extern s32 D_001D545C;

/* Returns 1 when button 0x10 (probably triangle) is pressed, the linked moby offers its option
   (interface +0x18 or +0x1C) and the level is not 12, 18, 20, 26 or 29. */
s32 func_L01_00329638(u8 *controller, u8 *data) {
    extern s32 func_L01_0043B568(s32, s32, s32);
    Iface_00329638 *iface;
    u8 *moby;
    if (*(s32 *)(data + 0x14) != -1) {
        iface = (Iface_00329638 *)func_L01_0043B568(0x1ADD, 0, 0x68);
        moby = D_L01_001E001C + (*(s32 *)(data + 0x14) << 8);
        if ((*(s32 *)(D_001D52FC + 0x1C4) & 0x10) != 0 &&
            (iface->check18(moby) != 0 || iface->check1C(moby) != 0) &&
            D_001D545C != 12 && D_001D545C != 18 && D_001D545C != 20 &&
            D_001D545C != 26 && D_001D545C != 29) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00329638 */

/* localdecomp:start func_L01_00329700 */
extern void func_0038CAD0(s32 *);
extern s32 D_001A71A4[];
extern u8 *D_001D52FC;
extern s32 func_L01_0045A6F0(u8 *a0);
extern void func_L01_005003D0(s32 a0, s32 a1);

/* Ticks the menu's three timers and returns 1 when button 0x40 (probably cross) is pressed after
   the delay at data +0x44, putting the hero into state 116 first. */
s32 func_L01_00329700(u8 *controller, u8 *data) {
    if (func_L01_0045A6F0(controller) == 5) {
        return 0;
    }
    if (D_001A71A4[0] != 116) {
        func_L01_005003D0(116, 1);
    }
    ((s32 (*)(u8 *controller))func_0038CAD0)(data + 72);
    ((s32 (*)(u8 *controller))func_0038CAD0)(data + 76);
    if (((s32 (*)(u8 *controller))func_0038CAD0)(data + 68) != 0 && (*(s32 *)(D_001D52FC + 452) & 0x40)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00329700 */

/* localdecomp:start func_L01_00329780 */
extern void func_L01_003B4718(s32);
/* Draw callback: for a moby in state 7, calls func_L01_003B4718(0) and returns 1. */
s32 func_L01_00329780(u8 *moby) {
    if (moby[32] == 7) {
        func_L01_003B4718(0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00329780 */

/* localdecomp:start func_L01_003297B0 */
extern s32 func_L01_00449050(void *);

/* Returns 1 when the moby is hidden: mode flag 2 and state 0xFD. */
s32 func_L01_003297B0(M_329358 *moby) {
    if (!(moby->h34 & 2)) return 0;
    ((void (*)(void))func_L01_00449050)();
    return moby->b20 == 0xFD;
}
/* localdecomp:end func_L01_003297B0 */

/* localdecomp:start func_L01_003297F8 */
extern u8 *func_00382348(void *);
extern s32 func_L01_00449050(void *);
/* Returns the moby's radar marker kind (probably): the override at pool link +0xD, else 0 when
   its health is 0 or less, else 2. */
s32 func_L01_003297F8(void *moby) {
    u8 *link = ((u8 * (*)(void *))func_L01_00449050)(moby);
    f32 *health;
    if (link[13] != 255) {
        return link[13];
    }
    health = ((f32 * (*)(void *))func_00382348)(moby);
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
extern u8 *func_00382348(void *);
extern s32 func_L01_00449050(void *);
/* Returns the moby's radar marker kind (probably): the override at pool link +0xD, else 0 when
   its health is 0 or less, else 1. */
s32 func_L01_00329860(void *moby) {
    u8 *link = ((u8 * (*)(void *))func_L01_00449050)(moby);
    f32 *health;
    if (link[13] != 255) {
        return link[13];
    }
    health = ((f32 * (*)(void *))func_00382348)(moby);
    if (health == 0) {
        return 1;
    }
    if (*health <= 0.0f) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00329860 */
