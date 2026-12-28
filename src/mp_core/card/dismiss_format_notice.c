#include "common.h"
#include "version.h"
#include "structs/mp_card_dismiss_format_notice.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_dismiss_format_notice */
typedef struct { u32 lowerFlags:5; u32 cancel:1; u32 middleFlags:7; u32 confirm:1; u32 rest:18; } ResponseFlags;
extern s32 mp_first_card_type[];
extern s32 mp_card_dialog_state_00288778;
extern union { s32 word; ResponseFlags bits; } mp_card_dialog_flags_00288778;
/*
 * Consume either response and return to the format prompt, or go back to card detection on
 * removal.
 */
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
typedef struct {
    /* 0x00 */ char pad0[8];
    /* 0x08 */ s32 type;
} CardType;
extern CardType mp_memcard_block_002887D0;
extern s32 mp_card_dialog_state_002887D0;
extern s32 mp_card_dialog_flags_002887D0;
/* Clear both response bits and resume the creation prompt if the card remains present. */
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
#ifdef VERSION_ASIA
extern s32 overlay_message_flags_g;
extern s32 memory_card_type_00288828[];
extern u32 overlay_message_flags_00288828;
extern s32 overlay_message_id_00288828;
__asm__(".extern overlay_message_flags_00288828, 16");
__asm__(".extern overlay_message_id_00288828, 16");
void mp_handle_overwrite_choice(void) {
    s32 next_state;
    extern struct MemoryCardState memory_card_state_overwrite[];
    struct MemoryCardState *card = memory_card_state_overwrite;
    if (card->type != 2) {
        if (card->unk_17C != 0) {
            overlay_message_id_00288828 = 3;
            overlay_message_flags_g |= 1;
            return;
        }
        next_state = 4;
    } else {
        u32 flags = ASIA_OR(overlay_message_flags_g, overlay_message_flags_00288828);
        if (flags & 0x20) {
            mp_clear_card_response();
            next_state = 0x12;
        } else if (flags & 0x2000) {
            next_state = 0x1D;
        } else {
            return;
        }
    }
    overlay_message_id_00288828 = next_state;
}
#else
extern u32 mp_card_dialog_flags_00288828;
extern s32 mp_card_dialog_state_00288828;
extern void mp_clear_card_response(void);
/*
 * Select the save state on confirmation, return to slot selection on cancellation or restart
 * detection on removal.
 */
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
#endif
/* localdecomp:end mp_handle_overwrite_choice */

/* localdecomp:start mp_request_slot_probe */
typedef struct {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ s32 result;
    /* 0x014 */ u8 pad14[0x148 - 0x14];
    /* 0x148 */ s32 cardIndex;
} ProbeCard;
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
/*
 * Request a card scan for slot and install its completion callback. Return 1 if accepted or 0 for
 * a slot of four or greater.
 */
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
typedef struct {
    /* 0x000 */ u8 pad[0x10];
    /* 0x010 */ s32 result;
    /* 0x014 */ u8 padA[0x134];
    /* 0x148 */ s32 cardIndex;
} SaveCard;
extern s32 mp_card_save_completion_callback_00288920;
extern s32 mp_requested_save_slot_00288920;
extern s32 mp_card_load_selection_callback_00288920;
extern s32 mp_card_completion_callback_00288920;
extern s32 mp_card_probe_callback_00288920;
extern s32 mp_card_dialog_flags_00288920;
extern SaveCard mp_memcard_block_00288920[];
/*
 * Set up a save for slot with selection and completion callbacks. Discard any earlier prompt
 * response.
 */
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
/*
 * Retail reaches the flags word at 0x001D4CEC with lui/%lo on both sides: the load with the high
 * half in the register it loads into (the assembler's expansion, as in `save_card_answer_yes` /
 * `save_card_dismiss_message`), the store with lui $at (the .extern size hint keeps the global out
 * of the small data area, so the assembler expands the reference, as in
 * `save_card_state_prompt_begin_no_save` / `save_card_request_create`).
 */

extern void mp_request_slot_save_002889A8();
__asm__(".extern mp_card_dialog_flags_002889A8, 16");
/*
 * Start a save for slot with selection and completion callbacks and bypass the occupied-slot
 * prompt.
 */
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
extern ProbeCard mp_memcard_block_002889D8[];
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
extern s32 mp_card_save_completion_callback_002889D8;
extern s32 mp_card_probe_callback_002889D8;
extern DialogFlags mp_card_dialog_flags_002889D8;
extern s8 mp_card_load_mode_002889D8;
/*
 * Select slot for loading and register the selection and completion callbacks. Reset earlier save
 * and prompt state.
 */
void mp_request_slot_load(s32 onSelect, s32 slot, s32 onComplete) {
    ProbeCard *card = mp_memcard_block_002889D8;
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
/*
 * Without the hint the store is lui $at, 0x1d / sw $a0, 0x62f0($at) (hi/lo), which is one
 * instruction too many and shifts the branch offset.
 */

extern s32 mp_card_dialog_flags_00288A60;
extern s32 mp_saved_card_slot;
__asm__(".extern mp_saved_card_slot, 4");
/*
 * Save slot for restoration after a directory scan. Return 0 for values at least four and 1
 * otherwise. It declares a size; it generates no code.
 */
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
/* Select the first card and set the directory refresh bit for the dialog dispatcher. */
void mp_request_card_rescan(void) {
    mp_selected_card_index[0] = 0;
    mp_card_dialog_flags_00288A88 |= 0x800;
}
/* localdecomp:end mp_request_card_rescan */

LINKER_REMNANT("asm/mp_core/remnants", func_00288AA8);

/* localdecomp:start mp_clear_card_response */
extern DialogFlags mp_card_dialog_flags_00288AC8;
/* Clear the cancel and confirm bits before starting a new card dialog. */
void mp_clear_card_response(void) {
    mp_card_dialog_flags_00288AC8.cancel = 0;
    mp_card_dialog_flags_00288AC8.confirm = 0;
}
/* localdecomp:end mp_clear_card_response */

LINKER_REMNANT("asm/mp_core/remnants", func_00288AE8);
