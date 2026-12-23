#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/clamp_f32_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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
extern H_3E0190 render_view_state;
extern M_3E0190 camera_views;
extern u8 D_002224A0[];
extern f32 cutscene_camera_fov_scale;
extern f32 cutscene_camera_pull_back;
extern void view_projection_setup();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);
extern void vec_set_length(void *, void *, f32);
extern void camera_publish_view(s32);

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
typedef struct { u8 p0[0x50]; s32 *arr[35]; u8 pad[0x41DC - 0xDC]; } O_3E03D8;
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
            context += 0x41DC;
            contexts_left--;
        } while (contexts_left != -1);
        gui_contexts_constructed = 1;
        libc_atexit(gui_pages_destruct);
    }
    return gui_static_contexts + index * 0x41DC;
}
/* localdecomp:end func_003E5D80 */

/* localdecomp:start func_003E5E58 */
typedef struct { u8 b[16]; } B16_003E0550;
typedef struct { B16_003E0550 hdr; s32 a[16]; s32 b[16]; u8 p90[0x4C]; s32 c[16]; s32 d[16]; s32 e[16]; u8 f[16]; u8 g[16]; s32 f1BC; u32 f1C0; u8 p1C4[0x41D4 - 0x1C4]; s32 f41D4; s32 f41D8; } GuiContextState;
extern void gui_page_reset();
/* Binds *context_ref to static GUI context number index (0-4), clears its slot and screen
   tables, records its index and resets it. Returns 0 for an index of 5 or more. The 16-byte
   header is copied from an unset local before the reset overwrites it. */
s32 gui_page_init(GuiContextState **context_ref, u32 index) {
    B16_003E0550 header;
    s32 i;
    if (index < 5) {
        *context_ref = gui_page_get(index);
        (*context_ref)->hdr = header;
        for (i = 0; i < 16; i++) (*context_ref)->a[i] = 0;
        for (i = 0; i < 16; i++) *(s32 *)((u8 *)(*context_ref) + i * 4 + 0x50) = 0;
        for (i = 0; i < 16; i++) {
            (*context_ref)->c[i] = 0;
            (*context_ref)->d[i] = 0;
            (*context_ref)->e[i] = 0;
            (*context_ref)->f[i] = 0;
            (*context_ref)->g[i] = 0;
        }
        (*context_ref)->f1BC = 0;
        (*context_ref)->f1C0 = 0;
        (*context_ref)->f41D4 = 0;
        (*context_ref)->f1C0 = index;
        (*context_ref)->f41D8 = 0;
        gui_page_reset(context_ref);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E5E58 */

/* localdecomp:start func_003E5F88 */
/* Returns the context's own index (+0x1C0). */
s32 gui_page_index(void **context_ref) {
    return *(s32 *)((u8 *)*context_ref + 0x1C0);
}
/* localdecomp:end func_003E5F88 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5F98);

/* localdecomp:start func_003E5FA8 */
typedef struct { u8 pad[0x10]; s32 a[16]; } S_3E06A0;
/* Clears the 16 words at +0x10 of the context. */
void gui_context_clear_word_table(S_3E06A0 **context_ref) {
    s32 i;
    for (i = 0; i < 16; i++) (*context_ref)->a[i] = 0;
}
/* localdecomp:end func_003E5FA8 */

/* localdecomp:start func_003E5FD8 */
extern void gui_screen_reset_state(void *);

/* Empties the context's 16 screen places: resets the state of each running screen, then clears
   the running, queued and drawn entries and the two per-place flag bytes. */
void gui_page_clear_screens(s32 *context_ref) {
    s32 offset;
    s32 screen;
    s32 i;
    void *byte_base;

    i = 0;
    do {
        offset = i * 4;
        screen = (*(s32 *)((u8 *)((*context_ref + offset)) + 0xDC));
        if (screen != 0) {
            gui_screen_reset_state(screen);
        }
        (*(s32 *)((u8 *)((*context_ref + offset)) + 0xDC)) = 0;
        (*(s32 *)((u8 *)((*context_ref + offset)) + 0x11C)) = 0;
        (*(s32 *)((u8 *)((*context_ref + offset)) + 0x15C)) = 0;
        (*(s8 *)((u8 *)((*context_ref + i)) + 0x1AC)) = 0;
        byte_base = *context_ref + i;
        i += 1;
        (*(s8 *)((u8 *)(byte_base) + 0x19C)) = 0;
    } while (i < 0x10);
}
/* localdecomp:end func_003E5FD8 */

/* localdecomp:start func_003E6078 */
/* Returns the index of the screen place currently being run (+0x1BC), -1 when none is. */
s32 gui_page_current_place(void **context_ref) {
    return *(s32 *)((u8 *)*context_ref + 0x1BC);
}
/* localdecomp:end func_003E6078 */

/* localdecomp:start func_003E6088 */
typedef struct { u8 pad[0xDC]; s32 arr[1]; } S_3E0780;
 
/* Returns the running screen in place i of the context. */
s32 gui_page_screen(S_3E0780 **context_ref, s32 place) {
    return (*context_ref)->arr[place];
}
/* localdecomp:end func_003E6088 */
