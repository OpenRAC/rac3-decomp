#include "common.h"
#include "structs/mp_card_dismiss_format_notice.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_dismiss_format_notice */
typedef struct { u32 lowerFlags:5; u32 cancel:1; u32 middleFlags:7; u32 confirm:1; u32 rest:18; } ResponseFlags;
extern s32 mp_first_card_type[];
extern s32 mp_card_dialog_state_00288778;
extern union { s32 word; ResponseFlags bits; } mp_card_dialog_flags_00288778;
/* mp_dismiss_format_notice: Consume either response and return to the format prompt, or go back
   to card detection on removal. */
void mp_dismiss_format_notice(void) {
    if (mp_first_card_type[0] != 2) { mp_card_dialog_state_00288778 = 4; return; }
    if (mp_card_dialog_flags_00288778.word & 0x2020) {
        mp_card_dialog_state_00288778 = 7;
        mp_card_dialog_flags_00288778.bits.cancel = 0;
        mp_card_dialog_flags_00288778.bits.confirm = 0;
    }
}
/* localdecomp:end mp_dismiss_format_notice */

/* localdecomp:start mp_dismiss_creation_notice */
typedef struct { char pad0[8]; s32 type; } CardType;
extern CardType mp_memcard_block_002887D0;
extern s32 mp_card_dialog_state_002887D0;
extern s32 mp_card_dialog_flags_002887D0;
/* mp_dismiss_creation_notice: Clear both response bits and resume the creation prompt if the
   card remains present. */
void mp_dismiss_creation_notice(void) {
    s32 unused;
    if (mp_memcard_block_002887D0.type != 2) { mp_card_dialog_state_002887D0 = 4; return; }
    if (mp_card_dialog_flags_002887D0 & 0x2020) {
        mp_card_dialog_state_002887D0 = 0xE;
        mp_card_dialog_flags_002887D0 &= ~0x20;
        mp_card_dialog_flags_002887D0 &= ~0x2000;
    }
}
/* localdecomp:end mp_dismiss_creation_notice */

/* localdecomp:start mp_handle_overwrite_choice */
extern s32 mp_first_card_type[];
extern u32 mp_card_dialog_flags_00288828;
extern s32 mp_card_dialog_state_00288828;
extern void mp_clear_card_response(void);
/* mp_handle_overwrite_choice: Select the save state on confirmation, return to slot selection
   on cancellation or restart detection on removal. */
void mp_handle_overwrite_choice(void) {
    s32 nextState;
    if (mp_first_card_type[0] != 2) {
        nextState = 4;
    } else {
        u32 flags = mp_card_dialog_flags_00288828;
        if (flags & 0x20) {
            mp_clear_card_response();
            nextState = 0x12;
        } else if (flags & 0x2000) {
            nextState = 0x1D;
        } else {
            return;
        }
    }
    mp_card_dialog_state_00288828 = nextState;
}
/* localdecomp:end mp_handle_overwrite_choice */

/* localdecomp:start mp_request_slot_probe */
typedef struct { u8 pad0[0x10]; s32 result; u8 pad14[0x148 - 0x14]; s32 cardIndex; } ProbeCard;
extern ProbeCard mp_memcard_block_00288888[];
__asm__(".extern mp_card_load_selection_callback_00288888, 4");
__asm__(".extern mp_card_completion_callback_00288888, 4");
__asm__(".extern mp_card_save_selection_callback, 4");
__asm__(".extern mp_card_save_completion_callback_00288888, 4");
__asm__(".extern mp_card_probe_callback_00288888, 4");
__asm__(".extern mp_card_load_mode, 1");
extern s32 mp_card_load_selection_callback_00288888;
extern s32 mp_card_completion_callback_00288888;
extern s32 mp_card_save_selection_callback;
extern s32 mp_card_save_completion_callback_00288888;
extern s32 mp_card_probe_callback_00288888;
extern s8 mp_card_load_mode;
extern DialogFlags mp_card_dialog_flags_00288888;
extern s8 D_002444F8;
extern s32 mp_remember_card_slot_00288888();
extern void mp_clear_card_response(void);
/* mp_request_slot_probe: Request a card scan for slot and install its completion callback.
   Return 1 if accepted or 0 for a slot of four or greater. */
