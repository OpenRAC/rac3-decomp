#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/clamp_f32_in_place.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/frontbin_records.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/moby.h"
#include "structs/ui_types.h"
#include "structs/globals_render.h"
#include "structs/network_types.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 *gui_context_construct(s32 *);
extern s32 gui_page_init();
extern s32 gui_page_has_element();
/* --- end of declarations from other files --- */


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
typedef struct {
    /* 0x0000 */ u8 unk_00[0x50];
    /* 0x0050 */ s32 *arr[35];
    /* 0x00DC */ u8 pad[GUI_CONTEXT_SIZE - 0xDC];
} GuiStaticContext;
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
#ifdef VERSION_ASIA
extern u8 gui_static_contexts[];
extern s32 gui_contexts_constructed;
extern void *gui_element_table_construct();
extern s32 libc_atexit();
extern void gui_pages_destruct();
void *gui_page_get(s32 index) {
    u8 *context;
    s32 *slot;
    s32 contexts_left, i;
    if (gui_contexts_constructed == 0) {
        context = gui_static_contexts;
        contexts_left = 4;
        do {
            slot = (s32 *)(context + 0x50);
            for (i = 0x22; i != -1; i--) *slot++ = 0;
            gui_element_table_construct(context + 0x1C4);
            gui_element_table_construct(context + 0x21CC);
            context += GUI_CONTEXT_SIZE;
            contexts_left--;
        } while (contexts_left != -1);
        gui_contexts_constructed = 1;
        libc_atexit(gui_pages_destruct);
    }
    return gui_static_contexts + index * GUI_CONTEXT_SIZE;
}
#else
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
#endif
/* localdecomp:end func_003E59C8 */

/* localdecomp:start func_003E5AA0 */
typedef struct {
    /* 0x0000 */ GuiContextHeader hdr;
    /* 0x0010 */ s32 a[16];
    /* 0x0050 */ s32 b[16];
    /* 0x0090 */ u8 unk_90[0x4C];
    /* 0x00DC */ s32 c[16];
    /* 0x011C */ s32 d[16];
    /* 0x015C */ s32 e[16];
    /* 0x019C */ u8 f[16];
    /* 0x01AC */ u8 g[16];
    /* 0x01BC */ s32 unk_1BC;
    /* 0x01C0 */ u32 unk_1C0;
    /* 0x01C4 */ u8 unk_1C4[0x41D4 - 0x1C4];
    /* 0x41D4 */ s32 unk_41D4;
    /* 0x41D8 */ s32 unk_41D8;
#ifdef VERSION_ASIA
    /* 0x41DC */ u8 wide_correction;
#endif
} GuiContextState;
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
        for (i = 0; i < 16; i++) ((s32 *)(*page))[i + 20] = 0;
        for (i = 0; i < 16; i++) {
            (*page)->c[i] = 0;
            (*page)->d[i] = 0;
            (*page)->e[i] = 0;
            (*page)->f[i] = 0;
            (*page)->g[i] = 0;
        }
        (*page)->unk_1BC = 0;
        (*page)->unk_1C0 = 0;
        (*page)->unk_41D4 = 0;
        (*page)->unk_1C0 = index;
        (*page)->unk_41D8 = 0;
#ifdef VERSION_ASIA
        (*page)->wide_correction = 1;
#endif
        gui_page_reset(page);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E5AA0 */

/* localdecomp:start func_003E5BD0 */
/* Returns the page's index. */
s32 gui_page_index(void **page) {
    return ((struct GuiPageCurrentPlacePage *)*page)->unk_1C0;
}
/* localdecomp:end func_003E5BD0 */

LINKER_REMNANT("asm/remnants", func_003E5BE0);

/* localdecomp:start func_003E5BF0 */
/* Zeroes the 16 words of the page. */
void gui_context_clear_word_table(GuiContextWordTable **page) {
    s32 i;
    for (i = 0; i < 16; i++) (*page)->a[i] = 0;
}
/* localdecomp:end func_003E5BF0 */

/* localdecomp:start func_003E5C20 */
extern void gui_screen_reset_state(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x19C];
    /* 0x19C */ s8 unk_19C;
} ClampF32InPlaceBase;

typedef struct {
    /* 0x000 */ u8 pad_00[0x1AC];
    /* 0x1AC */ s8 unk_1AC;
} ClampF32InPlaceData;


/* Empties all 16 screen places of the page: marks each running screen stopped, then clears the
   current, pending and close-request entries of the place. */
void gui_page_clear_screens(s32 *page) {
    s32 offset;
    s32 screen;
    s32 i;
    ClampF32InPlaceBase *base;

    i = 0;
    do {
        offset = i * 4;
        screen = (((struct GuiPageClearScreensOffset *)(*page + offset))->screen);
        if (screen != 0) {
            gui_screen_reset_state(screen);
        }
        (((struct GuiPageClearScreensOffset *)(*page + offset))->screen) = 0;
        (((struct GuiPageClearScreensOffset *)(*page + offset))->unk_11C) = 0;
        (((struct GuiPageClearScreensOffset *)(*page + offset))->unk_15C) = 0;
        (((ClampF32InPlaceData *)(*page + i))->unk_1AC) = 0;
        base = *page + i;
        i += 1;
        (base->unk_19C) = 0;
    } while (i < 0x10);
}
/* localdecomp:end func_003E5C20 */

/* localdecomp:start func_003E5CC0 */
/* Returns the screen place currently being run, or -1 outside the page's update and draw. */
s32 gui_page_current_place(void **page) {
    return ((struct GuiPageCurrentPlacePage *)*page)->unk_1BC;
}
/* localdecomp:end func_003E5CC0 */

/* localdecomp:start func_003E5CD0 */
typedef struct {
    /* 0x00 */ u8 pad[0xDC];
    /* 0xDC */ s32 arr[1];
} GuiPageScreenList;
 
/* Returns the screen running in place i of the page. */
s32 gui_page_screen(GuiPageScreenList **page, s32 place) {
    return (*page)->arr[place];
}
/* localdecomp:end func_003E5CD0 */
