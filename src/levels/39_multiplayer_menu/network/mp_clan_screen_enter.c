#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_006928D0.c, which this file was cut from */
typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} S_006928D0_inner;
typedef struct {
    char pad[0x38];
    S_006928D0_inner *f38;
} S_006928D0_outer;
extern S_006928D0_outer *mp_lobby_context;

/* localdecomp:start func_L39_00693910 */
/*
 * mp_clan_screen_enter: Opens the CLAN MEMBERS and CLAN STATS screen (screen 6, vtable
 * `mp_clan_screen_vtable`) (vtable +0xEC): sets the footers (texts 0x124 and 0xCD5), the title from the
 * clan (text 0x100E and the stat texts 0x1334 to 0x1337) and the panels with their separators,
 * opens the menu and highlights the first widget.
 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct MpClanMembersWidgetVtbl MpClanMembersWidgetVtbl;
typedef struct MpClanMembersWidget {
    u8 pad[0x60];
    MpClanMembersWidgetVtbl *vt;
} MpClanMembersWidget;
struct MpClanMembersWidgetVtbl {
    u8 pad0[0x1C];
    void (*f1C)(MpClanMembersWidget *, s32, s32);
    u8 pad20[0x24 - 0x20];
    void (*f24)(MpClanMembersWidget *, char *);
    u8 pad28[0x40 - 0x28];
    void (*f40)(MpClanMembersWidget *, s32);
    void (*f44)(MpClanMembersWidget *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    void (*f4C)(MpClanMembersWidget *, s32, s32);
    u8 pad50[0x54 - 0x50];
    void (*f54)(MpClanMembersWidget *, s32);
    u8 pad58[0x5C - 0x58];
    void (*f5C)(MpClanMembersWidget *, f32);
    u8 pad60[0x6C - 0x60];
    s32 (*f6C)(MpClanMembersWidget *, s32, char **);
    u8 pad70[0x84 - 0x70];
    void (*f84)(MpClanMembersWidget *, s32);
    u8 pad88[0x90 - 0x88];
    void (*f90)(MpClanMembersWidget *, f32);
    u8 pad94[0xB4 - 0x94];
    void (*fB4)(MpClanMembersWidget *);
    void (*fB8)(MpClanMembersWidget *, char *);
};
typedef struct MpClanMembersScreen {
    u8 pad0[0x110];
    MpClanMembersWidget *widgets[12];
    u8 pad140[0x2A8 - 0x140];
    s32 f2A8;
    u8 f2AC;
    s32 f2B0;
    u8 pad2B4[0x2BC - 0x2B4];
    u8 f2BC;
    u8 pad2BD[0x3C8 - 0x2BD];
    s32 f3C8;
    s32 f3CC;
    s32 f3D0;
    s32 f3D4;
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

void mp_clan_screen_enter(MpClanMembersScreen *menu)
{
    s32 i;
    s32 j;

    mp_menu_slot_push(0x270000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, (u8 *)mp_lobby_context->f38 + 4);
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

        menu->widgets[1]->vt->f6C(menu->widgets[1], 2, lines);
        menu->widgets[1]->vt->f1C(menu->widgets[1], 2, 0);
        menu->widgets[1]->vt->f84(menu->widgets[1], 1);
        menu->widgets[1]->vt->f40(menu->widgets[1], 1);
        menu->widgets[1]->vt->f90(menu->widgets[1], 0.049999982f);

        for (i = 8; i < 11; i++) {
            menu->widgets[i]->vt->f1C(menu->widgets[i], 3, 0);
            menu->widgets[i]->vt->f4C(menu->widgets[i], 0x40, 1);
            menu->widgets[i]->vt->f44(menu->widgets[i], 1, 0.405f, 0.0f);
        }
        menu->widgets[9]->vt->f1C(menu->widgets[9], 2, 0);
        menu->widgets[7]->vt->fB4(menu->widgets[7]);
        for (j = 3; j < 8; j++) {
            menu->widgets[j]->vt->f1C(menu->widgets[j], 1, 0);
            menu->widgets[j]->vt->f40(menu->widgets[j], 1);
            menu->widgets[j]->vt->f54(menu->widgets[j], 1);
            menu->widgets[j]->vt->f5C(menu->widgets[j], 0.405f);
            menu->widgets[j]->vt->f4C(menu->widgets[j], 0x40, 1);
        }

        mp_sprintf(heading, mp_clan_screen_heading_pair_format, text_get(0x1334), text_get(0x1335));
        menu->widgets[5]->vt->f24(menu->widgets[5], heading);
        mp_sprintf(heading, mp_clan_screen_heading_pair_format, text_get(0x1336), text_get(0x1337));
        menu->widgets[6]->vt->f24(menu->widgets[6], heading);

        menu->widgets[2]->vt->f4C(menu->widgets[2], 0x40, 1);
        menu->widgets[0]->vt->f4C(menu->widgets[0], 0x40, 1);
        menu->widgets[2]->vt->f1C(menu->widgets[2], 1, 0);
        menu->widgets[0]->vt->f1C(menu->widgets[0], 1, 0);
        menu->widgets[2]->vt->f44(menu->widgets[2], 1, 0.405f, 0.0f);
        menu->widgets[0]->vt->f44(menu->widgets[0], 1, 0.32500002f, 0.0f);

        menu->widgets[11]->vt->fB8(menu->widgets[11], text_get(0x1010));
        menu->widgets[11]->vt->f1C(menu->widgets[11], 2, 0);
        menu->widgets[11]->vt->f40(menu->widgets[11], 1);

        mp_menu_select_item(menu, 8, 0);
        menu->f3C8 = 8;
        menu->f2A8 = 0;
        menu->f3D0 = -1;
        menu->f3CC = 0;
        menu->f2BC = 1;
        menu->f2AC = 1;
        menu->f3D4 = -1;
        menu->f2B0 = 0;
    }
}
/* localdecomp:end func_L39_00693910 */