s32 mp_request_slot_probe(s32 slot, s32 onScanComplete) {
    s32 accepted = mp_remember_card_slot_00288888(slot);
    if (accepted) {
        ProbeCard *card = mp_memcard_block_00288888;
        mp_card_dialog_flags_00288888.probeRequested = 1;
        mp_card_dialog_flags_00288888.loadRequested = 0;
        mp_card_dialog_flags_00288888.saveRequested = 0;
        mp_card_dialog_flags_00288888.messageActive = 0;
        mp_card_probe_callback_00288888 = onScanComplete;
        card->cardIndex = 0;
        card->result = 0;
        mp_card_save_selection_callback = 0;
        mp_card_save_completion_callback_00288888 = 0;
        mp_card_load_selection_callback_00288888 = 0;
        mp_card_completion_callback_00288888 = 0;
        D_002444F8 = 0;
        mp_card_load_mode = 0;
        mp_clear_card_response();
    }
    return accepted;
}
/* localdecomp:end mp_request_slot_probe */

/* localdecomp:start mp_request_slot_save */
__asm__(".extern mp_card_save_selection_callback, 4");
__asm__(".extern mp_card_load_mode, 1");
__asm__(".extern mp_card_save_selection_callback, 4");
__asm__(".extern mp_card_save_completion_callback_00288920, 4");
__asm__(".extern mp_requested_save_slot_00288920, 4");
__asm__(".extern mp_card_load_selection_callback_00288920, 4");
__asm__(".extern mp_card_completion_callback_00288920, 4");
__asm__(".extern mp_card_probe_callback_00288920, 4");
__asm__(".extern mp_card_load_mode, 1");
typedef struct { u8 pad[0x10]; s32 result; u8 padA[0x134]; s32 cardIndex; } SaveCard;
extern void mp_clear_card_response(void);
extern s32 mp_card_save_selection_callback;
extern s32 mp_card_save_completion_callback_00288920;
extern s32 mp_requested_save_slot_00288920;
extern s32 mp_card_load_selection_callback_00288920;
extern s32 mp_card_completion_callback_00288920;
extern s32 mp_card_probe_callback_00288920;
extern s8 mp_card_load_mode;
extern s32 mp_card_dialog_flags_00288920;
extern s8 D_002444F8;
extern SaveCard mp_memcard_block_00288920[];
/* mp_request_slot_save: Set up a save for slot with selection and completion callbacks. Discard
   any earlier prompt response. */
void mp_request_slot_save(s32 onSelect, s32 slot, s32 onComplete) {
    SaveCard *card = mp_memcard_block_00288920;
    s32 unused;
    mp_card_save_selection_callback = onSelect;
    mp_card_save_completion_callback_00288920 = onComplete;
    mp_requested_save_slot_00288920 = slot;
    card->cardIndex = 0;
    mp_card_load_selection_callback_00288920 = 0;
    mp_card_completion_callback_00288920 = 0;
    mp_card_probe_callback_00288920 = 0;
    D_002444F8 = 0;
    mp_card_load_mode = 0;
    mp_clear_card_response();
    card->result = 0;
    mp_card_dialog_flags_00288920 &= ~4; mp_card_dialog_flags_00288920 |= 2; mp_card_dialog_flags_00288920 &= ~0x40; mp_card_dialog_flags_00288920 &= ~0x10; mp_card_dialog_flags_00288920 &= ~0x4000;
}
/* localdecomp:end mp_request_slot_save */

/* localdecomp:start mp_request_slot_overwrite */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 mp_card_dialog_flags_002889A8;
__asm__(".extern mp_card_dialog_flags_002889A8, 16");
/* PAL candidate for func_002889A8 (frontbin).

   Retail reaches the flags word at 0x001D4CEC with lui/%lo on both sides:
   the load with the high half in the register it loads into (the assembler's
   expansion, as in func_0039BE90 / func_0039C060), the store with lui $at
   (the .extern size hint keeps the global out of the small data area, so the
   assembler expands the reference, as in func_0039BBB8 / func_0039BC70). */

extern void mp_request_slot_save_002889A8();
extern s32 mp_card_dialog_flags_002889A8;
__asm__(".extern mp_card_dialog_flags_002889A8, 16");
/* mp_request_slot_overwrite: Start a save for slot with selection and completion callbacks and
   bypass the occupied-slot prompt. */
void mp_request_slot_overwrite(void *onSelect, s32 slot, void *onComplete) {
    s32 flags;
    mp_request_slot_save_002889A8(onSelect, slot, onComplete);
    flags = mp_card_dialog_flags_002889A8;
    mp_card_dialog_flags_002889A8 = flags | 0x4000;
}
/* localdecomp:end mp_request_slot_overwrite */

