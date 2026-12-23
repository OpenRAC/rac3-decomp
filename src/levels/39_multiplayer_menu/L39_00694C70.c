#include "common.h"

/* declared by functions of L39_00694418.c, which this file was cut from */
extern void *func_00381FF0(s32);

/* localdecomp:start func_L39_00694C70 */
/*
 * Fills the clan message widgets of the CLAN MESSAGE screen (screen 7, vtable D_L39_0047CB68):
 * looks up the clan (func_L39_006D6E50), asks the clan operation (func_L39_006D2F18) and sets
 * the title (func_L39_00689BD8, text 0x1328 for the heading) and the message text.
 */
typedef struct W_00694C70 W_00694C70;
typedef struct {
    u8 pad0[0x1C];
    void (*set)(W_00694C70 *, s32, s32);
    u8 pad1[0xB4 - 0x20];
    void (*clear)(W_00694C70 *);
    void (*text)(W_00694C70 *, char *);
} WV_00694C70;
struct W_00694C70 {
    u8 pad[0x60];
    WV_00694C70 *vt;
            char *str;
};
typedef struct {
    u8 pad0[0x124];
    W_00694C70 *f124;
    W_00694C70 *f128;
    W_00694C70 *f12c;
    u8 pad1[4];
    W_00694C70 *f134;
    u8 pad2[0x3CC - 0x138];
    s32 refresh_frames;
} S_00694C70;
typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad1[0x38 - 0x18];
    s32 *f38;
    u8 pad2[0x44 - 0x3C];
    s32 f44;
} G_00694C70;
extern G_00694C70 *D_L39_0024D760_00694C70;
extern char D_L39_00247EF8[];
extern s32 func_0038CAD0(void *);
extern s32 func_L39_006CEA18(void *, s32);
extern void func_L39_00689BD8(S_00694C70 *, s32 *);
extern s32 func_L39_006D2F18(s32 *, s32 *, s32 *);
extern u8 *func_L39_006D31B8(s32 *, s32, s32);
extern s32 func_L39_006D6E50(s32, s32, s32, s32 *);
extern int func_00120048(char *, char *, ...);

/* Refreshes the header of the CLAN MEMBERS and CLAN STATS screen (screen 6) every 750 frames:
   sets the title to the clan's name, shows the name of the clan being challenged (text 0x1328
   when there is none) and writes two pairs of clan statistics, probably wins and losses. */
void func_L39_00694C70(S_00694C70 *menu)
{
    s32 *clan = D_L39_0024D760_00694C70->f38;
    s32 opponent_clan_id;
    s32 opponent_leader_id;
    s32 stats[100];
    char stats_text[16];

    func_0038CAD0(&menu->refresh_frames);
    if (menu->refresh_frames > 0) {
        return;
    }
    func_L39_006CEA18(clan, 0);
    menu->refresh_frames = 750;
    func_L39_00689BD8(menu, clan + 1);
    if (func_L39_006D2F18(clan, &opponent_clan_id, &opponent_leader_id)) {
        u8 *opponent = func_L39_006D31B8(clan, opponent_leader_id, opponent_clan_id);
        if (opponent) {
            menu->f12c->vt->text(menu->f12c, (char *)(opponent + 0x20));
            menu->f134->vt->set(menu->f134, 3, 0);
        } else {
            D_L39_0024D760_00694C70->f14 = 0;
            menu->f12c->vt->text(menu->f12c, (char *)func_00381FF0(0x1328));
            menu->f134->vt->set(menu->f134, 2, 0);
        }
    } else {
        menu->f134->vt->set(menu->f134, 2, 0);
        menu->f12c->vt->text(menu->f12c, (char *)func_00381FF0(0x1328));
    }
    if (func_L39_006D6E50(D_L39_0024D760_00694C70->f44, *clan, 1, stats)) {
        func_00120048(stats_text, D_L39_00247EF8, stats[2], stats[3]);
        menu->f124->vt->text(menu->f124, stats_text);
        func_00120048(stats_text, D_L39_00247EF8, stats[0], stats[1]);
        menu->f128->vt->text(menu->f128, stats_text);
    } else {
        menu->f124->vt->clear(menu->f124);
        menu->f128->vt->clear(menu->f128);
    }
}
/* localdecomp:end func_L39_00694C70 */

