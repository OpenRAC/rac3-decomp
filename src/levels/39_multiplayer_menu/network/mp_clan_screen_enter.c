#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/globals_network.h"

/* declared by functions of L39_006928D0.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;

/* localdecomp:start func_L39_00693910 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct MpClanMembersWidgetVtbl MpClanMembersWidgetVtbl;
typedef struct MpClanMembersWidget {
    u8 pad[0x60];
    MpClanMembersWidgetVtbl *vt;
} MpClanMembersWidget;
struct MpClanMembersWidgetVtbl {
    u8 pad0[0x1C];
    void (*unk_1C)(MpClanMembersWidget *, s32, s32);
    u8 pad20[0x24 - 0x20];
    void (*unk_24)(MpClanMembersWidget *, char *);
    u8 pad28[0x40 - 0x28];
    void (*unk_40)(MpClanMembersWidget *, s32);
    void (*unk_44)(MpClanMembersWidget *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    void (*unk_4C)(MpClanMembersWidget *, s32, s32);
    u8 pad50[0x54 - 0x50];
    void (*unk_54)(MpClanMembersWidget *, s32);
    u8 pad58[0x5C - 0x58];
    void (*unk_5C)(MpClanMembersWidget *, f32);
    u8 pad60[0x6C - 0x60];
    s32 (*unk_6C)(MpClanMembersWidget *, s32, char **);
    u8 pad70[0x84 - 0x70];
    void (*unk_84)(MpClanMembersWidget *, s32);
    u8 pad88[0x90 - 0x88];
    void (*unk_90)(MpClanMembersWidget *, f32);
    u8 pad94[0xB4 - 0x94];
    void (*unk_B4)(MpClanMembersWidget *);
    void (*unk_B8)(MpClanMembersWidget *, char *);
};
typedef struct MpClanMembersScreen {
    u8 pad0[0x110];
    MpClanMembersWidget *widgets[12];
    u8 pad140[0x2A8 - 0x140];
    s32 unk_2A8;
    u8 unk_2AC;
    s32 unk_2B0;
    u8 pad2B4[0x2BC - 0x2B4];
    u8 unk_2BC;
    u8 pad2BD[0x3C8 - 0x2BD];
    s32 unk_3C8;
    s32 unk_3CC;
    s32 unk_3D0;
    s32 unk_3D4;
} MpClanMembersScreen;
extern char mp_clan_screen_blank_text[];
extern char mp_clan_screen_heading_pair_format[];
extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern char *text_get(s32);
extern void mp_menu_set_title(void *, void *);
extern void mp_menu_set_footer_left(void *, char *);
extern void mp_menu_set_footer_right(void *, char *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_text_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_enter(void *);
extern void mp_menu_select_item(void *, s32, s32);
extern s32 mp_sprintf(char *, char *, ...);

/* Enters the clan screen: title, footers, frame, list of members and details. */
void mp_clan_screen_enter(MpClanMembersScreen *menu)
{
    s32 i;
    s32 j;

    mp_menu_slot_push(0x270000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, mp_lobby_context->clan->clan_name);
    mp_menu_set_footer_left(menu, text_get(0x124));
    mp_menu_set_footer_right(menu, text_get(0xCD5));
    mp_menu_scroll_arrow_set(menu, 0, 0.274f, 0.5f, 0.365f, 0.72f, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 1, 0.688f, 0.289f, 0.445f, 0.298f, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 2, 0.688f, 0.525f, 0.445f, 0.155f, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 3, 0.688f, 0.734f, 0.445f, 0.247f, 0x332299DE);
    mp_menu_row_bars_set(menu, 0, 1, 0.274f, 0.24499997f, 0.048f, 0.32500002f, 0x331465B7);
    mp_menu_row_bars_set(menu, 1, 5, 0.688f, 0.19633335f, 0.046333343f, 0.405f, 0x331465B7);
    mp_menu_row_bars_set(menu, 2, 2, 0.688f, 0.5025f, 0.045000017f, 0.405f, 0x331465B7);
    mp_menu_row_text_set(menu, 0, 0.274f, 0.19999999f, 0.6400001f, 0.34500003f, 0x332299DE);
    mp_menu_enter(menu);

    {
        char *lines[2] = { mp_clan_screen_blank_text, text_get(0x100E) };
        char heading[0x50];

        menu->widgets[1]->vt->unk_6C(menu->widgets[1], 2, lines);
        menu->widgets[1]->vt->unk_1C(menu->widgets[1], 2, 0);
        menu->widgets[1]->vt->unk_84(menu->widgets[1], 1);
        menu->widgets[1]->vt->unk_40(menu->widgets[1], 1);
        menu->widgets[1]->vt->unk_90(menu->widgets[1], 0.049999982f);

        for (i = 8; i < 11; i++) {
            menu->widgets[i]->vt->unk_1C(menu->widgets[i], 3, 0);
            menu->widgets[i]->vt->unk_4C(menu->widgets[i], 0x40, 1);
            menu->widgets[i]->vt->unk_44(menu->widgets[i], 1, 0.405f, 0.0f);
        }
        menu->widgets[9]->vt->unk_1C(menu->widgets[9], 2, 0);
        menu->widgets[7]->vt->unk_B4(menu->widgets[7]);
        for (j = 3; j < 8; j++) {
            menu->widgets[j]->vt->unk_1C(menu->widgets[j], 1, 0);
            menu->widgets[j]->vt->unk_40(menu->widgets[j], 1);
            menu->widgets[j]->vt->unk_54(menu->widgets[j], 1);
            menu->widgets[j]->vt->unk_5C(menu->widgets[j], 0.405f);
            menu->widgets[j]->vt->unk_4C(menu->widgets[j], 0x40, 1);
        }

        mp_sprintf(heading, mp_clan_screen_heading_pair_format, text_get(0x1334), text_get(0x1335));
        menu->widgets[5]->vt->unk_24(menu->widgets[5], heading);
        mp_sprintf(heading, mp_clan_screen_heading_pair_format, text_get(0x1336), text_get(0x1337));
        menu->widgets[6]->vt->unk_24(menu->widgets[6], heading);

        menu->widgets[2]->vt->unk_4C(menu->widgets[2], 0x40, 1);
        menu->widgets[0]->vt->unk_4C(menu->widgets[0], 0x40, 1);
        menu->widgets[2]->vt->unk_1C(menu->widgets[2], 1, 0);
        menu->widgets[0]->vt->unk_1C(menu->widgets[0], 1, 0);
        menu->widgets[2]->vt->unk_44(menu->widgets[2], 1, 0.405f, 0.0f);
        menu->widgets[0]->vt->unk_44(menu->widgets[0], 1, 0.32500002f, 0.0f);

        menu->widgets[11]->vt->unk_B8(menu->widgets[11], text_get(0x1010));
        menu->widgets[11]->vt->unk_1C(menu->widgets[11], 2, 0);
        menu->widgets[11]->vt->unk_40(menu->widgets[11], 1);

        mp_menu_select_item(menu, 8, 0);
        menu->unk_3C8 = 8;
        menu->unk_2A8 = 0;
        menu->unk_3D0 = -1;
        menu->unk_3CC = 0;
        menu->unk_2BC = 1;
        menu->unk_2AC = 1;
        menu->unk_3D4 = -1;
        menu->unk_2B0 = 0;
    }
}
/* localdecomp:end func_L39_00693910 */
