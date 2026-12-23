#include "common.h"

/* localdecomp:start func_L39_0068B460 */
/*
 * Sets the screen's start-up state in D_00241440 to 7 and raises the flag D_001DC3F8_sda (used
 * as the callback func_L01_004792D8 gets in func_L39_0068BA40).
 */
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern u8 D_001DC3F8_sda __attribute__((section(".sdata")));

void func_L39_0068B460(void) {
    D_00241440 = 7;
    D_001DC3F8_sda = 1;
}
/* localdecomp:end func_L39_0068B460 */

/* localdecomp:start func_L39_0068B478 */
/*
 * mp_text_widen_copy: Widens the ASCII string s into a temporary 16-bit string (a zero byte
 * before each character, 0x200 bytes at most) and passes it with s to func_L39_00595628.
 */
extern void func_L39_00595628(u8 *, u8 *);

void func_L39_0068B478(u8 *text)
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
    func_L39_00595628(wide, text);
}
/* localdecomp:end func_L39_0068B478 */

/* localdecomp:start func_L39_0068B4D0 */
/*
 * mp_profiles_screen_init: Constructor of screen 0 (PROFILES, vtable D_L39_0047C420), the first
 * page of the multiplayer menus. It runs the menu base constructor, sets the vtable and its
 * arena (+0x2A4, after the 0x33C-byte object) and builds its item table on the stack: one text
 * field (kind 4 in the item table, 0x22 characters, the profile name) at the rectangle
 * D_L39_004AE308 and six labels, seven items in all. They become widgets through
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
} H_0068B4D0;
typedef struct {
    H_0068B4D0 b;
    u8 f48;
    s32 f4C;
} Sld_0068B4D0;
typedef struct {
    H_0068B4D0 b;
    s32 f48;
    s32 count;
    void *labels[0x60];
} List_0068B4D0;

extern void func_L39_00688388(void *);
extern void func_L39_0068CD28(u8 *, s32, f32, f32, f32, f32);
extern void func_L39_00689670(void *, void *);
extern u8 D_L39_0047C420[];
extern f32 D_L39_004AE308[];
extern u8 D_L39_00247B10[];
extern s32 D_001DC3F4_sda;

static __inline__ void lab_0068B4D0(H_0068B4D0 *l, s32 text, f32 x, f32 y, f32 w, f32 h) {
    l->type = 0;
    func_L39_0068CD28((u8 *)l, text, x, y, w, h);
    l->type = 1;
}
static __inline__ void sld_0068B4D0(Sld_0068B4D0 *s, s32 text, f32 x, f32 y, f32 w, f32 h, s32 max) {
    s->b.type = 0;
    func_L39_0068CD28((u8 *)s, text, x, y, w, h);
    s->b.type = 4;
    s->f4C = max;
    s->f48 = 0;
}
static __inline__ void list_0068B4D0(List_0068B4D0 *l) {
    l->b.type = 0;
    func_L39_0068CD28((u8 *)l, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    l->f48 = 0x2E;
    l->count = 0;
    l->b.x = 0.0f;
    l->b.y = 0.0f;
    l->b.w = 1.0f;
    l->b.h = 1.0f;
}

void *func_L39_0068B4D0(void *menu)
{
    List_0068B4D0 item_table;
    Sld_0068B4D0 name_field;
    H_0068B4D0 labels[6];
    H_0068B4D0 *label;
    s32 i;
    s32 j;

    func_L39_00688388(menu);
    *(void **)((u8 *)menu + 0x60) = D_L39_0047C420;
    *(void **)((u8 *)menu + 0x2A4) = (u8 *)menu + 0x33C;
    *(s32 *)((u8 *)menu + 0x338) = 0;
    list_0068B4D0(&item_table);
    item_table.count = 7;
    sld_0068B4D0(&name_field, (s32)D_L39_00247B10, D_L39_004AE308[0], D_L39_004AE308[1], D_L39_004AE308[2], D_L39_004AE308[3], 0x22);
    item_table.labels[0] = &name_field;
    label = labels;
    for (i = 5; i != -1; i--) {
        lab_0068B4D0(label, 0, 1.0f, 1.0f, 1.0f, 1.0f);
        label++;
    }
    for (j = 5; j >= 0; j--) {
        item_table.labels[j + 1] = &labels[j];
    }
    func_L39_00689670(menu, &item_table);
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
 * mp_profiles_screen_destroy: Destructor of screen 0 (PROFILES, vtable D_L39_0047C420): sets
 * its vtable and runs the menu base destructor.
 */
extern u8 D_L39_0047C420[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_0068B690(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = D_L39_0047C420;
    func_L39_00688400(menu, flags);
}
/* localdecomp:end func_L39_0068B690 */

/* localdecomp:start func_L39_0068B6B8 */
/*
 * mp_profiles_screen_enter: Opens screen 0 (PROFILES, vtable D_L39_0047C420) (vtable +0xEC):
 * resets the shared frame, sets the title PROFILES (text 0x10C7), the left footer (text 0x124)
 * and the right footer (text 0xCD5), opens the menu (mp_menu_enter), and runs the screen's
 * state step (func_L39_0068C718).
 */
s32 func_00381FF0(s32);
void func_L39_0067F100(s32);
void func_L39_00689BD8(void *, s32);
void func_L39_00689D28(void *, s32);
void func_L39_00689DB8(void *, s32);
void func_L39_0068A9B8(s32);
void func_L39_0068AAB8(void *);
void func_L39_0068C718(void *);

void func_L39_0068B6B8(void *menu) {
    func_L39_0067F100(0x210000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(menu, func_00381FF0(0x10C7));
    func_L39_00689D28(menu, func_00381FF0(0x124));
    func_L39_00689DB8(menu, func_00381FF0(0xCD5));
    func_L39_0068AAB8(menu);
    *(s32 *)((u8 *)menu + 0x338) = 0;
    func_L39_0068C718(menu);
}
/* localdecomp:end func_L39_0068B6B8 */
