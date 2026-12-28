#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/clamp_f32_boot.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"
#include "structs/moby.h"
#include "structs/network_types.h"
#include "structs/system_types.h"
#include "structs/frontbin_records.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 *gui_context_construct(s32 *);
extern s32 gui_page_init();
extern s32 gui_page_has_element();
/* --- end of declarations from other files --- */


LINKER_REMNANT("asm/boot_elf/remnants", func_003E5C60);

/* localdecomp:start func_003E5C78 */
/* Clamps *p to the range lo to hi. */
void clamp_f32_in_place(f32 *value, f32 lo, f32 hi) {
    *value = (*value < lo) ? lo : *value;
    *value = (hi < *value) ? hi : *value;
}
/* localdecomp:end func_003E5C78 */

/* localdecomp:start func_003E5CB0 */
extern s32 gui_page_find_element();
 
/* Returns 1 if the context already has an element with the id passed through in the second
   argument register, else 0. */
s32 gui_page_has_element(void **context) {
    return gui_page_find_element(context) != 0;
}
/* localdecomp:end func_003E5CB0 */

/* localdecomp:start func_003E5CD0 */
/* Clears the word at p and returns p. */
s32 *gui_context_construct(s32 *ref) {
    *ref = 0;
    return ref;
}
/* localdecomp:end func_003E5CD0 */

/* localdecomp:start func_003E5CE0 */
#ifdef VERSION_ASIA
typedef struct {
     u8 unk_00[0x50];
     s32 *arr[35];
     u8 pad[GUI_CONTEXT_SIZE - 0xDC];
} GuiStaticContext;
extern GuiStaticContext gui_static_contexts_003E5CE0[];
extern GuiStaticContext gui_static_contexts_end[];
extern s32 func_003E74D0();
void gui_pages_destruct(void) {
    GuiStaticContext *pages = gui_static_contexts_003E5CE0;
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
                            if (*slot) func_003E74D0(*slot);
                            *slot = 0;
                        } while (page->arr != slot);
                    }
                }
            } while (page != gui_static_contexts_003E5CE0);
        }
    }
}
#else
typedef struct {
    /* 0x0000 */ u8 unk_00[0x50];
    /* 0x0050 */ s32 *arr[35];
    /* 0x00DC */ u8 pad[0x41DC - 0xDC];
} O_3E03D8;
extern O_3E03D8 gui_static_contexts_003E5CE0[];
extern O_3E03D8 gui_static_contexts_end[];
extern s32 gui_object_release();
/* Exit handler: walks the four GUI contexts from last to first and releases every element
   reference held in their 35 slots. */
void gui_pages_destruct(void) {
    O_3E03D8 *contexts = gui_static_contexts_003E5CE0;
    O_3E03D8 *context;
    s32 **slot;
    if (contexts != 0) {
        context = gui_static_contexts_end;
        if (context != contexts) {
            do {
                context--;
                if (context->arr != 0) {
                    slot = context->arr + 35;
                    if (context->arr != slot) {
                        do {
                            slot--;
                            if (*slot) gui_object_release(*slot);
                            *slot = 0;
                        } while (context->arr != slot);
                    }
                }
            } while (context != gui_static_contexts_003E5CE0);
        }
    }
}
#endif
/* localdecomp:end func_003E5CE0 */

/* localdecomp:start func_003E5D80 */
extern u8 gui_static_contexts[];
extern s32 gui_contexts_constructed;
extern void *gui_element_table_construct();
extern s32 libc_atexit();
extern void gui_pages_destruct();
/* Returns GUI context number index of the four static ones (0x41DC bytes each). On first use
   clears their slots, constructs their two hash tables and registers the exit handler. */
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
/* localdecomp:end func_003E5D80 */

/* localdecomp:start func_003E5E58 */
#ifdef VERSION_ASIA
typedef struct {
     GuiContextHeader hdr;
     s32 a[16];
     s32 b[16];
     u8 unk_90[0x4C];
     s32 c[16];
     s32 d[16];
     s32 e[16];
     u8 f[16];
     u8 g[16];
     s32 unk_1BC;
     u32 unk_1C0;
     u8 unk_1C4[0x41D4 - 0x1C4];
     s32 unk_41D4;
     s32 unk_41D8;
     u8 wide_correction;
} GuiContextState;
extern void func_003E6238();
s32 gui_page_init(GuiContextState **page, u32 index) {
    GuiContextHeader tmp;
    s32 i;
    if (index < 5) {
        *page = func_003E5D80(index);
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
        (*page)->wide_correction = 1;
        func_003E6238(page);
        return 1;
    }
    return 0;
}
#else
typedef struct {
    /* 0x0000 */ MpMatchStateReceiveView hdr;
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
} GuiContextState;
extern void gui_page_reset();
/* Binds *context_ref to static GUI context number index (0-4), clears its slot and screen
   tables, records its index and resets it. Returns 0 for an index of 5 or more. The 16-byte
   header is copied from an unset local before the reset overwrites it. */
