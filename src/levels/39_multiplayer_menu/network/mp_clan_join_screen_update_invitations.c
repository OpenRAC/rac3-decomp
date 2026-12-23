#include "common.h"

/* declared by functions of L39_00695FC0.c, which this file was cut from */
typedef struct S_00695FC0_T { s32 f0; u8 pad[0x30]; u8 f34; } S_00695FC0_T;
typedef struct S_00695FC0_G { u8 pad[0x38]; S_00695FC0_T *f38; } S_00695FC0_G;
extern S_00695FC0_G *D_L39_0024D760;

/* localdecomp:start func_L39_00696010 */
/*
 * Refreshes the clan list of the CLAN screen (screen 8, vtable D_L39_0047CC68): when the lobby
 * data's change counter moved, copies up to the visible number of clan names (text 0x101D for a
 * blank) into the list widget and places the separators (func_L39_0068A4A8).
 */
typedef struct S_00696010_E {
    u8 pad[0x1C];
    s32 f1C;
    u8 pad2[8];
    u8 f28[1];
} S_00696010_E;
typedef struct S_00696010_L {
    s32 f0;
    s32 f4;
    S_00696010_E **f8;
} S_00696010_L;
typedef struct S_00696010_T {
    u8 pad[0x45C];
    u8 f45C;
    u8 pad1[3];
    s32 f460;
    u8 f464;
    u8 pad2[7];
    s32 f46C;
    u8 pad3[4];
    S_00696010_L f474[1];
} S_00696010_T;
typedef struct S_00696010_W S_00696010_W;
typedef struct S_00696010_V {
    u8 pad[0x20];
    void (*f20)(S_00696010_W *, s32, s32);
    u8 pad1[0x48];
    s32 (*f6C)(S_00696010_W *, s32, u8 **);
    u8 pad2[0x18];
    void (*f88)(S_00696010_W *, s32);
    s32 (*f8C)(S_00696010_W *);
} S_00696010_V;
struct S_00696010_W {
    u8 pad[0x60];
    S_00696010_V *f60;
};
typedef struct S_00696010_O {
    u8 pad[0x118];
    S_00696010_W *f118;
    u8 pad1[0x190];
    u8 refresh_pending;
    u8 pad2[3];
    s32 shown_change_count;
    u8 pad3[0x50];
    s32 invitation_count;
    s32 invitation_ids[64];
} S_00696010_O;
extern u8 D_L39_00247FC0[];
extern void func_L39_006D1B40(S_00696010_T *);
extern s32 func_00120884(u8 *);
extern void func_L39_005958F8(u8 *, u8 *, s32);
extern u8 *func_00381FF0(s32);
extern void func_L39_0068A4A8(S_00696010_O *, s32, s32, s32, f32, f32, f32, f32);

static __inline__ void fill_00696010(S_00696010_O *menu, u8 **names)
{
    u8 bufs[64][0x50];
    u8 **np;
    u8 *q;
    s32 j;

    j = 0;
    if (j < menu->invitation_count) {
        np = names;
        q = bufs[0];
        do {
            func_L39_005958F8(q, *np, func_00120884(*np));
            *np = q;
            j++;
            np++;
            q += 0x50;
        } while (j < menu->invitation_count);
    }
}

/* Refreshes the invitation list of the CLAN screen (screen 8, vtable D_L39_0047CC68): requests
   invitations while the refresh flag (+0x2AC) is 1, and when the list changes copies up to 64
   clan names into the list widget (text 0x101D when there are none), keeps the highlight on the
   same invitation and lays out the row bars. */
void func_L39_00696010(S_00696010_O *menu)
{
    S_00696010_T *clan = (S_00696010_T *)D_L39_0024D760->f38;
    S_00696010_L *invitation_list = 0;
    s32 count;
    s32 row_count;
    u8 *names[64];
    s32 selected_id;
    s32 cursor_row;
    s32 row;
    s32 i;

    if (clan->f45C != 0 && clan->f460 >= 0) {
        invitation_list = &clan->f474[clan->f460];
    }
    if (menu->refresh_pending == 1 && clan->f464 == 0) {
        menu->shown_change_count = clan->f46C;
        func_L39_006D1B40(clan);
        menu->refresh_pending = 0;
    }
    if (invitation_list == 0 || clan->f46C == menu->shown_change_count) {
        return;
    }
    menu->shown_change_count = clan->f46C;
    count = 64;
    if (invitation_list->f4 <= 63) {
        count = invitation_list->f4;
    }
    menu->invitation_count = count;
    selected_id = -1;
    row = menu->f118->f60->f8C(menu->f118);
    if (row != -1) {
        selected_id = menu->invitation_ids[row];
    }
    cursor_row = 0;
    for (i = 0; i < menu->invitation_count; i++) {
        S_00696010_E *invitation = invitation_list->f8[i];
        names[i] = invitation->f28;
        menu->invitation_ids[i] = invitation->f1C;
        if (selected_id == invitation->f1C) {
            cursor_row = i;
        }
    }
    if (menu->invitation_count > 0) {
        fill_00696010(menu, names);
        menu->f118->f60->f6C(menu->f118, menu->invitation_count, names);
        menu->f118->f60->f88(menu->f118, cursor_row);
        menu->f118->f60->f20(menu->f118, 3, 0);
        row_count = menu->invitation_count;
        if (row_count > 8) {
            row_count = 8;
        }
        func_L39_0068A4A8(menu, 0, row_count, 0x332299DE, 0.274f, 0.2528f, 0.053f, 0.32500002f);
    } else {
        u8 *empty[2] = { D_L39_00247FC0, func_00381FF0(0x101D) };
        menu->f118->f60->f6C(menu->f118, 2, empty);
        menu->f118->f60->f20(menu->f118, 2, 0);
        func_L39_0068A4A8(menu, 0, 0, 0x332299DE, 0.274f, 0.2528f, 0.053f, 0.32500002f);
    }
}
/* localdecomp:end func_L39_00696010 */

LINKER_REMNANT("asm/levels", func_L39_006962F8);
