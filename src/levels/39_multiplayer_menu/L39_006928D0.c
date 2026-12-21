#include "common.h"

/* localdecomp:start func_L39_006928D0 */
/*
 * Decides where the CHALLENGES screen goes on Triangle: returns 0 if the clan record is busy;
 * otherwise asks for screen 8 (CLAN) when the player has no clan (+0 is -1) and screen 6 (clan
 * members) when there is one, and returns 1.
 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} S_006928D0_inner;

typedef struct {
    char pad[0x38];
    S_006928D0_inner *f38;
} S_006928D0_outer;

typedef struct {
    char pad[0x284];
    s32 f284;
} S_006928D0_slot;

extern S_006928D0_outer *D_L39_0024D760;
extern S_006928D0_slot *D_001DC204_sda;

s32 func_L39_006928D0(void)
{
    S_006928D0_inner *inner = D_L39_0024D760->f38;
    s32 result = 0;

    if (inner->f34 == 0) {
        if (inner->f0 == -1) {
            D_001DC204_sda->f284 = 8;
            result = 1;
        } else {
            D_001DC204_sda->f284 = 6;
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006928D0 */

/* localdecomp:start func_L39_00692918 */
/*
 * mp_challenges_list_a_refresh: Refreshes the first challenge list of the CHALLENGES screen
 * (screen 5, vtable D_L39_0047C968): copies the challenger names (func_L39_005958F8) and
 * details from the lobby data into the list widget when the data changed, and updates the
 * buttons (func_L39_00692C38).
 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ u8 pad24[0x19C];
    /* 0x1C0 */ s32 unk1C0;
} Item_00692918;

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 count;
    /* 0x8 */ Item_00692918 **items;
} List_00692918;

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ u8 pad4[0x4D8];
    /* 0x4DC */ u8 unk4DC;
    /* 0x4E0 */ s32 unk4E0;
    /* 0x4E4 */ u8 unk4E4;
    /* 0x4E8 */ s32 unk4E8;
    /* 0x4EC */ s32 unk4EC;
    /* 0x4F0 */ s32 unk4F0;
    /* 0x4F4 */ List_00692918 lists[1];
} Net_00692918;

typedef struct Widget_00692918 Widget_00692918;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*unk1C)(Widget_00692918 *, s32, s32);
    /* 0x20 */ u8 pad20[0x4C];
    /* 0x6C */ void (*unk6C)(Widget_00692918 *, s32, char **);
    /* 0x70 */ u8 pad70[0x18];
    /* 0x88 */ void (*unk88)(Widget_00692918 *, s32);
    /* 0x8C */ s32 (*unk8C)(Widget_00692918 *);
} WidgetVtbl_00692918;

struct Widget_00692918 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0x58];
    /* 0x60 */ WidgetVtbl_00692918 *vtbl;
};

typedef struct {
    /* 0x000 */ u8 pad0[0x110];
    /* 0x110 */ Widget_00692918 *unk110;
    /* 0x114 */ u8 pad114[0x2A8 - 0x114];
    /* 0x2A8 */ s32 unk2A8;
    /* 0x2AC */ u8 unk2AC;
    /* 0x2AD */ u8 unk2AD;
    /* 0x2B0 */ s32 unk2B0;
    /* 0x2B4 */ s32 unk2B4[16];
    /* 0x2F4 */ char unk2F4[16][0x20];
    /* 0x4F4 */ u8 pad4F4[5];
    /* 0x4F9 */ u8 unk4F9;
    /* 0x4FA */ u8 pad4FA[0x745 - 0x4FA];
    /* 0x745 */ u8 unk745;
} S_00692918;

/* No prototypes: func_L39_00692C38, later in the file, declares both with its own Net type. */
extern void func_L39_006D2500();
extern char *func_L39_006D31B8();
extern void *func_001206F4(void *, void *);
extern s32 func_00120884(char *);
extern void func_L39_005958F8(char *, char *, s32);

