#include "version.h"
#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/globals_network.h"

/* declared by functions of L39_00695FC0.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;

/* localdecomp:start func_L39_00696010 */
/*
 * Refreshes the clan list of the CLAN screen (screen 8, vtable `mp_clan_join_screen_vtable`): when the lobby
 * data's change counter moved, copies up to the visible number of clan names (text 0x101D for a
 * blank) into the list widget and places the separators (`mp_menu_row_bars_set`).
 */
typedef struct S_00696010_E {
    u8 pad[0x1C];
    s32 unk_1C;
    u8 pad2[8];
    u8 unk_28[1];
} S_00696010_E;
typedef struct S_00696010_L {
    s32 unk_00;
    s32 count;
    S_00696010_E **unk_08;
} S_00696010_L;
typedef struct S_00696010_T {
    u8 pad[0x45C];
    u8 unk_45C;
    u8 pad1[3];
    s32 unk_460;
    u8 unk_464;
    u8 pad2[7];
    s32 shown_change_count;
    u8 pad3[4];
    S_00696010_L unk_474[1];
} S_00696010_T;
typedef struct S_00696010_W S_00696010_W;
typedef struct S_00696010_V {
    u8 pad[0x20];
    void (*unk_20)(S_00696010_W *, s32, s32);
    u8 pad1[0x48];
    s32 (*unk_6C)(S_00696010_W *, s32, u8 **);
    u8 pad2[0x18];
    void (*unk_88)(S_00696010_W *, s32);
    s32 (*unk_8C)(S_00696010_W *);
} S_00696010_V;
struct S_00696010_W {
    u8 pad[0x60];
    S_00696010_V *unk_60;
};
typedef struct S_00696010_O {
    u8 pad[0x118];
    S_00696010_W *unk_118;
    u8 pad1[0x190];
    u8 refresh_pending;
    u8 pad2[3];
    s32 shown_change_count;
    u8 pad3[0x50];
    s32 invitation_count;
    s32 invitation_ids[64];
} S_00696010_O;
extern u8 mp_clan_join_empty_text[];
extern void mp_clan_request_invitations(S_00696010_T *);
extern s32 mp_strlen(u8 *);
extern void text_from_utf8_n(u8 *, u8 *, s32);
extern u8 *text_get(s32);
extern void mp_menu_row_bars_set(S_00696010_O *, s32, s32, s32, f32, f32, f32, f32);

#ifdef VERSION_KR
/* The Korean version keeps the names in a fixed buffer, not on the stack. */
extern u8 mp_clan_join_name_texts[64][0x50];
#endif

static __inline__ void fill_00696010(S_00696010_O *menu, u8 **names)
{
#ifndef VERSION_KR
    u8 bufs[64][0x50];
#endif
    u8 **np;
    u8 *q;
    s32 j;

    j = 0;
    if (j < menu->invitation_count) {
        np = names;
        q = BY_VERSION(bufs, bufs, mp_clan_join_name_texts)[0];
        do {
            text_from_utf8_n(q, *np, mp_strlen(*np));
            *np = q;
            j++;
            np++;
            q += 0x50;
        } while (j < menu->invitation_count);
    }
}

/*
 * Refreshes the invitation list of the CLAN screen (screen 8, vtable
 * `mp_clan_join_screen_vtable`): requests invitations while the refresh flag is 1, and when the
 * list changes copies up to 64 clan names into the list widget (text 0x101D when there are none),
 * keeps the highlight on the same invitation and lays out the row bars.
 */
void mp_clan_join_screen_update_invitations(S_00696010_O *menu)
{
    S_00696010_T *clan = (S_00696010_T *)mp_lobby_context->clan;
    S_00696010_L *invitation_list = 0;
    s32 count;
    s32 row_count;
    u8 *names[64];
    s32 selected_id;
    s32 cursor_row;
    s32 row;
    s32 i;

    if (clan->unk_45C != 0 && clan->unk_460 >= 0) {
        invitation_list = &clan->unk_474[clan->unk_460];
    }
    if (menu->refresh_pending == 1 && clan->unk_464 == 0) {
        menu->shown_change_count = clan->shown_change_count;
        mp_clan_request_invitations(clan);
        menu->refresh_pending = 0;
    }
    if (invitation_list == 0 || clan->shown_change_count == menu->shown_change_count) {
        return;
    }
    menu->shown_change_count = clan->shown_change_count;
    count = 64;
    if (invitation_list->count <= 63) {
        count = invitation_list->count;
    }
    menu->invitation_count = count;
    selected_id = -1;
    row = menu->unk_118->unk_60->unk_8C(menu->unk_118);
    if (row != -1) {
        selected_id = menu->invitation_ids[row];
    }
    cursor_row = 0;
    for (i = 0; i < menu->invitation_count; i++) {
        S_00696010_E *invitation = invitation_list->unk_08[i];
        names[i] = invitation->unk_28;
        menu->invitation_ids[i] = invitation->unk_1C;
        if (selected_id == invitation->unk_1C) {
            cursor_row = i;
        }
    }
    if (menu->invitation_count > 0) {
        fill_00696010(menu, names);
        menu->unk_118->unk_60->unk_6C(menu->unk_118, menu->invitation_count, names);
        menu->unk_118->unk_60->unk_88(menu->unk_118, cursor_row);
        menu->unk_118->unk_60->unk_20(menu->unk_118, 3, 0);
        row_count = menu->invitation_count;
        if (row_count > 8) {
            row_count = 8;
        }
        mp_menu_row_bars_set(menu, 0, row_count, 0x332299DE, 0.274f, 0.2528f, 0.053f, 0.32500002f);
    } else {
        u8 *empty[2] = { mp_clan_join_empty_text, text_get(0x101D) };
        menu->unk_118->unk_60->unk_6C(menu->unk_118, 2, empty);
        menu->unk_118->unk_60->unk_20(menu->unk_118, 2, 0);
        mp_menu_row_bars_set(menu, 0, 0, 0x332299DE, 0.274f, 0.2528f, 0.053f, 0.32500002f);
    }
}
/* localdecomp:end func_L39_00696010 */

LINKER_REMNANT("asm/levels", func_L39_006962F8);
