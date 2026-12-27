#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_00696308 */
/*
 * mp_clan_lobby_screen_init: Constructor of the clan lobby screen (screen 9, vtable
 * `mp_clan_lobby_screen_vtable`), which shows a clan's name, members and stats. Runs the menu base
 * constructor, sets the vtable and arena and builds its items (texts 0xFC6, 0x101B, 0xF8A,
 * 0x1101, 0x1654, 0x1334, 0x1336, 0x168F, 0x1691, 0x1171, 0xFC9 and 0xFCE) into widgets through
 * mp_menu_build_items.
 */
typedef struct {
    s32 type;
    u8 label[0x34];
    f32 x, y, w, h;
} MpClanLobbyItem;
typedef struct {
    MpClanLobbyItem h;
    s32 unk_48;
    s32 unk_4C;
    void *unk_50;
    s32 max;
    s32 unk_58;
    s32 unk_5C;
    s32 sel;
    s32 unk_64;
    u8 pad68[8];
} MpClanLobbyListItem;
typedef struct {
    MpClanLobbyItem h;
    char text[0x50];
    u8 pad98[8];
} MpClanLobbyTextItem;
typedef struct {
    MpClanLobbyItem h;
    u8 pad48[8];
} MpClanLobbyButtonItem;
typedef struct {
    MpClanLobbyItem h;
    s32 unk_48;
    s32 count;
    void *items[0x60];
} MpClanLobbyPageItem;

extern char D_00248020[];
extern u8 mp_clan_lobby_screen_vtable[];
extern void *mp_menu_init(void *);
extern s32 text_get(s32);
extern void mp_strncpy(void *, void *, s32);
extern void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
static __inline__ void mk_Item_00696308(MpClanLobbyItem *it, s32 id, f32 x, f32 y, f32 w, f32 h)
{
    it->type = 0;
    mp_menu_item_init((u8 *)it, id, x, y, w, h);
}
static __inline__ void mk_Text_00696308(MpClanLobbyTextItem *t, s32 id, char *src, f32 x, f32 y, f32 w, f32 h)
{
    mk_Item_00696308(&t->h, id, x, y, w, h);
    t->h.type = 7;
    if (src) {
        mp_strncpy(t->text, src, 0x4F);
        t->text[0x4F] = 0;
    } else {
        t->text[0] = 0;
    }
}

static __inline__ void mk_Spin_00696308(MpClanLobbyListItem *s, s32 id, void *data, s32 max, s32 sel, f32 x, f32 y, f32 w, f32 h)
{
    mk_Item_00696308(&s->h, id, x, y, w, h);
    s->h.type = 5;
    s->unk_50 = data;
    s->unk_48 = 0;
    s->unk_4C = 0;
    s->max = max;
    s->unk_58 = 0;
    s->unk_5C = 0;
    s->sel = sel;
    s->unk_64 = 0;
}

static __inline__ MpClanLobbyItem *mk_Label_00696308(MpClanLobbyItem *it, s32 id, f32 x, f32 y, f32 w, f32 h)
{
    mk_Item_00696308(it, id, x, y, w, h);
    it->type = 1;
    return it;
}