void func_L39_00692918(S_00692918 *menu) {
    char *names[16];
    char bufs[16][0x50];
    Net_00692918 *net = (Net_00692918 *)D_L39_0024D760->f38;
    List_00692918 *list;
    /* Dead initialiser: count is set again from list->count below before anything reads it. Jump turns
     * the ?: into `count = 0; if (net->unk4E8 != 0) count = net->unk4F0;` (the load may trap, so no
     * conditional set) and flow deletes both stores, so retail keeps no trace of it, but the test's branch
     * stays until flow2 with nothing left to skip. Its load (->unk4E8, read nowhere else) lives one insn:
     * local-alloc takes it first and, for -fschedule-insns2, keeps $v0 for it from the insn before, the
     * ->f38 load, where D_L39_0024D760's value dies; that value then gets $v1, as in retail. Flow2 deletes
     * the branch (its only successor is the next block) and the load but keeps the label, so sched2
     * schedules the saves with the ->f38 load apart from the unk2AC test (lbu, li 1), as in retail; jump2
     * then deletes the label and reorg fills the bne delay slot with the ->f38 load, which `li $v0,1` no
     * longer blocks. Without the test: 11 (the saves schedule as in func_L39_00692C38); an empty do-while
     * gives the same two blocks but its loop note aligns the next label (one nop); a test without a load
     * (net != 0): 6, D_L39_0024D760 in $v0. Precedent: func_L05_0032A4D8 (src/levels/shared/L05_0032A4D8.c,
     * `f32 sp = (f < 20.0f) ? f : 20.0f;`, a dead ?: initialiser whose branch and compare go after
     * reload), after rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c. */
    /* FAKEMATCH: dead ?: initialiser of count (overwritten before any read); its test and load steer register choice and the sched2 block split of the prologue, then flow2 deletes them */
    s32 count = (net->unk4E8 != 0) ? net->unk4F0 : 0;
    s32 cur;
    s32 sel;
    s32 i;
    s32 j;
    s32 old;
    s32 id;

    if (menu->unk2AC == 1) {
        if (net->unk4E4 != 0) {
            return;
        }
        if (menu->unk2AD == 0 && menu->unk4F9 == 0 && menu->unk745 == 0) {
            func_L39_006D2500(net, 0, 0);
            menu->unk2AD = 1;
            menu->unk2A8 = net->unk4EC;
            menu->unk2AC = 0;
        }
    }
    if (net->unk4E4 != 0) {
        return;
    }
    if (menu->unk2AD == 0) {
        return;
    }
    if (net->unk4EC == menu->unk2A8) {
        return;
    }
    list = 0;
    if (net->unk4DC != 0 && net->unk4E0 >= 0) {
        list = &net->lists[net->unk4E0];
    }
    menu->unk2AD = 0;
    if (menu->unk2AC == 1 && net->unk4E4 == 0) {
        func_L39_006D2500(net, 0, 0);
        id = net->unk4EC;
        menu->unk2A8 = id;
        menu->unk2AC = 0;
    }
    if (list == 0) {
        return;
    }
    id = net->unk4EC;
    if (id == menu->unk2A8) {
        return;
    }
    cur = -1;
    menu->unk2A8 = id;
    count = list->count;
    menu->unk2B0 = 0;
    sel = 0;
    old = menu->unk110->vtbl->unk8C(menu->unk110);
    if (old != -1) {
        cur = menu->unk2B4[old];
    }
    for (i = 0; i < count && menu->unk2B0 < 16; i++) {
        Item_00692918 *item = list->items[i];
        char *name;

        if (item->unk1C == net->unk0) {
            menu->unk2B4[menu->unk2B0] = item->unk1C0;
            name = func_L39_006D31B8(net, item->unk20, item->unk20);
            func_001206F4(menu->unk2F4[menu->unk2B0], name + 0x20);
            names[menu->unk2B0] = menu->unk2F4[menu->unk2B0];
            if (cur == menu->unk2B4[menu->unk2B0]) {
                sel = menu->unk2B0;
            }
            menu->unk2B0++;
        }
    }
    for (j = 0; j < menu->unk2B0; j++) {
        func_L39_005958F8(bufs[j], names[j], func_00120884(names[j]));
        names[j] = bufs[j];
    }
    menu->unk110->vtbl->unk6C(menu->unk110, menu->unk2B0, names);
    menu->unk110->vtbl->unk88(menu->unk110, sel);
    if (menu->unk2B0 > 0) {
        if (menu->unk110->unk4 < 3) {
            menu->unk110->vtbl->unk1C(menu->unk110, 3, 0);
        }
    } else {
        if (menu->unk110->unk4 >= 3) {
            menu->unk110->vtbl->unk1C(menu->unk110, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_00692918 */

/* localdecomp:start func_L39_00692C38 */
/*
 * mp_challenges_list_b_refresh: Refreshes the second challenge list of the CHALLENGES screen
 * (screen 5, vtable D_L39_0047C968) from the lobby data, in the same way as func_L39_00692918.
 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ u8 pad24[0x19C];
    /* 0x1C0 */ s32 unk1C0;
} Item_00692C38;

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 count;
    /* 0x8 */ Item_00692C38 **items;
} List_00692C38;

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ u8 pad4[0x4D8];
    /* 0x4DC */ u8 unk4DC;
    /* 0x4E0 */ s32 unk4E0;
    /* 0x4E4 */ u8 unk4E4;
    /* 0x4E8 */ s32 unk4E8;
    /* 0x4EC */ s32 unk4EC;
    /* 0x4F0 */ s32 unk4F0;
    /* 0x4F4 */ List_00692C38 lists[1];
} Net_00692C38;

typedef struct Widget_00692C38 Widget_00692C38;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*unk1C)(Widget_00692C38 *, s32, s32);
    /* 0x20 */ u8 pad20[0x4C];
    /* 0x6C */ void (*unk6C)(Widget_00692C38 *, s32, char **);
    /* 0x70 */ u8 pad70[0x18];
    /* 0x88 */ void (*unk88)(Widget_00692C38 *, s32);
    /* 0x8C */ s32 (*unk8C)(Widget_00692C38 *);
} WidgetVtbl_00692C38;

