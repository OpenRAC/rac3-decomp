#include "common.h"

/* localdecomp:start func_L39_0068EFE0 */
/*
 * mp_ignore_list_screen_input: Handles one menu event for %s and returns 1 when it used it.
 * Each frame it refreshes the ignored names (func_L39_0068F810) and the details of the
 * highlighted player (func_L39_0068FA80). The list (widget 0) is selectable only when it is not
 * empty. The footer text 0xF91 shows with widget 0 highlighted. Cross (7) acts on the
 * highlighted widget: widget 0 opens the player details (screen 27, through func_L39_006B5288)
 * for the ignored player; widget 1 asks for a name with the keyboard (15 characters), finds
 * that player (func_L39_006D9C90), refuses when the list is full (26 names, text 0x18D3),
 * already holds the player, or no such player exists (text 0x1175 or 0x128F), and otherwise
 * adds the player to the ignore list (func_L39_006D6210), removing him from the buddies if
 * needed (func_L39_006CDDB0), and shows text 0xF9E or 0xF9F; widget 2 opens screen 30 (RECENT
 * PLAYERS); widget 3 goes back (0x2C). Left, Right, Up and Down move between the list and the
 * three buttons.
 */
typedef struct O_0068EFE0 O_0068EFE0;
typedef struct {
    u8 pad0[0x20];
    void (*f20)(O_0068EFE0 *, s32, s32);
    u8 pad24[0x30 - 0x24];
    void (*f30)(O_0068EFE0 *, f32 *, f32 *);
    u8 pad34[0x78 - 0x34];
    s32 (*f78)(O_0068EFE0 *);
    u8 pad7C[0x8C - 0x7C];
    s32 (*f8C)(O_0068EFE0 *);
    u8 pad90[0x98 - 0x90];
    s32 (*f98)(O_0068EFE0 *);
    s32 (*f9C)(O_0068EFE0 *, f32 *, f32 *);
} V_0068EFE0;
struct O_0068EFE0 {
    u8 pad0[0x60];
    V_0068EFE0 *vt;
};
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} I_0068EFE0;
typedef struct {
    u8 pad0[4];
    s32 n;
    I_0068EFE0 **items;
} E_0068EFE0;
typedef struct {
    u8 valid;
    u8 pad1[3];
    s32 cur;
    u8 pad8[0x28 - 8];
    E_0068EFE0 e[1];
} L_0068EFE0;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
} R_0068EFE0;
typedef struct {
    u8 pad0[0x34];
    L_0068EFE0 *f34;
    u8 pad38[0x40 - 0x38];
    L_0068EFE0 *f40;
    u8 pad44[0x48 - 0x44];
    void *f48;
} G_0068EFE0;
typedef struct {
    u8 pad0[0x110];
    O_0068EFE0 *widgets[(0x290 - 0x110) / 4];
    s32 highlighted_widget;
    u8 pad294[0x2A8 - 0x294];
    u8 list_dirty;
    u8 pad2A9[0x2B4 - 0x2A9];
    s32 player_ids[1];
} S_0068EFE0;
typedef struct {
    u8 pad0[0xD0];
    void *fD0;
    u8 padD4[0x284 - 0xD4];
    s32 f284;
} D_0068EFE0;

extern G_0068EFE0 *D_L39_0024D760;
extern D_0068EFE0 *D_L39_00247914;
extern u8 D_L39_00247CA0[];
__asm__(".extern D_L39_00247CA0, 4");
extern u8 D_L39_00247CC8[];
extern u8 D_L39_00247CD0[];

