#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_challenges_list_a_refresh.h"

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

extern S_006928D0_outer *mp_lobby_context;
extern S_006928D0_slot *mp_menu_manager;

s32 mp_challenges_screen_go_back(void)
{
    S_006928D0_inner *clan = mp_lobby_context->f38;
    s32 result = 0;

    if (clan->f34 == 0) {
        if (clan->f0 == -1) {
            mp_menu_manager->f284 = 8;
            result = 1;
        } else {
            mp_menu_manager->f284 = 6;
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006928D0 */

/* localdecomp:start func_L39_00692918 */
/*
 * mp_challenges_list_a_refresh: Refreshes the first challenge list of the CHALLENGES screen
 * (screen 5, vtable `mp_challenges_screen_vtable`): copies the challenger names (`text_from_utf8_n`) and
 * details from the lobby data into the list widget when the data changed, and updates the
 * buttons (`mp_challenges_list_b_refresh`).
 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ u8 pad24[0x19C];
    /* 0x1C0 */ s32 unk1C0;
} ClanChallenge;

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 count;
    /* 0x8 */ ClanChallenge **items;
} ClanChallengeList;

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ u8 pad4[0x4D8];
    /* 0x4DC */ u8 unk4DC;
    /* 0x4E0 */ s32 unk4E0;
    /* 0x4E4 */ u8 unk4E4;
    /* 0x4E8 */ s32 unk4E8;
    /* 0x4EC */ s32 unk4EC;
    /* 0x4F0 */ s32 unk4F0;
    /* 0x4F4 */ ClanChallengeList lists[1];
} ClanChallengeState;

typedef struct ChallengeListWidget ChallengeListWidget;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*unk1C)(ChallengeListWidget *, s32, s32);
    /* 0x20 */ u8 pad20[0x4C];
    /* 0x6C */ void (*unk6C)(ChallengeListWidget *, s32, char **);
    /* 0x70 */ u8 pad70[0x18];
    /* 0x88 */ void (*unk88)(ChallengeListWidget *, s32);
    /* 0x8C */ s32 (*unk8C)(ChallengeListWidget *);
} ChallengeListWidgetVtbl;

struct ChallengeListWidget {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0x58];
    /* 0x60 */ ChallengeListWidgetVtbl *vtbl;
};

typedef struct {
    /* 0x000 */ u8 pad0[0x110];
    /* 0x110 */ ChallengeListWidget *sent_list;
    /* 0x114 */ u8 pad114[0x2A8 - 0x114];
    /* 0x2A8 */ s32 sent_serial;
    /* 0x2AC */ u8 sent_dirty;
    /* 0x2AD */ u8 sent_waiting;
    /* 0x2B0 */ s32 sent_count;
    /* 0x2B4 */ s32 sent_ids[16];
    /* 0x2F4 */ char sent_names[16][0x20];
    /* 0x4F4 */ u8 pad4F4[5];
    /* 0x4F9 */ u8 unk4F9;
    /* 0x4FA */ u8 pad4FA[0x745 - 0x4FA];
    /* 0x745 */ u8 unk745;
} ChallengesSentPanel;

/* No prototypes: `mp_challenges_list_b_refresh`, later in the file, declares both with its own Net type. */
extern void mp_clan_request_challenges();
extern char *mp_clan_find_by_id();
extern void *mp_strcpy(void *, void *);
extern s32 mp_strlen(char *);
extern void text_from_utf8_n(char *, char *, s32);