struct Widget_00692C38 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0x58];
    /* 0x60 */ WidgetVtbl_00692C38 *vtbl;
};

typedef struct {
    /* 0x000 */ u8 pad0[0x114];
    /* 0x114 */ Widget_00692C38 *unk114;
    /* 0x118 */ u8 pad118[0x195];
    /* 0x2AD */ u8 unk2AD;
    /* 0x2AE */ u8 pad2AE[0x246];
    /* 0x4F4 */ s32 unk4F4;
    /* 0x4F8 */ u8 unk4F8;
    /* 0x4F9 */ u8 unk4F9;
    /* 0x4FC */ s32 unk4FC;
    /* 0x500 */ s32 unk500[16];
    /* 0x540 */ char unk540[16][0x20];
    /* 0x740 */ u8 pad740[5];
    /* 0x745 */ u8 unk745;
} S_00692C38;

extern void func_L39_006D2500(Net_00692C38 *, s32, s32);
extern char *func_L39_006D31B8(Net_00692C38 *, s32, s32);
extern void *func_001206F4(void *, void *);
extern s32 func_00120884(char *);
extern void func_L39_005958F8(char *, char *, s32);

void func_L39_00692C38(S_00692C38 *menu) {
    char *names[16];
    char bufs[16][0x50];
    Net_00692C38 *net = (Net_00692C38 *)D_L39_0024D760->f38;
    List_00692C38 *list;
    s32 count;
    s32 cur;
    s32 sel;
    s32 i;
    s32 j;
    s32 old;

    if (menu->unk4F8 == 1) {
        if (net->unk4E4 != 0) {
            return;
        }
        if (menu->unk2AD == 0 && menu->unk4F9 == 0 && menu->unk745 == 0) {
            func_L39_006D2500(net, 0, 0);
            menu->unk4F9 = 1;
            menu->unk4F4 = net->unk4EC;
            menu->unk4F8 = 0;
        }
    }
    if (net->unk4E4 != 0) {
        return;
    }
    if (menu->unk4F9 == 0) {
        return;
    }
    if (net->unk4EC == menu->unk4F4) {
        return;
    }
    list = 0;
    if (net->unk4DC != 0 && net->unk4E0 >= 0) {
        list = &net->lists[net->unk4E0];
    }
    menu->unk4F9 = 0;
    if (list == 0) {
        return;
    }
    if (net->unk4EC == menu->unk4F4) {
        return;
    }
    cur = -1;
    menu->unk4F4 = net->unk4EC;
    count = list->count;
    menu->unk4FC = 0;
    sel = 0;
    old = menu->unk114->vtbl->unk8C(menu->unk114);
    if (old != -1) {
        cur = menu->unk500[old];
    }
    for (i = 0; i < count && menu->unk4FC < 16; i++) {
        Item_00692C38 *item = list->items[i];
        char *name;

        if (item->unk20 == net->unk0) {
            menu->unk500[menu->unk4FC] = item->unk1C0;
            name = func_L39_006D31B8(net, item->unk1C, item->unk1C);
            func_001206F4(menu->unk540[menu->unk4FC], name + 0x20);
            names[menu->unk4FC] = menu->unk540[menu->unk4FC];
            if (cur == menu->unk500[menu->unk4FC]) {
                sel = menu->unk4FC;
            }
            menu->unk4FC++;
        }
    }
    for (j = 0; j < menu->unk4FC; j++) {
        func_L39_005958F8(bufs[j], names[j], func_00120884(names[j]));
        names[j] = bufs[j];
    }
    menu->unk114->vtbl->unk6C(menu->unk114, menu->unk4FC, names);
    menu->unk114->vtbl->unk88(menu->unk114, sel);
    if (menu->unk4FC > 0) {
        if (menu->unk114->unk4 < 3) {
            menu->unk114->vtbl->unk1C(menu->unk114, 3, 0);
        }
    } else {
        if (menu->unk114->unk4 >= 3) {
            menu->unk114->vtbl->unk1C(menu->unk114, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_00692C38 */

/* localdecomp:start func_L39_00692F20 */
/*
 * mp_challenges_list_c_refresh: Refreshes the third challenge list of the CHALLENGES screen
 * (screen 5, vtable D_L39_0047C968) from the lobby data, in the same way as func_L39_00692918.
 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct S_00692F20_item {
    char pad0[0x1C];
    s32 f1C;
    s32 f20;
    char pad24[0x19C];
    s32 f1C0;
} S_00692F20_item;

typedef struct S_00692F20_entry {
    s32 f0;
    s32 f4;
    S_00692F20_item **f8;
} S_00692F20_entry;

typedef struct S_00692F20_mgr {
    s32 f0;
    char pad4[0x4D8];
    u8 f4DC;
    s32 f4E0;
    u8 f4E4;
    s32 f4E8;
    s32 f4EC;
    s32 f4F0;
    S_00692F20_entry f4F4[1];
} S_00692F20_mgr;

typedef struct S_00692F20_info {
    char pad0[0x20];
    char f20[0x20];
    s32 f40;
    char f44[0x20];
} S_00692F20_info;

typedef struct S_00692F20_list S_00692F20_list;

typedef struct S_00692F20_vt {
    char pad0[0x1C];
    void (*f1C)(S_00692F20_list *, s32, s32);
    char pad20[0x4C];
    void (*f6C)(S_00692F20_list *, s32, char **);
    char pad70[0x18];
    void (*f88)(S_00692F20_list *, s32);
    s32 (*f8C)(S_00692F20_list *);
} S_00692F20_vt;

struct S_00692F20_list {
    s32 f0;
    s32 f4;
    char pad8[0x58];
    S_00692F20_vt *f60;
};

typedef struct S_00692F20_self {
    char pad0[0x118];
    S_00692F20_list *f118;
    char pad11C[0x191];
    u8 f2AD;
    char pad2AE[0x24B];
    u8 f4F9;
    char pad4FA[0x246];
    s32 f740;
    u8 f744;
    u8 f745;
    s32 f748;
    s32 f74C[16];
    char f78C[16][0xC8];
    u8 f140C[16];
    s32 f141C[16];
    s32 f145C[16];
    char f149C[16][0x20];
} S_00692F20_self;

extern void func_L39_006D2500(Net_00692C38 *, s32, s32);
extern char *func_L39_006D31B8(Net_00692C38 *, s32, s32);
extern void *func_001206F4(void *, void *);
extern s32 func_00120884(char *);
extern void func_L39_005958F8(char *, char *, s32);

void func_L39_00692F20(S_00692F20_self *menu)
{
    char *names[16];
    char bufs[16][0x50];
    S_00692F20_mgr *m = (S_00692F20_mgr *)D_L39_0024D760->f38;
    S_00692F20_entry *entry;
    s32 sel;
    s32 selIdx;
    s32 i;
    s32 r;
    s32 j;
    s32 id;

    if (menu->f744 == 1) {
        if (m->f4E4) {
            return;
        }
        if (!menu->f2AD && !menu->f4F9 && !menu->f745) {
            func_L39_006D2500((Net_00692C38 *)m, 0, 1);
            menu->f745 = 1;
            id = m->f4EC;
            menu->f744 = 0;
            menu->f740 = id;
        }
    }
    if (m->f4E4 == 0 && menu->f745 != 0 && m->f4EC != menu->f740) {
        entry = 0;
        if (m->f4DC && m->f4E0 >= 0) {
            entry = &m->f4F4[m->f4E0];
        }
        menu->f745 = 0;
        if (entry && m->f4EC != menu->f740) {
            menu->f740 = m->f4EC;
            menu->f748 = entry->f4;
            if (menu->f748 > 16) {
                menu->f748 = 16;
            }
            sel = -1;
            selIdx = 0;
            r = menu->f118->f60->f8C(menu->f118);
            if (r != -1) {
                sel = menu->f74C[r];
            }
            for (i = 0; i < menu->f748; i++) {
                S_00692F20_item *p = entry->f8[i];
                S_00692F20_info *info;

                menu->f74C[i] = p->f1C0;
                if (p->f20 == m->f0) {
                    info = (S_00692F20_info *)func_L39_006D31B8((Net_00692C38 *)m, p->f1C, p->f1C);
                    func_001206F4(menu->f78C[i], info->f20);
                    menu->f140C[i] = 0;
                    names[i] = menu->f78C[i];
                    menu->f145C[i] = info->f40;
                    func_001206F4(menu->f149C[i], info->f44);
                } else {
                    info = (S_00692F20_info *)func_L39_006D31B8((Net_00692C38 *)m, p->f20, p->f20);
                    func_001206F4(menu->f78C[i], info->f20);
                    names[i] = menu->f78C[i];
                    menu->f140C[i] = 1;
                    menu->f141C[i] = p->f20;
                    menu->f145C[i] = info->f40;
                    func_001206F4(menu->f149C[i], info->f44);
                }
                if (sel == menu->f74C[i]) {
                    selIdx = i;
                }
            }
            for (j = 0; j < menu->f748; j++) {
                func_L39_005958F8(bufs[j], names[j], func_00120884(names[j]));
                names[j] = bufs[j];
            }
            menu->f118->f60->f6C(menu->f118, menu->f748, names);
            menu->f118->f60->f88(menu->f118, selIdx);
            if (menu->f748 > 0) {
                if (menu->f118->f4 < 3) {
                    menu->f118->f60->f1C(menu->f118, 3, 0);
                }
            } else {
                if (menu->f118->f4 >= 3) {
                    menu->f118->f60->f1C(menu->f118, 2, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00692F20 */

LINKER_REMNANT("asm/levels", func_L39_006932C8);
