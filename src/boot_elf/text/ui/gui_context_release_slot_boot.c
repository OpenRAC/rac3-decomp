#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "structs/ui_types.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gui_page_add_element();
extern void gui_page_add_element(void **, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3E5C60.c's earlier functions */
extern s32 gui_page_find_element();
extern s32 gui_object_release();
extern void gui_page_reset();
extern s32 gui_page_index(void **p);
extern void gui_context_clear_word_table(ClampF32BootView **p);
extern void gui_page_clear_screens(s32 *arg0);
extern s32 gui_page_current_place(void **p);

/* localdecomp:start func_003E6178 */
extern s32 gui_page_index();
extern s32 gui_page_element_sweep(s32);
extern s32 gui_sweep_all();
/* Releases the element in the given root slot (under 35) and empties the slot, then runs four
   full passes of the context's element sweep so that elements left without references are
   destroyed. Returns 0 for a bad slot. */
s32 gui_page_release_root(s32 *context_ref, u32 slot) {
    s32 *entry;
    s32 pass;
    if (slot < 0x23) {
        entry = (s32 *)((u8 *)(slot * 4) + *context_ref);
        entry += 0x14;
        if (*entry) gui_object_release(*entry);
        *entry = 0;
        for (pass = 3; pass >= 0; pass--) {
            gui_sweep_all(gui_page_element_sweep(gui_page_index(context_ref)));
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E6178 */

/* localdecomp:start func_003E6208 */
/* Clears the context's 35 root slots without releasing anything. */
void gui_page_clear_roots(s32 **context_ref) {
    s32 i;
    for (i = 0; i < 35; i++) (*context_ref)[i + 20] = 0;
}
/* localdecomp:end func_003E6208 */

/* localdecomp:start func_003E6238 */
extern GuiContextHeader gui_context_default_header;
extern void gui_element_table_clear();
extern void gui_page_clear_screens();
extern void gui_page_clear_roots();
extern void gui_context_clear_word_table();

typedef struct {
    /* 0x000 */ u8 pad_00[0x1BC];
    /* 0x1BC */ s32 unk_1BC;
} GuiContextReleaseSlotBootContextRef;

/* Resets a GUI context: empties both element tables, its screens, slots and word table, copies
   the default 16-byte header and marks no screen as running. */
void gui_page_reset(u8 **context_ref) {
    GuiContextHeader header;
    gui_element_table_clear(*context_ref + 0x1C4);
    gui_element_table_clear(*context_ref + 0x21CC);
    gui_page_clear_screens(context_ref);
    gui_page_clear_roots(context_ref);
    gui_context_clear_word_table(context_ref);
    header = gui_context_default_header;
    *(GuiContextHeader *)*context_ref = header;
    ((GuiContextReleaseSlotBootContextRef *)(*context_ref))->unk_1BC = -1;
}
/* localdecomp:end func_003E6238 */

/* localdecomp:start func_003E62E0 */
typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 unk_50;
} GuiContextReleaseSlotBootContext;
/*
 * Second loop: the entry is read twice through two differently built addresses, the test through y
 * = x + 0x50; *(y + o) and the argument through *(x + o + 0x50). cse1 keeps them apart; combine
 * turns both into (plus sll o), and the post-reload cse makes the later one retail's `move $v1,
 * $a2` copy (the argument's add was hoisted above the test by sched1). USES INLINE ASM: a register
 * fence `__asm__("" : "+r"(x));` on x = j << 2 (the empty-asm barrier form listed under "Forms
 * still under review" in Matching-Patterns).
 */
typedef struct {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 *E[35];
    /* 0x0DC */ s32 A[16];
    /* 0x11C */ s32 B[16];
    /* 0x15C */ u8 pad1[0x50];
    /* 0x1AC */ u8 C[16];
    /* 0x1BC */ s32 unk_1BC;
} GuiContext;
extern s32 gui_screen_state();
extern void gui_screen_run_stop();
extern void gui_screen_run_start();
extern void gui_screen_set_state();
extern void gui_screen_run_update();
extern s32 gui_element_update_if_visible();
/*
 * Per-frame update of a GUI context: for each of the 16 screen places, ends a screen that has
 * turned itself off, starts the queued one (unless the place is flagged to drop it) and updates
 * the running one; then updates the elements in the 35 root slots. Flags: the file's own (no
 * override). Same mechanism as `gui_page_draw`'s match.
 */
void gui_page_update(GuiContext **context_ref) {
    s32 i;
    s32 slot;
    for (i = 0; i < 16; i++) {
        (*context_ref)->unk_1BC = i;
        if ((*context_ref)->A[i] != 0 && gui_screen_state((*context_ref)->A[i]) == 0) {
            gui_screen_run_stop((*context_ref)->A[i]);
            (*context_ref)->A[i] = 0;
        }
        if ((*context_ref)->B[i] != 0 || (*context_ref)->C[i] != 0) {
            if ((*context_ref)->A[i] == 0) {
                if ((*context_ref)->C[i] != 0) {
                    (*context_ref)->B[i] = 0;
                    (*context_ref)->C[i] = 0;
                    goto L;
                }
                (*context_ref)->A[i] = (*context_ref)->B[i];
                gui_screen_run_start((*context_ref)->A[i]);
                gui_screen_set_state((*context_ref)->A[i], 1);
                (*context_ref)->B[i] = 0;
            } else {
                goto M;
            }
        }
L:
        if ((*context_ref)->A[i] != 0) {
M:
            if (gui_screen_state((*context_ref)->A[i]) == 1) {
                gui_screen_run_update((*context_ref)->A[i]);
            }
        }
    }
    (*context_ref)->unk_1BC = -1;
    for (slot = 0; slot < 35; slot++) {
        GuiContext *context = *context_ref;
        s32 slot_offset, entry_offset;
        slot_offset = slot << 2;
        __asm__("" : "+r"(slot_offset));
        entry_offset = slot_offset + 0x50;
        if (*(s32 **)(entry_offset + (s32)context) != 0) {
            gui_element_update_if_visible((s32 *)((GuiContextReleaseSlotBootContext *)(slot_offset + (s32)context))->unk_50, context);
        }
    }
}
/* localdecomp:end func_003E62E0 */

/* localdecomp:start func_003E6480 */
/*
 * Loop 2: the entry is loaded twice in the source (test through x + bb + 0x50, call argument
 * through a separate y = x + 0x50; *(y + bb)), so cse1 keeps two loads; combine then makes both
 * addresses (plus sll bb) and the post-reload cse deletes the second add and turns the second load
 * into retail's `move $a0, $v1` in the jal slot. x = j << 2 as its own statement gives the sll
 * retail's $a0. It is the documented empty-asm barrier form ("Forms still under review" in
 * Matching-Patterns), so flag it for review when inserting.
 */
typedef struct {
    /* 0x0000 */ u8 unk_00[0x50];
    /* 0x0050 */ s32 a[0x23];
    /* 0x00DC */ s32 b[16];
    /* 0x011C */ u8 p1[0x1BC - 0xDC - 0x40];
    /* 0x01BC */ s32 state_type_frames;
    /* 0x01C0 */ u8 p2[0x41D8 - 0x1C0];
    /* 0x41D8 */ s32 unk_41D8;
#ifdef VERSION_ASIA
    /* 0x41DC */ u8 wide_correction;
#endif
} O_3E0B78;
extern void gui_screen_run_pre_draw();
extern void gui_screen_run_post_draw();
extern void gui_element_draw_if_visible();

typedef struct {
    /* 0x00 */ u8 pad_00[0xDC];
    /* 0xDC */ s32 screen;
} GuiContextReleaseSlotBootOffset;


/*
 * Draws a GUI context: calls each running screen's first draw callback, draws the elements in the
 * root slots (skipped while the hold-off count is positive, which counts down instead) and then
 * calls each screen's second draw callback. Flags: the file's own (no override).
 */
extern void widget3d_set_wide_correction(s32);
void gui_page_draw(O_3E0B78 **context_ref) {
    s32 i, slot, k;
    s32 hold_frames, slot_offset, offset, context;
    for (i = 0; i < 16; i++) {
        offset = i << 2;
        (*context_ref)->state_type_frames = i;
        if (((GuiContextReleaseSlotBootOffset *)((u8 *)*context_ref + offset))->screen != 0) {
            if (gui_screen_state(((GuiContextReleaseSlotBootOffset *)((u8 *)*context_ref + offset))->screen) == 1) {
                gui_screen_run_pre_draw(((GuiContextReleaseSlotBootOffset *)((u8 *)*context_ref + offset))->screen);
            }
        }
    }
#ifdef VERSION_ASIA
    widget3d_set_wide_correction((*context_ref)->wide_correction);
#endif
    hold_frames = (*context_ref)->unk_41D8;
    if (hold_frames <= 0) {
        (*context_ref)->state_type_frames = -1;
        for (slot = 0; slot < 0x23; slot++) {
            context = (s32)*context_ref;
            slot_offset = slot << 2;
            if (((GuiContextReleaseSlotBootContext *)(slot_offset + context))->unk_50 != 0) {
                s32 y = slot_offset + 0x50;
                gui_element_draw_if_visible(*(s32 *)(y + context), context);
                __asm__ __volatile__("");
                do { } while (0);
            }
        }
    } else {
        (*context_ref)->unk_41D8 = hold_frames - 1;
    }
    for (k = 0; k < 16; k++) {
        offset = k << 2;
        (*context_ref)->state_type_frames = k;
        if (((GuiContextReleaseSlotBootOffset *)((u8 *)*context_ref + offset))->screen != 0) {
            if (gui_screen_state(((GuiContextReleaseSlotBootOffset *)((u8 *)*context_ref + offset))->screen) == 1) {
                gui_screen_run_post_draw(((GuiContextReleaseSlotBootOffset *)((u8 *)*context_ref + offset))->screen);
            }
        }
    }
    (*context_ref)->state_type_frames = -1;
}
/* localdecomp:end func_003E6480 */

/* localdecomp:start func_003E65C8 */
typedef struct {
    /* 0x000 */ u8 pad[0xDC];
    /* 0x0DC */ s32 A[16];
    /* 0x11C */ s32 B[16];
} O_003E0CC0;
/* Queues the screen in the first place with nothing running or queued, provided its state is
   still 0. Returns the place's index, or -1. */
s32 gui_page_queue_screen(O_003E0CC0 **context_ref, s32 screen) {
    s32 place = -1;
    s32 i;
    if (gui_screen_state(screen) == 0) {
        for (i = 0; i < 16; i++) {
            if ((*context_ref)->A[i] == 0 && (*context_ref)->B[i] == 0) {
                (*context_ref)->B[i] = screen;
                place = i;
                break;
            }
        }
    }
    return place;
}
/* localdecomp:end func_003E65C8 */

/* localdecomp:start func_003E6680 */
typedef struct {
    /* 0x000 */ u8 pad[0x11C];
    /* 0x11C */ s32 slots[36];
    /* 0x1AC */ u8 used[1];
} T_3E0D78;
typedef struct {
    /* 0x00 */ T_3E0D78 *context;
} S_3E0D78;
/* Queues the screen as the successor in the place now being run, if nothing is queued there and
   the place is not flagged as closing. Returns 1 if it did. */
s32 gui_page_set_next_screen(S_3E0D78 *context_ref, s32 screen) {
    s32 place = gui_page_current_place(context_ref);
    T_3E0D78 *context;
    if (place < 0) return 0;
    context = context_ref->context;
    if (context->slots[place] != 0) return 0;
    if (context->used[place] != 0) return 0;
    context->slots[place] = screen;
    return 1;
}
/* localdecomp:end func_003E6680 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E66F8);

/* localdecomp:start func_003E6700 */
extern s32 gui_element_table_insert();
 
/* Adds an element to the context's element table under the given id. The insert result is left
   in the return register for callers to test. */
void gui_page_add_element(void **context_ref, s32 element, s32 id) {
    gui_element_table_insert((u8 *)*context_ref + 0x1C4, id, element);
}
/* localdecomp:end func_003E6700 */

/* localdecomp:start func_003E6730 */
extern void *gui_element_table_find();
 
/* Looks up an element by id in the context's element table; the id is passed through in the
   second argument register. Returns 0 if absent. */
s32 gui_page_find_element(void **context_ref) {
    return gui_element_table_find((u8 *)*context_ref + 0x1C4);
}
/* localdecomp:end func_003E6730 */

/* localdecomp:start func_003E6750 */
typedef struct {
    u8 pad0[0xDC];
    s32 a[16];
    s32 b[16];
    u8 pad1[0x50];
    u8 c[16];
} S_3E0E48;
/* Closes the screen in the given place: drops any queued successor and flags the place so none
   is started. Returns 1 if a screen was running there and it was not already flagged. */
s32 gui_page_close_screen(void *context_ref, s32 place) {
    S_3E0E48 *context = *(S_3E0E48 **)context_ref;
    s32 closed = 0;
    if (context->a[place] != 0 && context->c[place] == 0) {
        context->b[place] = 0;
        (*(S_3E0E48 **)context_ref)->c[place] = 1;
        closed = 1;
    }
    return closed;
}
/* localdecomp:end func_003E6750 */