void mp_challenges_list_a_refresh(ChallengesSentPanel *menu) {
    char *names[16];
    char font_names[16][0x50];
    ClanChallengeState *clan = (ClanChallengeState *)mp_lobby_context->f38;
    ClanChallengeList *list;
    /* Dead initialiser: count is set again from list->count below before anything reads it. Jump turns
     * the ?: into `count = 0; if (net->unk4E8 != 0) count = net->unk4F0;` (the load may trap, so no
     * conditional set) and flow deletes both stores, so retail keeps no trace of it, but the test's branch
     * stays until flow2 with nothing left to skip. Its load (->unk4E8, read nowhere else) lives one insn:
     * local-alloc takes it first and, for -fschedule-insns2, keeps $v0 for it from the insn before, the
     * ->f38 load, where `mp_lobby_context`'s value dies; that value then gets $v1, as in retail. Flow2 deletes
     * the branch (its only successor is the next block) and the load but keeps the label, so sched2
     * schedules the saves with the ->f38 load apart from the unk2AC test (lbu, li 1), as in retail; jump2
     * then deletes the label and reorg fills the bne delay slot with the ->f38 load, which `li $v0,1` no
     * longer blocks. Without the test: 11 (the saves schedule as in `mp_challenges_list_b_refresh`); an empty do-while
     * gives the same two blocks but its loop note aligns the next label (one nop); a test without a load
     * (net != 0): 6, `mp_lobby_context` in $v0. Precedent: `shuttle_fly_path` (src/levels/shared/L05_0032A4D8.c,
     * `f32 sp = (f < 20.0f) ? f : 20.0f;`, a dead ?: initialiser whose branch and compare go after
     * reload), after rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c. */
    /* FAKEMATCH: dead ?: initialiser of count (overwritten before any read); its test and load steer register choice and the sched2 block split of the prologue, then flow2 deletes them */
    s32 count = (clan->unk4E8 != 0) ? clan->unk4F0 : 0;
    s32 selected_id;
    s32 new_row;
    s32 i;
    s32 j;
    s32 selected_row;
    s32 serial;

    if (menu->sent_dirty == 1) {
        if (clan->unk4E4 != 0) {
            return;
        }
        if (menu->sent_waiting == 0 && menu->unk4F9 == 0 && menu->unk745 == 0) {
            mp_clan_request_challenges(clan, 0, 0);
            menu->sent_waiting = 1;
            menu->sent_serial = clan->unk4EC;
            menu->sent_dirty = 0;
        }
    }
    if (clan->unk4E4 != 0) {
        return;
    }
    if (menu->sent_waiting == 0) {
        return;
    }
    if (clan->unk4EC == menu->sent_serial) {
        return;
    }
    list = 0;
    if (clan->unk4DC != 0 && clan->unk4E0 >= 0) {
        list = &clan->lists[clan->unk4E0];
    }
    menu->sent_waiting = 0;
    if (menu->sent_dirty == 1 && clan->unk4E4 == 0) {
        mp_clan_request_challenges(clan, 0, 0);
        serial = clan->unk4EC;
        menu->sent_serial = serial;
        menu->sent_dirty = 0;
    }
    if (list == 0) {
        return;
    }
    serial = clan->unk4EC;
    if (serial == menu->sent_serial) {
        return;
    }
    selected_id = -1;
    menu->sent_serial = serial;
    count = list->count;
    menu->sent_count = 0;
    new_row = 0;
    selected_row = menu->sent_list->vtbl->unk8C(menu->sent_list);
    if (selected_row != -1) {
        selected_id = menu->sent_ids[selected_row];
    }
    for (i = 0; i < count && menu->sent_count < 16; i++) {
        ClanChallenge *item = list->items[i];
        char *name;

        if (item->unk1C == clan->unk0) {
            menu->sent_ids[menu->sent_count] = item->unk1C0;
            name = mp_clan_find_by_id(clan, item->unk20, item->unk20);
            mp_strcpy(menu->sent_names[menu->sent_count], name + 0x20);
            names[menu->sent_count] = menu->sent_names[menu->sent_count];
            if (selected_id == menu->sent_ids[menu->sent_count]) {
                new_row = menu->sent_count;
            }
            menu->sent_count++;
        }
    }
    for (j = 0; j < menu->sent_count; j++) {
        text_from_utf8_n(font_names[j], names[j], mp_strlen(names[j]));
        names[j] = font_names[j];
    }
    menu->sent_list->vtbl->unk6C(menu->sent_list, menu->sent_count, names);
    menu->sent_list->vtbl->unk88(menu->sent_list, new_row);
    if (menu->sent_count > 0) {
        if (menu->sent_list->unk4 < 3) {
            menu->sent_list->vtbl->unk1C(menu->sent_list, 3, 0);
        }
    } else {
        if (menu->sent_list->unk4 >= 3) {
            menu->sent_list->vtbl->unk1C(menu->sent_list, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_00692918 */

/* localdecomp:start func_L39_00692C38 */
/*
 * mp_challenges_list_b_refresh: Refreshes the second challenge list of the CHALLENGES screen
 * (screen 5, vtable `mp_challenges_screen_vtable`) from the lobby data, in the same way as `mp_challenges_list_a_refresh`.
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
    /* 0x114 */ Widget_00692C38 *received_list;
    /* 0x118 */ u8 pad118[0x195];
    /* 0x2AD */ u8 unk2AD;
    /* 0x2AE */ u8 pad2AE[0x246];
    /* 0x4F4 */ s32 received_serial;
    /* 0x4F8 */ u8 received_dirty;
    /* 0x4F9 */ u8 received_waiting;
    /* 0x4FC */ s32 received_count;
    /* 0x500 */ s32 received_ids[16];
    /* 0x540 */ char received_names[16][0x20];
    /* 0x740 */ u8 pad740[5];
    /* 0x745 */ u8 unk745;
} ChallengesReceivedPanel;

extern void mp_clan_request_challenges(Net_00692C38 *, s32, s32);
extern char *mp_clan_find_by_id(Net_00692C38 *, s32, s32);
extern void *mp_strcpy(void *, void *);
extern s32 mp_strlen(char *);
extern void text_from_utf8_n(char *, char *, s32);

void mp_challenges_list_b_refresh(ChallengesReceivedPanel *menu) {
    char *names[16];
    char font_names[16][0x50];
    Net_00692C38 *clan = (Net_00692C38 *)mp_lobby_context->f38;
    List_00692C38 *list;
    s32 count;
    s32 selected_id;
    s32 new_row;
    s32 i;
    s32 j;
    s32 selected_row;

    if (menu->received_dirty == 1) {
        if (clan->unk4E4 != 0) {
            return;
        }
        if (menu->unk2AD == 0 && menu->received_waiting == 0 && menu->unk745 == 0) {
            mp_clan_request_challenges(clan, 0, 0);
            menu->received_waiting = 1;
            menu->received_serial = clan->unk4EC;
            menu->received_dirty = 0;
        }
    }
    if (clan->unk4E4 != 0) {
        return;
    }
    if (menu->received_waiting == 0) {
        return;
    }
    if (clan->unk4EC == menu->received_serial) {
        return;
    }
    list = 0;
    if (clan->unk4DC != 0 && clan->unk4E0 >= 0) {
        list = &clan->lists[clan->unk4E0];
    }
    menu->received_waiting = 0;
    if (list == 0) {
        return;
    }
    if (clan->unk4EC == menu->received_serial) {
        return;
    }
    selected_id = -1;
    menu->received_serial = clan->unk4EC;
    count = list->count;
    menu->received_count = 0;
    new_row = 0;
    selected_row = menu->received_list->vtbl->unk8C(menu->received_list);
    if (selected_row != -1) {
        selected_id = menu->received_ids[selected_row];
    }
    for (i = 0; i < count && menu->received_count < 16; i++) {
        Item_00692C38 *item = list->items[i];
        char *name;

        if (item->unk20 == clan->unk0) {
            menu->received_ids[menu->received_count] = item->unk1C0;
            name = mp_clan_find_by_id(clan, item->unk1C, item->unk1C);
            mp_strcpy(menu->received_names[menu->received_count], name + 0x20);
            names[menu->received_count] = menu->received_names[menu->received_count];
            if (selected_id == menu->received_ids[menu->received_count]) {
                new_row = menu->received_count;
            }
            menu->received_count++;
        }
    }
    for (j = 0; j < menu->received_count; j++) {
        text_from_utf8_n(font_names[j], names[j], mp_strlen(names[j]));
        names[j] = font_names[j];
    }
    menu->received_list->vtbl->unk6C(menu->received_list, menu->received_count, names);
    menu->received_list->vtbl->unk88(menu->received_list, new_row);
    if (menu->received_count > 0) {
        if (menu->received_list->unk4 < 3) {
            menu->received_list->vtbl->unk1C(menu->received_list, 3, 0);
        }
    } else {
        if (menu->received_list->unk4 >= 3) {
            menu->received_list->vtbl->unk1C(menu->received_list, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_00692C38 */

/* localdecomp:start func_L39_00692F20 */
/*
 * mp_challenges_list_c_refresh: Refreshes the third challenge list of the CHALLENGES screen
 * (screen 5, vtable `mp_challenges_screen_vtable`) from the lobby data, in the same way as `mp_challenges_list_a_refresh`.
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
    S_00692F20_list *accepted_list;
    char pad11C[0x191];
    u8 f2AD;
    char pad2AE[0x24B];
    u8 f4F9;
    char pad4FA[0x246];
    s32 accepted_serial;
    u8 accepted_dirty;
    u8 accepted_waiting;
    s32 accepted_count;
    s32 accepted_ids[16];
    char accepted_names[16][0xC8];
    u8 is_incoming[16];
    s32 challenger_clan_ids[16];
    s32 contact_ids[16];
    char contact_names[16][0x20];
} S_00692F20_self;

extern void mp_clan_request_challenges(Net_00692C38 *, s32, s32);
extern char *mp_clan_find_by_id(Net_00692C38 *, s32, s32);
extern void *mp_strcpy(void *, void *);
extern s32 mp_strlen(char *);
extern void text_from_utf8_n(char *, char *, s32);

void mp_challenges_list_c_refresh(S_00692F20_self *menu)
{
    char *names[16];
    char font_names[16][0x50];
    S_00692F20_mgr *clan = (S_00692F20_mgr *)mp_lobby_context->f38;
    S_00692F20_entry *entry;
    s32 selected_id;
    s32 new_row;
    s32 i;
    s32 selected_row;
    s32 j;
    s32 serial;

    if (menu->accepted_dirty == 1) {
        if (clan->f4E4) {
            return;
        }
        if (!menu->f2AD && !menu->f4F9 && !menu->accepted_waiting) {
            mp_clan_request_challenges((Net_00692C38 *)clan, 0, 1);
            menu->accepted_waiting = 1;
            serial = clan->f4EC;
            menu->accepted_dirty = 0;
            menu->accepted_serial = serial;
        }
    }
    if (clan->f4E4 == 0 && menu->accepted_waiting != 0 && clan->f4EC != menu->accepted_serial) {
        entry = 0;
        if (clan->f4DC && clan->f4E0 >= 0) {
            entry = &clan->f4F4[clan->f4E0];
        }
        menu->accepted_waiting = 0;
        if (entry && clan->f4EC != menu->accepted_serial) {
            menu->accepted_serial = clan->f4EC;
            menu->accepted_count = entry->f4;
            if (menu->accepted_count > 16) {
                menu->accepted_count = 16;
            }
            selected_id = -1;
            new_row = 0;
            selected_row = menu->accepted_list->f60->f8C(menu->accepted_list);
            if (selected_row != -1) {
                selected_id = menu->accepted_ids[selected_row];
            }
            for (i = 0; i < menu->accepted_count; i++) {
                S_00692F20_item *challenge = entry->f8[i];
                S_00692F20_info *other_clan;

                menu->accepted_ids[i] = challenge->f1C0;
                if (challenge->f20 == clan->f0) {
                    other_clan = (S_00692F20_info *)mp_clan_find_by_id((Net_00692C38 *)clan, challenge->f1C, challenge->f1C);
                    mp_strcpy(menu->accepted_names[i], other_clan->f20);
                    menu->is_incoming[i] = 0;
                    names[i] = menu->accepted_names[i];
                    menu->contact_ids[i] = other_clan->f40;
                    mp_strcpy(menu->contact_names[i], other_clan->f44);
                } else {
                    other_clan = (S_00692F20_info *)mp_clan_find_by_id((Net_00692C38 *)clan, challenge->f20, challenge->f20);
                    mp_strcpy(menu->accepted_names[i], other_clan->f20);
                    names[i] = menu->accepted_names[i];
                    menu->is_incoming[i] = 1;
                    menu->challenger_clan_ids[i] = challenge->f20;
                    menu->contact_ids[i] = other_clan->f40;
                    mp_strcpy(menu->contact_names[i], other_clan->f44);
                }
                if (selected_id == menu->accepted_ids[i]) {
                    new_row = i;
                }
            }
            for (j = 0; j < menu->accepted_count; j++) {
                text_from_utf8_n(font_names[j], names[j], mp_strlen(names[j]));
                names[j] = font_names[j];
            }
            menu->accepted_list->f60->f6C(menu->accepted_list, menu->accepted_count, names);
            menu->accepted_list->f60->f88(menu->accepted_list, new_row);
            if (menu->accepted_count > 0) {
                if (menu->accepted_list->f4 < 3) {
                    menu->accepted_list->f60->f1C(menu->accepted_list, 3, 0);
                }
            } else {
                if (menu->accepted_list->f4 >= 3) {
                    menu->accepted_list->f60->f1C(menu->accepted_list, 2, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00692F20 */

LINKER_REMNANT("asm/levels", func_L39_006932C8);
