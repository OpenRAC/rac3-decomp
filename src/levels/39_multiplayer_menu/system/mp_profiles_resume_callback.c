#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0068B460 */
/*
 * Sets the screen's start-up state in D_00241440 to 7 and raises the flag D_001DC3F8_sda (used
 * as the callback `hud_bolts_set_value_pointer` gets in `mp_profiles_leave_for_game_mode`).
 */
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern u8 D_001DC3F8_sda __attribute__((section(".sdata")));

void mp_profiles_resume_callback(void) {
    D_00241440 = 7;
    D_001DC3F8_sda = 1;
}
/* localdecomp:end func_L39_0068B460 */

/* localdecomp:start func_L39_0068B478 */
/*
 * mp_text_widen_copy: Widens the ASCII string s into a temporary 16-bit string (a zero byte
 * before each character, 0x200 bytes at most) and passes it with s to `ucs2_to_charset`.
 */
extern void ucs2_to_charset(u8 *, u8 *);

void mp_text_widen_copy(u8 *text)
{
    u8 wide[0x200];
    u8 *dst = wide;
    u8 *src = text;
    while (*src) {
        *dst++ = 0;
        *dst++ = *src++;
    }
    dst[0] = 0;
    dst[1] = 0;
    ucs2_to_charset(wide, text);
}
/* localdecomp:end func_L39_0068B478 */

/* localdecomp:start func_L39_0068B4D0 */
/*
 * mp_profiles_screen_init: Constructor of screen 0 (PROFILES, vtable `mp_profiles_screen_vtable`), the first
 * page of the multiplayer menus. It runs the menu base constructor, sets the vtable and its
 * arena (+0x2A4, after the 0x33C-byte object) and builds its item table on the stack: one text
 * field (kind 4 in the item table, 0x22 characters, the profile name) at the rectangle
 * `mp_profiles_name_field_rect` and six labels, seven items in all. They become widgets through
 * mp_menu_build_items. Then it highlights the text field and clears four flag bytes (+0x2B8 to
 * +0x2BB). If D_001DC3F8_sda was set it clears it and starts the screen's state machine
 * (D_001DC3F4_sda) at 4.
 */
typedef struct {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 w;
    f32 h;
} MpProfilesItemHeader;
typedef struct {
    MpProfilesItemHeader b;
    u8 f48;
    s32 f4C;
} MpProfilesTextFieldDesc;
typedef struct {
    MpProfilesItemHeader b;
    s32 f48;
    s32 count;
    void *labels[0x60];
} MpProfilesItemPage;

extern void mp_menu_init(void *);
extern void mp_menu_item_init(u8 *, s32, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);
extern u8 mp_profiles_screen_vtable[];
extern f32 mp_profiles_name_field_rect[];
extern u8 mp_profiles_connect_empty_text[];
extern s32 D_001DC3F4_sda;

static __inline__ void lab_0068B4D0(MpProfilesItemHeader *l, s32 text, f32 x, f32 y, f32 w, f32 h) {
    l->type = 0;
    mp_menu_item_init((u8 *)l, text, x, y, w, h);
    l->type = 1;
}
static __inline__ void sld_0068B4D0(MpProfilesTextFieldDesc *s, s32 text, f32 x, f32 y, f32 w, f32 h, s32 max) {
    s->b.type = 0;
    mp_menu_item_init((u8 *)s, text, x, y, w, h);
    s->b.type = 4;
    s->f4C = max;
    s->f48 = 0;
}
static __inline__ void list_0068B4D0(MpProfilesItemPage *l) {
    l->b.type = 0;
    mp_menu_item_init((u8 *)l, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    l->f48 = 0x2E;
    l->count = 0;
    l->b.x = 0.0f;
    l->b.y = 0.0f;
    l->b.w = 1.0f;
    l->b.h = 1.0f;
}

void *mp_profiles_screen_init(void *menu)
{
    MpProfilesItemPage item_table;
    MpProfilesTextFieldDesc name_field;
    MpProfilesItemHeader labels[6];
    MpProfilesItemHeader *label;
    s32 i;
    s32 j;

    mp_menu_init(menu);
    *(void **)((u8 *)menu + 0x60) = mp_profiles_screen_vtable;
    *(void **)((u8 *)menu + 0x2A4) = (u8 *)menu + 0x33C;
    *(s32 *)((u8 *)menu + 0x338) = 0;
    list_0068B4D0(&item_table);
    item_table.count = 7;
    sld_0068B4D0(&name_field, (s32)mp_profiles_connect_empty_text, mp_profiles_name_field_rect[0], mp_profiles_name_field_rect[1], mp_profiles_name_field_rect[2], mp_profiles_name_field_rect[3], 0x22);
    item_table.labels[0] = &name_field;
    label = labels;
    for (i = 5; i != -1; i--) {
        lab_0068B4D0(label, 0, 1.0f, 1.0f, 1.0f, 1.0f);
        label++;
    }
    for (j = 5; j >= 0; j--) {
        item_table.labels[j + 1] = &labels[j];
    }
    mp_menu_build_items(menu, &item_table);
    *(s32 *)((u8 *)menu + 0x290) = 1;
    *((u8 *)menu + 0x2B8) = 0;
    *((u8 *)menu + 0x2B9) = 0;
    *((u8 *)menu + 0x2BA) = 0;
    *((u8 *)menu + 0x2BB) = 0;
    if (D_001DC3F8_sda) {
        D_001DC3F8_sda = 0;
        D_001DC3F4_sda = 4;
    }
    return menu;
}
/* localdecomp:end func_L39_0068B4D0 */

LINKER_REMNANT("asm/levels", func_L39_0068B688);

/* localdecomp:start func_L39_0068B690 */
/*
 * mp_profiles_screen_destroy: Destructor of screen 0 (PROFILES, vtable `mp_profiles_screen_vtable`): sets
 * its vtable and runs the menu base destructor.
 */
extern u8 mp_profiles_screen_vtable[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_profiles_screen_destroy(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = mp_profiles_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_0068B690 */

/* localdecomp:start func_L39_0068B6B8 */
/*
 * mp_profiles_screen_enter: Opens screen 0 (PROFILES, vtable `mp_profiles_screen_vtable`) (vtable +0xEC):
 * resets the shared frame, sets the title PROFILES (text 0x10C7), the left footer (text 0x124)
 * and the right footer (text 0xCD5), opens the menu (mp_menu_enter), and runs the screen's
 * state step (`mp_profiles_screen_layout`).
 */
s32 text_get(s32);
void mp_menu_slot_push(s32);
void mp_menu_set_title(void *, s32);
void mp_menu_set_footer_left(void *, s32);
void mp_menu_set_footer_right(void *, s32);
void mp_menu_frame_reset(s32);
void mp_menu_enter(void *);
void mp_profiles_screen_layout(void *);

void mp_profiles_screen_enter(void *menu) {
    mp_menu_slot_push(0x210000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, text_get(0x10C7));
    mp_menu_set_footer_left(menu, text_get(0x124));
    mp_menu_set_footer_right(menu, text_get(0xCD5));
    mp_menu_enter(menu);
    *(s32 *)((u8 *)menu + 0x338) = 0;
    mp_profiles_screen_layout(menu);
}
/* localdecomp:end func_L39_0068B6B8 */