LINKER_REMNANT("asm/levels", func_L39_00694E60);

/* localdecomp:start func_L39_00694E78 */
/*
 * mp_clan_message_screen_init: Constructor of the CLAN MESSAGE screen (screen 7, vtable
 * D_L39_0047CB68). Runs the menu base constructor, sets the vtable and arena and builds its
 * items (a heading, the message text and the buttons, text 0x1010) into widgets through
 * mp_menu_build_items.
 */
typedef struct {
    s32 f0;
    char pad4[0x44];
    u8 f48;
    char pad49[3];
    s32 f4C;
} A_00694E78;
typedef struct {
    s32 f0;
    char pad4[0x44];
    char f48[0x400];
    char pad448[8];
} B_00694E78;
typedef struct {
    s32 f0;
    char pad4[0x34];
    s32 f38;
    s32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    A_00694E78 *f50;
    B_00694E78 *f54;
    char pad58[0x1D0 - 0x58];
} C_00694E78;

extern u8 D_L39_0047CB68[];
extern u8 D_L39_00247F58[];
extern u8 D_L39_00247F60[];
void *func_L39_00688388(void *);
void func_L39_0068CD28(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void *func_00381FF0(s32);
void func_00120D28(char *, char *, s32);
void func_L39_00689670(void *, C_00694E78 *);

static __inline__ void item_00694E78(void *it, s32 name, f32 x, f32 y, f32 w, f32 h)
{
    *(s32 *)it = 0;
    func_L39_0068CD28((u8 *)it, name, x, y, w, h);
}

static __inline__ void label_00694E78(A_00694E78 *it, s32 name, f32 x, f32 y, f32 w, f32 h, s32 n)
{
    item_00694E78(it, name, x, y, w, h);
    it->f0 = 4;
    it->f4C = n;
    it->f48 = 0;
}

static __inline__ void text_00694E78(B_00694E78 *it, s32 name, f32 x, f32 y, f32 w, f32 h, char *str)
{
    item_00694E78(it, name, x, y, w, h);
    it->f0 = 9;
    if (str == 0) {
        it->f48[0] = 0;
    } else {
        func_00120D28(it->f48, str, 0x3FF);
        it->f48[0x3FF] = 0;
    }
}

void *func_L39_00694E78(u8 *menu)
{
    A_00694E78 heading;
    B_00694E78 message_box;
    C_00694E78 page;
    C_00694E78 *page_ptr;

    func_L39_00688388(menu);
    *(u8 **)(menu + 0x60) = D_L39_0047CB68;
    *(u8 **)(menu + 0x2A4) = menu + 0x2BC;
    label_00694E78(&heading, (s32)D_L39_00247F58, 0.5f, 0.27f, 0.8f, 0.25f, 0x24);
    text_00694E78(&message_box, (s32)D_L39_00247F60, 0.5f, 0.635f, 0.78f, 0.41f, func_00381FF0(0x1010));
    page_ptr = &page;
    item_00694E78(page_ptr, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page_ptr->f48 = 0x2E;
    page.f4C = 0;
    page.f38 = 0;
    page.f3C = 0;
    page_ptr->f40 = 1.0f;
    page_ptr->f44 = 1.0f;
    page.f54 = &message_box;
    page.f4C = 2;
    page.f50 = &heading;
    func_L39_00689670(menu, page_ptr);
    return menu;
}
/* localdecomp:end func_L39_00694E78 */

LINKER_REMNANT("asm/levels", func_L39_00694FF8);
