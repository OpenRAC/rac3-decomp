#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern struct MpLobbyContext *mp_lobby_context_us;

/* localdecomp:start func_L39_006943F8 */
__asm__(".extern D_L39_00248180, 16");
typedef struct S_00696AF0_W S_00696AF0_W;
typedef struct S_00696AF0_V {
    u8 pad0[0x1C];
    void (*unk_1C)(S_00696AF0_W *, s32, s32);
    u8 pad20[4];
    void (*unk_24)(S_00696AF0_W *, char *);
    u8 pad28[0x18];
    void (*unk_40)(S_00696AF0_W *, s32);
    void (*unk_44)(S_00696AF0_W *, s32, f32, f32);
    u8 pad48[4];
    void (*unk_4C)(S_00696AF0_W *, s32, s32);
    u8 pad50[4];
    void (*unk_54)(S_00696AF0_W *, s32);
    u8 pad58[4];
    void (*unk_5C)(S_00696AF0_W *, f32);
    u8 pad60[0xC];
    s32 (*unk_6C)(S_00696AF0_W *, s32, u8 **);
    u8 pad70[0x14];
    void (*unk_84)(S_00696AF0_W *, s32);
    u8 pad88[8];
    void (*unk_90)(S_00696AF0_W *, f32);
    u8 pad94[0x20];
    void (*unk_B4)(S_00696AF0_W *);
    u8 padB8[0x2C];
    void (*unk_E4)(S_00696AF0_W *, f32);
} S_00696AF0_V;
struct S_00696AF0_W {
    u8 pad[0x60];
    S_00696AF0_V *unk_60;
};
typedef struct S_00696AF0_O {
    u8 pad0[0x110];
    S_00696AF0_W *items[17];
    u8 pad154[0x2A8 - 0x154];
    u8 unk_2A8;
    u8 pad2A9[0x3B4 - 0x2A9];
    s32 unk_3B4;
    s32 unk_3B8;
    u8 pad3BC[0x4BC - 0x3BC];
    s32 unk_4BC;
    s32 unk_4C0;
} S_00696AF0_O;
extern u8 mp_clan_lobby_empty_text_us[];
extern char mp_clan_lobby_heading_pair_format_us[];
extern u8 *text_get_us(s32);
extern s32 mp_sprintf_us(char *, char *, ...);
extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern void mp_menu_set_title(void *, u8 *);
extern void mp_menu_set_footer_left(void *, u8 *);
extern void mp_menu_set_footer_right(void *, u8 *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);
extern void mp_menu_row_text_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_enter(void *);
extern void mp_menu_select_item_us(void *, s32, s32);

/* Enters the clan lobby: title, footers, frame, list of members and details. */
void mp_clan_lobby_screen_enter_us(S_00696AF0_O *o)
{
    s32 i;
    s32 j;

    mp_menu_slot_push(0x2A0000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(o, mp_lobby_context_us->clan->clan_name);
    mp_menu_set_footer_left(o, text_get_us(MP_FOOTER_TEXT));
    mp_menu_set_footer_right(o, text_get_us(0xCD5));
    mp_menu_scroll_arrow_set(o, 0, 0.274f, 0.5f, 0.365f, 0.72f, 0x332299DE);
    mp_menu_scroll_arrow_set(o, 1, 0.688f, 0.314f, 0.445f, 0.348f, 0x332299DE);
    mp_menu_scroll_arrow_set(o, 2, 0.688f, 0.679f, 0.445f, 0.362f, 0x332299DE);
    mp_menu_row_bars_set(o, 0, 1, 0.274f, 0.24499997f, 0.048f, 0.32500002f, 0x331465B7);
    mp_menu_row_bars_set(o, 1, 6, 0.688f, 0.19685715f, 0.04685715f, 0.405f, 0x331465B7);
    mp_menu_row_bars_set(o, 2, 6, 0.688f, 0.55685717f, 0.048857093f, 0.405f, 0x331465B7);
    mp_menu_row_text_set(o, 0, 0.274f, BY_VERSION(0.19999999f, 0.19999999f, 0.19999996f), 0.6400001f, 0.34500003f, 0x332299DE);
    mp_menu_enter(o);
    {
        u8 *e[2] = { mp_clan_lobby_empty_text_us, text_get_us(0x100E) };
        o->items[1]->unk_60->unk_6C(o->items[1], 2, e);
    }
    o->items[1]->unk_60->unk_1C(o->items[1], 2, 0);
    o->items[1]->unk_60->unk_84(o->items[1], 1);
    o->items[1]->unk_60->unk_40(o->items[1], 1);
    o->items[1]->unk_60->unk_90(o->items[1], 0.049999982f);
    o->items[1]->unk_60->unk_E4(o->items[1], 0.32500002f);
    {
    char buf[0x50];
    char *s = buf;
    for (i = 9; i < 17; i++) {
        o->items[i]->unk_60->unk_1C(o->items[i], 3, 0);
        o->items[i]->unk_60->unk_4C(o->items[i], 0x40, 1);
        o->items[i]->unk_60->unk_44(o->items[i], 1, 0.405f, 0.0f);
    }
    o->items[12]->unk_60->unk_1C(o->items[12], 2, 0);
    o->items[13]->unk_60->unk_1C(o->items[13], 0, 0);
    o->items[14]->unk_60->unk_1C(o->items[14], 2, 0);
    o->items[8]->unk_60->unk_B4(o->items[8]);
    for (j = 3; j < 9; j++) {
        o->items[j]->unk_60->unk_1C(o->items[j], 1, 0);
        o->items[j]->unk_60->unk_40(o->items[j], 1);
        o->items[j]->unk_60->unk_54(o->items[j], 1);
        o->items[j]->unk_60->unk_5C(o->items[j], 0.405f);
        o->items[j]->unk_60->unk_4C(o->items[j], 0x40, 1);
    }
    mp_sprintf_us(s, mp_clan_lobby_heading_pair_format_us, text_get_us(0x1334), text_get_us(0x1335));
    o->items[5]->unk_60->unk_24(o->items[5], s);
    mp_sprintf_us(s, mp_clan_lobby_heading_pair_format_us, text_get_us(0x1336), text_get_us(0x1337));
    o->items[6]->unk_60->unk_24(o->items[6], s);
    o->items[2]->unk_60->unk_4C(o->items[2], 0x40, 1);
    o->items[0]->unk_60->unk_4C(o->items[0], 0x40, 1);
    o->items[2]->unk_60->unk_1C(o->items[2], 1, 0);
    o->items[0]->unk_60->unk_1C(o->items[0], 1, 0);
    o->items[2]->unk_60->unk_44(o->items[2], 1, 0.405f, 0.0f);
    o->items[0]->unk_60->unk_44(o->items[0], 1, 0.32500002f, 0.0f);
    mp_menu_select_item_us(o, 9, 0);
    o->unk_3B4 = 9;
    o->unk_4BC = -1;
    o->unk_4C0 = -1;
    o->unk_3B8 = 0;
#ifdef VERSION_ASIA
    o->items[8]->unk_60->unk_E4(o->items[8], 0.25f);
#endif
    o->unk_2A8 = 1;
    }
}
/* localdecomp:end func_L39_006943F8 */
