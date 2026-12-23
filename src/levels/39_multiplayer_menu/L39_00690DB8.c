#include "common.h"

/* localdecomp:start func_L39_00690DB8 */
/*
 * mp_buddies_screen_leave: Closes the BUDDIES screen (screen 4, vtable D_L39_0047C820) (vtable
 * +0xF0): pops the menu slot (func_L39_0067F168) and closes the menu (func_L39_0068ADC8).
 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_00690DB8(void *);

extern s32 func_L39_0067F168();
void func_L39_00690DB8(void *menu) {
    func_L39_0067F168(menu);
    func_L39_0068ADC8(menu);
}
/* localdecomp:end func_L39_00690DB8 */

/* localdecomp:start func_L39_00690DE8 */
/*
 * mp_buddies_screen_input: Handles one menu event for the BUDDIES screen (screen 4, vtable
 * D_L39_0047C820) and returns 1 when used. It refreshes the buddy names (func_L39_006915C8) and
 * the details of the highlighted buddy (func_L39_00691900) each frame, with the same widgets as
 * the IGNORE LIST screen: the list, an add-by-name button, a recent-players button and a back
 * button. Cross (7) on the list opens the player details (screen 27), on the add button asks
 * for a name with the keyboard and adds the player as a buddy (texts 0xF98 and 0xF99, errors
 * 0x1175 and 0x128F), the recent players button opens screen 30 and the back button goes back.
 */
typedef struct O_00690DE8 O_00690DE8;
typedef struct {
    u8 pad0[0x20];
    void (*f20)(O_00690DE8 *, s32, s32);
    u8 pad24[0x30 - 0x24];
    void (*f30)(O_00690DE8 *, f32 *, f32 *);
    u8 pad34[0x78 - 0x34];
    s32 (*f78)(O_00690DE8 *);
    u8 pad7C[0x8C - 0x7C];
    s32 (*f8C)(O_00690DE8 *);
    u8 pad90[0x98 - 0x90];
    s32 (*f98)(O_00690DE8 *);
    s32 (*f9C)(O_00690DE8 *, f32 *, f32 *);
} V_00690DE8;
struct O_00690DE8 {
    u8 pad0[0x60];
    V_00690DE8 *vt;
};
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} I_00690DE8;
typedef struct {
    u8 pad0[4];
    s32 n;
    I_00690DE8 **items;
} E_00690DE8;
typedef struct {
    u8 valid;
    u8 pad1[3];
    s32 cur;
    u8 pad8[0x28 - 8];
    E_00690DE8 e[1];
} L_00690DE8;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
} R_00690DE8;
typedef struct {
    u8 pad0[0x34];
    L_00690DE8 *f34;
    u8 pad38[0x40 - 0x38];
    L_00690DE8 *f40;
    u8 pad44[0x48 - 0x44];
    void *f48;
} G_00690DE8;
typedef struct {
    u8 pad0[0x110];
    O_00690DE8 *widgets[(0x290 - 0x110) / 4];
    s32 highlighted_widget;
    u8 pad294[0x2A8 - 0x294];
    u8 list_dirty;
    u8 pad2A9[0x2B4 - 0x2A9];
    s32 player_ids[1];
} S_00690DE8;
typedef struct {
    u8 pad0[0xD0];
    void *fD0;
    u8 padD4[0x284 - 0xD4];
    s32 f284;
} D_00690DE8;

extern G_00690DE8 *D_L39_0024D760;
extern D_00690DE8 *D_L39_00247914;
extern u8 D_L39_00247D38[];
__asm__(".extern D_L39_00247D38, 4");
extern u8 D_L39_00247D60[];
extern u8 D_L39_00247D68[];