static __inline__ MpClanLobbyPageItem *mk_Menu_00696308(MpClanLobbyPageItem *m)
{
    mk_Item_00696308(&m->h, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    m->unk_48 = 0x2E;
    m->count = 0;
    m->h.x = 0.0f;
    m->h.y = 0.0f;
    m->h.w = 1.0f;
    m->h.h = 1.0f;
    return m;
}

extern void mp_menu_build_items(void *, void *);

/* Builds the screen of the clan lobby. */
void *mp_clan_lobby_screen_init(struct MpStatsScreen *screen)
{
    MpClanLobbyItem title;
    MpClanLobbyListItem member_list;
    MpClanLobbyTextItem t0;
    MpClanLobbyTextItem t1;
    MpClanLobbyItem hdr;
    MpClanLobbyTextItem t2;
    MpClanLobbyTextItem t3;
    MpClanLobbyTextItem t4;
    MpClanLobbyTextItem t5;
    MpClanLobbyButtonItem buttons[8];
    MpClanLobbyPageItem page;
    s32 empty_text;
    MpClanLobbyButtonItem *q0, *q1, *q2, *q3, *q4, *q5, *q6, *q7;

    mp_menu_init(screen);
    screen->unk_2A4 = screen->unk_4C4;
    screen->unk_60 = mp_clan_lobby_screen_vtable;
    mk_Item_00696308(&title, text_get(0xFC6), 0.27399998903274536f, 0.17499998211860657f, 0.32500001788139343f, 0.05000000074505806f);
    title.type = 1;
    empty_text = text_get(0x101B);
    mk_Spin_00696308(&member_list, (s32)D_00248020, (void *)empty_text, 13, -1, 0.27399998903274536f, 0.5249999761581421f, 0.32500001788139343f, 0.6500000953674316f);
    mk_Text_00696308(&t0, text_get(0xF8A), D_00248020, 0.4855000376701355f, 0.17342858016490936f, 0.4050000011920929f, 0.05000000074505806f);
    mk_Text_00696308(&t1, text_get(0x1101), D_00248020, 0.4855000376701355f, 0.22028572857379913f, 0.4050000011920929f, 0.05000000074505806f);
    mk_Label_00696308(&hdr, text_get(0x1654), 0.6880000233650208f, 0.2671428620815277f, 0.4050000011920929f, 0.05000000074505806f);
    mk_Text_00696308(&t2, text_get(0x1334), D_00248020, 0.4855000376701355f, 0.3140000104904175f, 0.4050000011920929f, 0.05000000074505806f);
    mk_Text_00696308(&t3, text_get(0x1336), D_00248020, 0.4855000376701355f, 0.36085715889930725f, 0.4050000011920929f, 0.05000000074505806f);
    mk_Text_00696308(&t4, text_get(0x168F), D_00248020, 0.4855000376701355f, 0.407714307308197f, 0.4050000011920929f, 0.05000000074505806f);
    mk_Text_00696308(&t5, text_get(0x1691), D_00248020, 0.4855000376701355f, 0.4545714259147644f, 0.4050000011920929f, 0.05000000074505806f);
    q0 = (MpClanLobbyButtonItem *)mk_Label_00696308(&buttons[0].h, text_get(0x1171), 0.6880000233650208f, 0.5324286222457886f, 0.4050000011920929f, 0.05000000074505806f);
    q1 = (MpClanLobbyButtonItem *)mk_Label_00696308(&buttons[1].h, text_get(0xFC9), 0.6880000233650208f, 0.5812857151031494f, 0.4050000011920929f, 0.05000000074505806f);
    q2 = (MpClanLobbyButtonItem *)mk_Label_00696308(&buttons[2].h, text_get(0xFCE), 0.6880000233650208f, 0.630142867565155f, 0.4050000011920929f, 0.05000000074505806f);
    q3 = (MpClanLobbyButtonItem *)mk_Label_00696308(&buttons[3].h, text_get(0x1691), 0.6880000233650208f, 0.6790000200271606f, 0.4050000011920929f, 0.05000000074505806f);
    q4 = (MpClanLobbyButtonItem *)mk_Label_00696308(&buttons[4].h, text_get(0x1692), 0.6880000233650208f, 0.6790000200271606f, 0.4050000011920929f, 0.05000000074505806f);
    q5 = (MpClanLobbyButtonItem *)mk_Label_00696308(&buttons[5].h, text_get(0x1172), 0.6880000233650208f, 0.7278571724891663f, 0.4050000011920929f, 0.05000000074505806f);
    q6 = (MpClanLobbyButtonItem *)mk_Label_00696308(&buttons[6].h, text_get(0x168F), 0.6880000233650208f, 0.7767143249511719f, 0.4050000011920929f, 0.05000000074505806f);
    q7 = (MpClanLobbyButtonItem *)mk_Label_00696308(&buttons[7].h, text_get(0x1395), 0.6880000233650208f, 0.8255714178085327f, 0.4050000011920929f, 0.05000000074505806f);
    mk_Menu_00696308(&page);
    page.count = 17;
    page.items[0] = &title;
    page.items[1] = &member_list;
    page.items[3] = &t0;
    page.items[4] = &t1;
    page.items[2] = &hdr;
    page.items[5] = &t2;
    page.items[6] = &t3;
    page.items[7] = &t4;
    page.items[8] = &t5;
    page.items[9] = q0;
    page.items[10] = q1;
    page.items[11] = q2;
    page.items[12] = q3;
    page.items[13] = q4;
    page.items[14] = q5;
    page.items[15] = q6;
    page.items[16] = q7;
    mp_menu_build_items(screen, &page);
    return screen;
}
/* localdecomp:end func_L39_00696308 */

LINKER_REMNANT("asm/levels", func_L39_00696AC0);