void func_L39_0068F810(void *);
void func_L39_0068FA80(void *);
s32 func_L39_0068AEF8(void *, s32);
extern u8 *func_00381FF0(s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_001205B0(u8 *, u8 *);
void func_L39_00689E58(void *, u8 *, f32, f32, u32);
s32 func_L39_00688340(s32, s32, s32);
void func_L39_0068B2F8(void *, s32, s32);
s32 func_L39_006872E8(void *, u8 *, u8 *, s32, s32, f32);
s32 func_L39_00687450(void *, u8 *, u8 *, s32, s32, s32, s32);
R_0068EFE0 *func_L39_006D9C90(void *, u8 *);
s32 func_L39_006CDDB0(void *, s32);
s32 func_L39_006D6210(void *, s32);
void func_L39_006B5288(void *, s32, s8);
s32 func_L39_006D6398(void *, s32);
void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Returns the current entry of a player list, or 0 when the list is not valid or has no current
   entry. */
static __inline__ E_0068EFE0 *cur_0068EFE0(L_0068EFE0 *list) {
    E_0068EFE0 *entry = 0;
    if (list->valid && list->cur >= 0) {
        entry = &list->e[list->cur];
    }
    return entry;
}

/* Returns 1 if the list's current entry holds the player with the given account id, else 0. */
static __inline__ s8 contains_0068EFE0(L_0068EFE0 *list, s32 account_id) {
    s32 found = 0;
    E_0068EFE0 *entry = cur_0068EFE0(list);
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

s32 func_L39_0068EFE0(S_0068EFE0 *menu, s32 event) {
    u8 name[0x20];
    u8 message[0x70];
    f32 cursor_x, cursor_y;
    G_0068EFE0 *state = D_L39_0024D760;
    void *players = state->f48;
    L_0068EFE0 *ignored = state->f40;

    func_L39_0068F810(menu);
    if (menu->widgets[0]->vt->f78(menu->widgets[0]) > 0) {
        menu->widgets[0]->vt->f20(menu->widgets[0], 3, 0);
        func_L39_0068FA80(menu);
    } else {
        menu->widgets[0]->vt->f20(menu->widgets[0], 2, 0);
    }
    if (func_L39_0068AEF8(menu, event) == 1) {
        return 1;
    }
    if (menu->highlighted_widget == 0) {
        func_00120048(name, D_L39_00247CC8, func_00381FF0(0xF91));
        func_L39_00689E58(menu, name, 1.0f, 1.0f, 0x706EC8FF);
    } else {
        func_L39_00689E58(menu, D_L39_00247CA0, 1.0f, 1.0f, 0x706EC8FF);
    }
    if (menu->highlighted_widget != 0 && menu->widgets[0]->vt->f78(menu->widgets[0]) > 0 && (u32)(event - 3) < 2) {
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
            E_0068EFE0 *entry;
            R_0068EFE0 *result;

            if (menu->list_dirty) {
                return 0;
            }
            entry = cur_0068EFE0(ignored);
            if (entry->n >= 26) {
                D_0068EFE0 *menu_stack = D_L39_00247914;
                func_L39_006872E8(menu_stack, func_00381FF0(0x18D3), D_L39_00247CA0, 4, 0, 0.6f);
                return 1;
            }
            name[0] = 0;
            func_L39_00687450(D_L39_00247914, D_L39_00247CA0, name, 0, 0xF, 1, 0);
            if (func_001205B0(name, D_L39_00247CA0) == 0) {
                break;
            }
            result = func_L39_006D9C90(players, name);
            if (result != 0) {
                if (result->f18 >= 0) {
                    if (contains_0068EFE0(ignored, result->f18)) {
                        return 1;
                    }
                    {
                        L_0068EFE0 *buddy_list = D_L39_0024D760->f34;
                        s32 account_id = result->f18;
                        if (contains_0068EFE0(buddy_list, account_id)) {
                            func_L39_006CDDB0(buddy_list, account_id);
                        }
                    }
                    if (func_L39_006D6210(ignored, result->f18)) {
                        menu->list_dirty = 1;
                        func_00120048(message, D_L39_00247CD0, func_00381FF0(0xF9E));
                    } else {
                        func_00120048(message, D_L39_00247CD0, func_00381FF0(0xF9F));
                    }
                    func_L39_006872E8(D_L39_00247914, message, D_L39_00247CA0, 4, 0, 0.6f);
                } else {
                    D_0068EFE0 *menu_stack = D_L39_00247914;
                    func_L39_006872E8(menu_stack, func_00381FF0(0x128F), D_L39_00247CA0, 4, 0, 0.6f);
                }
            } else {
                func_00120048(message, func_00381FF0(0x1175), name);
                func_L39_006872E8(D_L39_00247914, message, D_L39_00247CA0, 4, 0, 0.6f);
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
            D_L39_00247914->f284 = 0x2C;
            return 1;
        }
    }
    /* Square on the list removes the highlighted player from the ignore list after a
       confirmation box. */
    if (event == 8 && menu->highlighted_widget == 0) {
        s32 selected_row = menu->widgets[0]->vt->f8C(menu->widgets[0]);
        s32 highlighted_id;
        u8 *format;
        s32 result;

        if (selected_row == -1) {
            return 1;
        }
        highlighted_id = menu->player_ids[selected_row];
        if (highlighted_id < 0) {
            return 1;
        }
        format = func_00381FF0(0x1035);
        func_00120048(name, format, menu->widgets[0]->vt->f98(menu->widgets[0]));
        {
            D_0068EFE0 *menu_stack = D_L39_00247914;
            result = func_L39_006872E8(menu_stack, name, func_00381FF0(0x1031), 3, 0, 0.6f);
        }
        if (result == 1) {
            func_L39_006D6398(D_L39_0024D760->f40, highlighted_id);
            menu->list_dirty = result;
        }
        return 1;
    }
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
/* localdecomp:end func_L39_0068EFE0 */