void func_L39_006915C8(void *);
void func_L39_00691900(void *);
s32 func_L39_0068AEF8(void *, s32);
extern u8 *func_00381FF0(s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_001205B0(u8 *, u8 *);
void func_L39_00689E58(void *, u8 *, f32, f32, u32);
s32 func_L39_00688340(s32, s32, s32);
void func_L39_0068B2F8(void *, s32, s32);
s32 func_L39_006872E8(void *, u8 *, u8 *, s32, s32, f32);
s32 func_L39_00687450(void *, u8 *, u8 *, s32, s32, s32, s32);
R_00690DE8 *func_L39_006D9C90(void *, u8 *);
s32 func_L39_006CDDB0(void *, s32);
s32 func_L39_006CDC30(void *, s32);
void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);
void func_L39_006B5288(void *, s32, s8);
s32 func_L39_006D6398(void *, s32);
void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Returns the current entry of a player list, or 0 when the list is not valid or has no current
   entry. */
static __inline__ E_00690DE8 *cur_00690DE8(L_00690DE8 *list) {
    E_00690DE8 *entry = 0;
    if (list->valid && list->cur >= 0) {
        entry = &list->e[list->cur];
    }
    return entry;
}

/* Returns 1 if the list's current entry holds the player with the given account id, else 0. */
static __inline__ s8 contains_00690DE8(L_00690DE8 *list, s32 account_id) {
    s32 found = 0;
    E_00690DE8 *entry = cur_00690DE8(list);
    s32 i;
    if (entry != 0) {
        for (i = 0; i < entry->n; i++) {
            if (entry->items[i]->f1C == account_id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

s32 func_L39_00690DE8(S_00690DE8 *menu, s32 event) {
    u8 name[0x20];
    u8 message[0x70];
    f32 cursor_x, cursor_y;

    func_L39_006915C8(menu);
    if (menu->widgets[0]->vt->f78(menu->widgets[0]) > 0) {
        menu->widgets[0]->vt->f20(menu->widgets[0], 3, 0);
        func_L39_00691900(menu);
    } else {
        menu->widgets[0]->vt->f20(menu->widgets[0], 2, 0);
    }
    if (func_L39_0068AEF8(menu, event) == 1) {
        return 1;
    }
    if (menu->highlighted_widget == 0) {
        func_00120048(name, D_L39_00247D60, func_00381FF0(0xF8F));
        func_L39_00689E58(menu, name, 1.0f, 1.0f, 0x706EC8FF);
    } else {
        func_L39_00689E58(menu, D_L39_00247D38, 1.0f, 1.0f, 0x706EC8FF);
    }
    if (menu->highlighted_widget != 0 && menu->widgets[0]->vt->f78(menu->widgets[0]) > 0 && (u32)(event - 3) < 2) {
        func_L39_00688340(3, 0, 0);
        func_L39_0068B2F8(menu, 0, 0);
        return 1;
    }
    if (event == 1 && menu->highlighted_widget == 1) {
        func_L39_00688340(3, 0, 0);
        func_L39_0068B2F8(menu, 3, 0);
        return 1;
    }
    if ((event == 2 && menu->highlighted_widget == 3) || (menu->highlighted_widget == 0 && (u32)(event - 3) < 2)) {
        func_L39_00688340(3, 0, 0);
        func_L39_0068B2F8(menu, 1, 0);
        return 1;
    }
    if (menu->highlighted_widget == 0) {
        if (event == 1) {
            if (menu->widgets[0]->vt->f8C(menu->widgets[0]) == 0) {
                return 1;
            }
        }
        if (event == 2) {
            s32 selected_row = menu->widgets[menu->highlighted_widget]->vt->f8C(menu->widgets[menu->highlighted_widget]);
            if (selected_row == menu->widgets[menu->highlighted_widget]->vt->f78(menu->widgets[menu->highlighted_widget]) - 1) {
                return 1;
            }
        }
    }
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        switch (menu->highlighted_widget) {
        case 2:
            D_L39_00247914->f284 = 0x1E;
            return 1;
        case 1: {
            G_00690DE8 *mp_state;
            L_00690DE8 *buddy_list;
            R_00690DE8 *account;

            name[0] = 0;
            func_L39_00687450(D_L39_00247914, D_L39_00247D38, name, 0, 0xF, 1, 0);
            if (func_001205B0(name, D_L39_00247D38) == 0) {
                break;
            }
            mp_state = D_L39_0024D760;
            buddy_list = mp_state->f34;
            account = func_L39_006D9C90(mp_state->f48, name);
            if (account != 0) {
                if (account->f18 >= 0) {
                    if (contains_00690DE8(buddy_list, account->f18)) {
                        return 1;
                    }
                    {
                        L_00690DE8 *ignore_list = D_L39_0024D760->f40;
                        s32 account_id = account->f18;
                        if (contains_00690DE8(ignore_list, account_id)) {
                            func_L39_006D6398(ignore_list, account_id);
                        }
                    }
                    if (func_L39_006CDC30(buddy_list, account->f18)) {
                        menu->list_dirty = 1;
                        func_00120048(message, D_L39_00247D68, func_00381FF0(0xF98));
                    } else {
                        func_00120048(message, D_L39_00247D68, func_00381FF0(0xF99));
                    }
                    func_L39_006872E8(D_L39_00247914, message, D_L39_00247D38, 4, 0, 0.6f);
                } else {
                    D_00690DE8 *menu_stack = D_L39_00247914;
                    func_L39_006872E8(menu_stack, func_00381FF0(0x128F), D_L39_00247D38, 4, 0, 0.6f);
                }
            } else {
                func_00120048(message, func_00381FF0(0x1175), name);
                func_L39_006872E8(D_L39_00247914, message, D_L39_00247D38, 4, 0, 0.6f);
            }
            return 1;
        }
        case 0: {
            s32 selected_row = menu->widgets[0]->vt->f8C(menu->widgets[0]);
            if (selected_row != -1) {
                func_L39_006B5288(D_L39_00247914->fD0, menu->player_ids[selected_row], 1);
                D_L39_00247914->f284 = 0x1B;
                return 1;
            }
            break;
        }
        case 3:
            /* The fourth button opens screen 3, the IGNORE LIST. */
            D_L39_00247914->f284 = 3;
            return 1;
        }
    }
    /* Square on the list removes the highlighted buddy after a confirmation box. */
    if (event == 8 && menu->highlighted_widget == 0) {
        s32 selected_row = menu->widgets[0]->vt->f8C(menu->widgets[0]);
        s32 highlighted_id;
        u8 *format;
        s32 account;

        if (selected_row == -1) {
            return 1;
        }
        highlighted_id = menu->player_ids[selected_row];
        if (highlighted_id < 0) {
            return 1;
        }
        format = func_00381FF0(0x1034);
        func_00120048(name, format, menu->widgets[0]->vt->f98(menu->widgets[0]));
        {
            D_00690DE8 *menu_stack = D_L39_00247914;
            account = func_L39_006872E8(menu_stack, name, func_00381FF0(0x1031), 3, 0, 0.6f);
        }
        if (account == 1) {
            func_L39_006CDDB0(D_L39_0024D760->f34, highlighted_id);
            menu->list_dirty = account;
        }
        return 1;
    }
    func_L39_0068A2D0(menu, 0, 3, 3, 2.0f, 2.0f);
    if (menu->highlighted_widget == 0) {
        if (menu->widgets[0]->vt->f9C(menu->widgets[0], &cursor_x, &cursor_y)) {
            func_L39_00689F00(menu, 0, 3, 3, cursor_x + 0.175f, cursor_y, 0.35f, 0.035f, 0.027f, 0.25f);
        }
        return 0;
    }
    menu->widgets[menu->highlighted_widget]->vt->f30(menu->widgets[menu->highlighted_widget], &cursor_x, &cursor_y);
    func_L39_00689F00(menu, 0, 3, 3, cursor_x, cursor_y, 0.43f, 0.032f, 0.027f, 0.25f);
    return 0;
}
/* localdecomp:end func_L39_00690DE8 */
