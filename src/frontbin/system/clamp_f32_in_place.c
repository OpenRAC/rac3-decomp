#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/clamp_f32_in_place.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 *gui_context_construct(s32 *);
extern s32 gui_page_init();
extern s32 gui_page_has_element();
/* --- end of declarations from other files --- */

typedef int u128_3E0190 __attribute__((mode(TI)));
typedef struct { u128_3E0190 q0; f32 f10; f32 f14; f32 f18; f32 f1C; } P_3E0190;
typedef struct { u8 pad[0x38]; s32 f38; u8 pad2[0x28]; u8 *f64; } G_3E0190;
typedef struct { u8 pad[0xB0]; f32 fB0; } H_3E0190;
typedef struct { f32 v[4]; } V4_3E0190;
typedef struct { V4_3E0190 v0; u8 pad[0x370]; f32 f380[4]; f32 f390[4]; f32 f3A0[4]; } M_3E0190;
extern G_3E0190 moby_display_holder;
extern H_3E0190 front_render_view;
extern M_3E0190 front_camera_views;
extern u8 D_002224A0[];
extern f32 D_001D5BC8;
extern f32 D_001D5BCC;
extern void view_projection_setup();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);
extern void vec_set_length(void *, void *, f32);
extern void camera_publish_view(s32);

LINKER_REMNANT("asm/remnants", func_003E58A8);

/* localdecomp:start func_003E58C0 */
/* Clamps *p to the range lo to hi. */
void clamp_f32_in_place(f32 *value, f32 lo, f32 hi) {
    *value = (*value < lo) ? lo : *value;
    *value = (hi < *value) ? hi : *value;
}
/* localdecomp:end func_003E58C0 */

/* localdecomp:start func_003E58F8 */
extern s32 gui_page_find_element();
 
/* Returns 1 when the GUI page has an element with the given id (the id is passed through to
   `gui_page_find_element`). */
s32 gui_page_has_element(void **page) {
    return gui_page_find_element(page) != 0;
}
/* localdecomp:end func_003E58F8 */

/* localdecomp:start func_003E5918 */
/* Sets *p to 0 and returns p; probably a null-initializing constructor for a handle. */
s32 *gui_context_construct(s32 *handle) {
    *handle = 0;
    return handle;
}
/* localdecomp:end func_003E5918 */

/* localdecomp:start func_003E5928 */
typedef struct { u8 p0[0x50]; s32 *arr[35]; u8 pad[0x41DC - 0xDC]; } GuiStaticContext;
extern GuiStaticContext gui_static_contexts_003E5928[];
extern GuiStaticContext gui_static_contexts_end[];
extern s32 gui_object_release();
/* Exit handler for the five GUI pages: releases every element held in their 35 root slots, last
   page and last slot first. */
void gui_pages_destruct(void) {
    GuiStaticContext *pages = gui_static_contexts_003E5928;
    GuiStaticContext *page;
    s32 **slot;
    if (pages != 0) {
        page = gui_static_contexts_end;
        if (page != pages) {
            do {
                page--;
                if (page->arr != 0) {
                    slot = page->arr + 35;
                    if (page->arr != slot) {
                        do {
                            slot--;
                            if (*slot) gui_object_release(*slot);
                            *slot = 0;
                        } while (page->arr != slot);
                    }
                }
            } while (page != gui_static_contexts_003E5928);
        }
    }
}
/* localdecomp:end func_003E5928 */

/* localdecomp:start func_003E59C8 */
extern u8 gui_static_contexts[];
extern s32 gui_contexts_constructed;
extern void *gui_element_table_construct();
extern s32 libc_atexit();
extern void gui_pages_destruct();
/* Returns GUI page idx, constructing all five pages (empty root slots and element tables) and
   registering their exit handler on first use. */
void *gui_page_get(s32 index) {
    u8 *page;
    s32 *slot;
    s32 n, j;
    if (gui_contexts_constructed == 0) {
        page = gui_static_contexts;
        n = 4;
        do {
            slot = (s32 *)(page + 0x50);
            for (j = 0x22; j != -1; j--) *slot++ = 0;
            gui_element_table_construct(page + 0x1C4);
            gui_element_table_construct(page + 0x21CC);
            page += 0x41DC;
            n--;
        } while (n != -1);
        gui_contexts_constructed = 1;
        libc_atexit(gui_pages_destruct);
    }
    return gui_static_contexts + index * 0x41DC;
}
/* localdecomp:end func_003E59C8 */

