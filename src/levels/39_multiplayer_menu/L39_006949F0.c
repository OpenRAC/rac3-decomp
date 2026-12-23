#include "common.h"

/* declared by functions of L39_00694418.c, which this file was cut from */
typedef struct {
    u8 pad[0xC8];
    u8 fc8;
    s32 fcc;
    s32 fd0;
} R_006948A0;
typedef struct {
    s32 f0;
    s32 f4;
    R_006948A0 **f8;
} E_006948A0;
typedef struct {
    u8 pad0[0x3EC];
    u8 f3ec;
    s32 f3f0;
    u8 f3f4;
    u8 pad1[0x3FC - 0x3F5];
    s32 f3fc;
    u8 pad2[0x404 - 0x400];
    E_006948A0 entries[1];
} Q_006948A0;
typedef struct { u8 pad[0x38]; Q_006948A0 *f38; } G_006948A0;
extern void *func_00381FF0(s32);

/* localdecomp:start func_L39_006949F0 */
/*
 * Refreshes the member list of the CLAN MEMBERS and CLAN STATS screen (screen 6): when the clan
 * data's change counter moved, it copies up to 64 member names (text 0x101B for an empty entry)
 * into the list widget, with their ids and records, and keeps the highlight on the same member.
 */
typedef struct {
    u8 pad[0x1C];
    s32 id;
    char name[1];
} I_006949F0;
typedef struct {
    s32 f0;
    s32 count;
    I_006949F0 **items;
} E_006949F0;
typedef struct {
    u8 pad0[0x38];
    s32 f38;
    u8 pad1[0x3B4 - 0x3C];
    u8 f3b4;
    u8 pad2[3];
    s32 f3b8;
    u8 f3bc;
    u8 pad3[7];
    s32 f3c4;
    u8 pad4[4];
    E_006949F0 ent[1];
} M_006949F0;
typedef struct L_006949F0 L_006949F0;
typedef struct {
    u8 pad0[0x20];
    s32 (*mode)(L_006949F0 *, s32, s32);
    u8 pad1[0x6C - 0x24];
    void (*items)(L_006949F0 *, s32, char **);
    u8 pad2[0x88 - 0x70];
    void (*select)(L_006949F0 *, s32);
    s32 (*get)(L_006949F0 *);
} LV_006949F0;
struct L_006949F0 {
    u8 pad[0x60];
    LV_006949F0 *vt;
};
typedef struct {
    u8 pad0[0x114];
    L_006949F0 *f114;
    u8 pad1[0x2BC - 0x118];
    u8 refresh_pending;
    u8 pad2[3];
    s32 shown_change_count;
    s32 member_count;
    s32 member_ids[65];
} S_006949F0;
extern char D_L39_00247EE0[];
extern G_006948A0 *D_L39_0024D760_006949F0;
extern void func_L39_006D08E8(M_006949F0 *);
extern s32 func_00120884(void *);
extern void func_L39_005958F8(char *, char *, s32);

void func_L39_006949F0(S_006949F0 *menu)
{
    M_006949F0 *clan = (M_006949F0 *)D_L39_0024D760_006949F0->f38;
    E_006949F0 *member_list = 0;
    s32 selected_id;
    s32 row;
    s32 j;
    s32 next_row;
    s32 cursor_row;
    s32 member_count;
    s32 c;
    char *names[64];

    if (clan->f3b4 && clan->f3b8 >= 0) {
        member_list = &clan->ent[clan->f3b8];
    }
    if (menu->refresh_pending && !clan->f3bc) {
        menu->shown_change_count = clan->f3c4;
        func_L39_006D08E8(clan);
        menu->refresh_pending = 0;
    }
    if (member_list == 0) {
        return;
    }
    if (clan->f3c4 == menu->shown_change_count) {
        return;
    }
    menu->shown_change_count = clan->f3c4;
    member_count = 64;
    if (member_list->count < 64) member_count = member_list->count;
    menu->member_count = member_count;
    selected_id = -1;
    row = menu->f114->vt->get(menu->f114);
    if (row != -1) {
        selected_id = menu->member_ids[row];
    }
    next_row = 1;
    menu->member_ids[0] = clan->f38;
    cursor_row = 0;
    for (j = 0; j < menu->member_count; j++) {
        I_006949F0 *member = member_list->items[j];
        if (member->id == menu->member_ids[0]) {
            names[0] = member->name;
        } else {
            names[next_row] = member->name;
            menu->member_ids[next_row] = member->id;
            next_row++;
        }
        if (selected_id == member->id) {
            cursor_row = next_row;
        }
    }
    if (menu->member_count > 0) {
        {
            char name_buffers[64][0x50];

            for (c = 0; c < menu->member_count; c++) {
                func_L39_005958F8(name_buffers[c], names[c], func_00120884(names[c]));
                names[c] = name_buffers[c];
            }
            menu->f114->vt->mode(menu->f114, 3, 0);
            menu->f114->vt->items(menu->f114, menu->member_count, names);
            menu->f114->vt->select(menu->f114, cursor_row);

        }
    } else {
        char *empty_rows[2] = { D_L39_00247EE0, (char *)func_00381FF0(0x101B) };
        menu->f114->vt->mode(menu->f114, 2, 0);
        menu->f114->vt->items(menu->f114, 2, empty_rows);
        menu->f114->vt->select(menu->f114, cursor_row);
    }
}
/* localdecomp:end func_L39_006949F0 */