s32 gui_page_init(GuiContextState **context_ref, u32 index) {
    MpMatchStateReceiveView header;
    s32 i;
    if (index < 5) {
        *context_ref = gui_page_get(index);
        /* BUG: header is never set, so this copies what was left on the stack. */
        (*context_ref)->hdr = header;
        for (i = 0; i < 16; i++) (*context_ref)->a[i] = 0;
        for (i = 0; i < 16; i++) ((s32 *)(*context_ref))[i + 20] = 0;
        for (i = 0; i < 16; i++) {
            (*context_ref)->c[i] = 0;
            (*context_ref)->d[i] = 0;
            (*context_ref)->e[i] = 0;
            (*context_ref)->f[i] = 0;
            (*context_ref)->g[i] = 0;
        }
        (*context_ref)->unk_1BC = 0;
        (*context_ref)->unk_1C0 = 0;
        (*context_ref)->unk_41D4 = 0;
        (*context_ref)->unk_1C0 = index;
        (*context_ref)->unk_41D8 = 0;
        gui_page_reset(context_ref);
        return 1;
    }
    return 0;
}
#endif
/* localdecomp:end func_003E5E58 */

/* localdecomp:start func_003E5F88 */
/* Returns the context's own index. */
s32 gui_page_index(void **context_ref) {
    return ((struct GuiPageCurrentPlaceContextRef *)*context_ref)->unk_1C0;
}
/* localdecomp:end func_003E5F88 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5F98);

/* localdecomp:start func_003E5FA8 */
/* Clears the 16 words of the context. */
void gui_context_clear_word_table(ClampF32BootView **context_ref) {
    s32 i;
    for (i = 0; i < 16; i++) (*context_ref)->a[i] = 0;
}
/* localdecomp:end func_003E5FA8 */

/* localdecomp:start func_003E5FD8 */
extern void gui_screen_reset_state(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x19C];
    /* 0x19C */ s8 unk_19C;
} ClampF32BootByteBase;

typedef struct {
    /* 0x000 */ u8 pad_00[0x1AC];
    /* 0x1AC */ s8 unk_1AC;
} ClampF32BootData;


/* Empties the context's 16 screen places: resets the state of each running screen, then clears
   the running, queued and drawn entries and the two per-place flag bytes. */
void gui_page_clear_screens(s32 *context_ref) {
    s32 offset;
    s32 screen;
    s32 i;
    ClampF32BootByteBase *byte_base;

    i = 0;
    do {
        offset = i * 4;
        screen = (((struct GuiPageClearScreensOffset *)(*context_ref + offset))->screen);
        if (screen != 0) {
            gui_screen_reset_state(screen);
        }
        (((struct GuiPageClearScreensOffset *)(*context_ref + offset))->screen) = 0;
        (((struct GuiPageClearScreensOffset *)(*context_ref + offset))->unk_11C) = 0;
        (((struct GuiPageClearScreensOffset *)(*context_ref + offset))->unk_15C) = 0;
        (((ClampF32BootData *)(*context_ref + i))->unk_1AC) = 0;
        byte_base = *context_ref + i;
        i += 1;
        (byte_base->unk_19C) = 0;
    } while (i < 0x10);
}
/* localdecomp:end func_003E5FD8 */

/* localdecomp:start func_003E6078 */
/* Returns the index of the screen place currently being run, -1 when none is. */
s32 gui_page_current_place(void **context_ref) {
    return ((struct GuiPageCurrentPlaceContextRef *)*context_ref)->unk_1BC;
}
/* localdecomp:end func_003E6078 */

/* localdecomp:start func_003E6088 */
typedef struct {
    /* 0x00 */ u8 pad[0xDC];
    /* 0xDC */ s32 arr[1];
} S_3E0780;
 
/* Returns the running screen in place i of the context. */
s32 gui_page_screen(S_3E0780 **context_ref, s32 place) {
    return (*context_ref)->arr[place];
}
/* localdecomp:end func_003E6088 */