/* localdecomp:start mp_request_slot_load */
__asm__(".extern mp_card_save_selection_callback, 4");
__asm__(".extern mp_card_save_selection_callback, 4");
typedef struct { u8 pad0[0x10]; s32 result; u8 pad14[0x148 - 0x14]; s32 cardIndex; } LoadCard;
extern LoadCard mp_memcard_block_002889D8[];
__asm__(".extern mp_card_load_selection_callback_002889D8, 4");
__asm__(".extern mp_card_completion_callback_002889D8, 4");
__asm__(".extern mp_requested_save_slot_002889D8, 4");
__asm__(".extern mp_card_save_selection_callback, 4");
__asm__(".extern mp_card_save_completion_callback_002889D8, 4");
__asm__(".extern mp_card_probe_callback_002889D8, 4");
__asm__(".extern D_002444F8, 1");
extern s32 mp_card_load_selection_callback_002889D8;
extern s32 mp_card_completion_callback_002889D8;
extern s32 mp_requested_save_slot_002889D8;
extern s32 mp_card_save_selection_callback;
extern s32 mp_card_save_completion_callback_002889D8;
extern s32 mp_card_probe_callback_002889D8;
extern s8 D_002444F8;
extern DialogFlags mp_card_dialog_flags_002889D8;
extern s8 mp_card_load_mode_002889D8;
extern void mp_clear_card_response(void);
/* mp_request_slot_load: Select slot for loading and register the selection and completion
   callbacks. Reset earlier save and prompt state. */
void mp_request_slot_load(s32 onSelect, s32 slot, s32 onComplete) {
    LoadCard *card = mp_memcard_block_002889D8;
    mp_card_load_selection_callback_002889D8 = onSelect;
    mp_card_completion_callback_002889D8 = onComplete;
    card->cardIndex = 0;
    card->result = 0;
    mp_requested_save_slot_002889D8 = slot;
    mp_card_save_selection_callback = 0;
    mp_card_save_completion_callback_002889D8 = 0;
    mp_card_probe_callback_002889D8 = 0;
    D_002444F8 = 0;
    mp_clear_card_response();
    mp_card_load_mode_002889D8 = 1;
    mp_card_dialog_flags_002889D8.loadRequested = 1;
    mp_card_dialog_flags_002889D8.saveRequested = 0;
    mp_card_dialog_flags_002889D8.messageActive = 0;
    mp_card_dialog_flags_002889D8.probeRequested = 0;
    mp_card_dialog_flags_002889D8.overwrite = 0;
}
/* localdecomp:end mp_request_slot_load */

/* localdecomp:start mp_remember_card_slot */
/* func_00288A60 (boot_elf), PAL.
   The only change from the US draft is the `.extern` size hint below: retail stores the
   argument through $gp (sw $4, -0x65C0($gp)), and with @ps2as the file is assembled by
   SN's Ps2EeAs, which reaches a global through $gp only when it knows the global's size
   (the same idiom the neighbouring blocks of src/boot_elf/text/39BE18.c use for
   D_001D62F4, D_001D62F8, D_001D6300, ...). Without the hint the store is
   lui $at, 0x1d / sw $a0, 0x62f0($at) (hi/lo), which is one instruction too many and
   shifts the branch offset. It declares a size; it generates no code. */

extern s32 mp_card_dialog_flags_00288A60;
extern s32 mp_saved_card_slot;
__asm__(".extern mp_saved_card_slot, 4");
/* mp_remember_card_slot: Save slot for restoration after a directory scan. Return 0 for values
   at least four and 1 otherwise. */
s32 mp_remember_card_slot(u32 slot) {
    if (slot >= 4) return 0;
    mp_saved_card_slot = slot;
    mp_card_dialog_flags_00288A60 |= 0x1000;
    return 1;
}
/* localdecomp:end mp_remember_card_slot */

/* localdecomp:start mp_request_card_rescan */
extern s32 mp_card_dialog_flags_00288A88;
extern s32 mp_selected_card_index[];
/* mp_request_card_rescan: Select the first card and set the directory refresh bit for the
   dialog dispatcher. */
void mp_request_card_rescan(void) {
    mp_selected_card_index[0] = 0;
    mp_card_dialog_flags_00288A88 |= 0x800;
}
/* localdecomp:end mp_request_card_rescan */

LINKER_REMNANT("asm/mp_core/remnants", func_00288AA8);

/* localdecomp:start mp_clear_card_response */
extern DialogFlags mp_card_dialog_flags_00288AC8;
/* mp_clear_card_response: Clear the cancel and confirm bits before starting a new card dialog. */
void mp_clear_card_response(void) {
    mp_card_dialog_flags_00288AC8.cancel = 0;
    mp_card_dialog_flags_00288AC8.confirm = 0;
}
/* localdecomp:end mp_clear_card_response */

LINKER_REMNANT("asm/mp_core/remnants", func_00288AE8);
