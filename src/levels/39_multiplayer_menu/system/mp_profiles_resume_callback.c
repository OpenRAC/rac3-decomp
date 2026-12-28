#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_0068B460 */
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern u8 D_001DC3F8_sda __attribute__((section(".sdata")));

/* Called when the game mode that the profile screen opened is over: makes the screen go on. */
void mp_profiles_resume_callback(void) {
    D_00241440 = 7;
    D_001DC3F8_sda = 1;
}
/* localdecomp:end func_L39_0068B460 */

/* localdecomp:start func_L39_0068B478 */
/*
 * Widens the ASCII string s into a temporary 16-bit string (a zero byte before each character,
 * 0x200 bytes at most) and passes it with s to `ucs2_to_charset`.
 */
extern void ucs2_to_charset(u8 *, u8 *);

/* Converts ASCII text to the game's character set, in place. */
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
    u8 unk_48;
    s32 max;
} MpProfilesTextFieldDesc;
typedef struct {
    MpProfilesItemHeader b;
    s32 unk_48;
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
    s->max = max;
    s->unk_48 = 0;
}
static __inline__ void list_0068B4D0(MpProfilesItemPage *l) {
    l->b.type = 0;
    mp_menu_item_init((u8 *)l, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    l->unk_48 = 0x2E;
    l->count = 0;
    l->b.x = 0.0f;
    l->b.y = 0.0f;
    l->b.w = 1.0f;
    l->b.h = 1.0f;
}

/* Builds the profile screen: a list, a name field and its labels. */
struct MpProfilesScreenMenu *mp_profiles_screen_init(struct MpProfilesScreenMenu *menu)
{
    MpProfilesItemPage item_table;
    MpProfilesTextFieldDesc name_field;
    MpProfilesItemHeader labels[6];
    MpProfilesItemHeader *label;
    s32 i;
    s32 j;

    mp_menu_init(menu);
    menu->unk_60 = mp_profiles_screen_vtable;
    menu->unk_2A4 = menu->unk_33C;
    menu->unk_338 = 0;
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
    menu->unk_290 = 1;
    menu->unk_2B8 = 0;
    menu->unk_2B9 = 0;
    menu->unk_2BA = 0;
    menu->unk_2BB = 0;
    if (D_001DC3F8_sda) {
        D_001DC3F8_sda = 0;
        D_001DC3F4_sda = 4;
    }
    return menu;
}
/* localdecomp:end func_L39_0068B4D0 */

LINKER_REMNANT("asm/levels", func_L39_0068B688);

/* localdecomp:start func_L39_0068B690 */
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_profiles_screen_destroy(struct MpErrorDialogScreen2 *menu, s32 flags)
{
    menu->unk_60 = mp_profiles_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_0068B690 */

/* localdecomp:start func_L39_0068B6B8 */
s32 text_get(s32);
void mp_menu_slot_push(s32);
void mp_menu_set_title(void *, s32);
void mp_menu_set_footer_left(void *, s32);
void mp_menu_set_footer_right(void *, s32);
void mp_menu_frame_reset(s32);
void mp_menu_enter(void *);
void mp_profiles_screen_layout(void *);

/* Enters the profile screen: title, footers and frame. */
void mp_profiles_screen_enter(struct MpMenu *menu) {
    mp_menu_slot_push(0x210000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, text_get(0x10C7));
    mp_menu_set_footer_left(menu, text_get(MP_FOOTER_TEXT));
    mp_menu_set_footer_right(menu, text_get(0xCD5));
    mp_menu_enter(menu);
    menu->unk_338 = 0;
    mp_profiles_screen_layout(menu);
}
/* localdecomp:end func_L39_0068B6B8 */