/* localdecomp:start func_003E5AA0 */
typedef struct { u8 b[16]; } GuiContextHeader;
typedef struct { GuiContextHeader hdr; s32 a[16]; s32 b[16]; u8 p90[0x4C]; s32 c[16]; s32 d[16]; s32 e[16]; u8 f[16]; u8 g[16]; s32 f1BC; u32 f1C0; u8 p1C4[0x41D4 - 0x1C4]; s32 f41D4; s32 f41D8; } GuiContextState;
extern void gui_page_reset();
/* Initializes GUI page number mode (below 5) and stores it in *o: clears its slots and screen
   tables, records its index and resets it. Returns 1, or 0 for a bad index. */
s32 gui_page_init(GuiContextState **page, u32 index) {
    GuiContextHeader tmp;
    s32 i;
    if (index < 5) {
        *page = gui_page_get(index);
        (*page)->hdr = tmp;
        for (i = 0; i < 16; i++) (*page)->a[i] = 0;
        for (i = 0; i < 16; i++) *(s32 *)((u8 *)(*page) + i * 4 + 0x50) = 0;
        for (i = 0; i < 16; i++) {
            (*page)->c[i] = 0;
            (*page)->d[i] = 0;
            (*page)->e[i] = 0;
            (*page)->f[i] = 0;
            (*page)->g[i] = 0;
        }
        (*page)->f1BC = 0;
        (*page)->f1C0 = 0;
        (*page)->f41D4 = 0;
        (*page)->f1C0 = index;
        (*page)->f41D8 = 0;
        gui_page_reset(page);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E5AA0 */

/* localdecomp:start func_003E5BD0 */
/* Returns the page's index (+0x1C0). */
s32 gui_page_index(void **page) {
    return *(s32 *)((u8 *)*page + 0x1C0);
}
/* localdecomp:end func_003E5BD0 */

LINKER_REMNANT("asm/remnants", func_003E5BE0);

/* localdecomp:start func_003E5BF0 */
typedef struct { u8 pad[0x10]; s32 a[16]; } GuiContextWordTable;
/* Zeroes the 16 words at +0x10 of the page. */
void gui_context_clear_word_table(GuiContextWordTable **page) {
    s32 i;
    for (i = 0; i < 16; i++) (*page)->a[i] = 0;
}
/* localdecomp:end func_003E5BF0 */

/* localdecomp:start func_003E5C20 */
extern void gui_screen_reset_state(void *);

/* Empties all 16 screen places of the page: marks each running screen stopped, then clears the
   current, pending and close-request entries of the place. */
void gui_page_clear_screens(s32 *page) {
    s32 offset;
    s32 screen;
    s32 i;
    void *base;

    i = 0;
    do {
        offset = i * 4;
        screen = (*(s32 *)((u8 *)((*page + offset)) + 0xDC));
        if (screen != 0) {
            gui_screen_reset_state(screen);
        }
        (*(s32 *)((u8 *)((*page + offset)) + 0xDC)) = 0;
        (*(s32 *)((u8 *)((*page + offset)) + 0x11C)) = 0;
        (*(s32 *)((u8 *)((*page + offset)) + 0x15C)) = 0;
        (*(s8 *)((u8 *)((*page + i)) + 0x1AC)) = 0;
        base = *page + i;
        i += 1;
        (*(s8 *)((u8 *)(base) + 0x19C)) = 0;
    } while (i < 0x10);
}
/* localdecomp:end func_003E5C20 */

/* localdecomp:start func_003E5CC0 */
/* Returns the screen place currently being run (+0x1BC), or -1 outside the page's update and
   draw. */
s32 gui_page_current_place(void **page) {
    return *(s32 *)((u8 *)*page + 0x1BC);
}
/* localdecomp:end func_003E5CC0 */

/* localdecomp:start func_003E5CD0 */
typedef struct { u8 pad[0xDC]; s32 arr[1]; } GuiPageScreenList;
 
/* Returns the screen running in place i of the page. */
s32 gui_page_screen(GuiPageScreenList **page, s32 place) {
    return (*page)->arr[place];
}
/* localdecomp:end func_003E5CD0 */
