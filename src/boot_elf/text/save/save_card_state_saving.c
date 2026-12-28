#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_state_saving.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 memory_card_type[];
extern void save_card_clear_answers(void);
typedef struct { u32 unk_00:11; u32 f11:1; u32 rest:20; } S_396538;
extern union { s32 i; S_396538 b; } D_001D4CEC_0039B708;
extern s32 save_screen_flags_g;

/* localdecomp:start func_0039BE18 */
#ifdef VERSION_ASIA
extern struct MemoryCardState memory_card_state_0039BE18[];
extern s32 overlay_message_flags_0039BE18;
extern s32 overlay_message_id_0039BE18;
extern void (*save_card_save_done_callback)();
__asm__(".extern D_001D62F8, 4");
void save_card_state_saving(void) {
    struct MemoryCardState *card = memory_card_state_0039BE18;
    s32 flags = overlay_message_flags_0039BE18 & ~2;
    overlay_message_flags_0039BE18 = flags;
    if (card->state == 2) {
        if (card->timer < 0) {
            if (card->message != 0 || card->unk_24 != 0) {
                if (card->unk_17C != 0) {
                    card->unk_17C = 0;
                    overlay_message_flags_0039BE18 = flags | 0x400;
                }
                overlay_message_flags_0039BE18 |= 0x40;
                overlay_message_id_0039BE18 = 0x18;
            } else {
                card->unk_17C = 1;
                overlay_message_id_0039BE18 = 1;
            }
            if (save_card_save_done_callback != 0) {
                save_card_save_done_callback();
                save_card_save_done_callback = 0;
            }
        }
    }
}
#else
__asm__(".extern D_001D62F8, 4");
extern struct MemoryCardState memory_card_state_0039BE18[];
extern void (*save_card_save_done_callback)();
extern s32 save_card_step_0039BE18;
extern s32 save_screen_flags_0039BE18;
/* Save screen state 25: waits for the save to finish, then shows the failure message or returns
   to state 1, and runs the after-save callback once. */
void save_card_state_saving(void) {
    struct MemoryCardState *card = memory_card_state_0039BE18;
    s32 flags = save_screen_flags_0039BE18 & ~2;
    save_screen_flags_0039BE18 = flags;
    if (card->state == 2) {
        if (card->timer < 0) {
            if (card->message != 0 || card->unk_24 != 0) {
                card->unk_17C = 0;
                save_screen_flags_0039BE18 = flags | 0x440;
                save_card_step_0039BE18 = 0x18;
            } else {
                card->unk_17C = 1;
                save_card_step_0039BE18 = 1;
            }
            if (save_card_save_done_callback != 0) {
                save_card_save_done_callback();
                save_card_save_done_callback = 0;
            }
        }
    }
}
#endif
/* localdecomp:end func_0039BE18 */

/* localdecomp:start func_0039BEB8 */
extern SaveCardStatusView memory_card_state_0039BEB8[];
extern s32 save_card_step_0039BEB8;
extern s32 save_screen_flags_0039BEB8;
#define P D_142430_0039BEB8[0]
/* Save screen state 28: when the card is free, shows the warning (state 3) on a card problem,
   otherwise returns to state 1. */
void save_card_state_verify_card(void) {
    if (P.unk_15C != 2) return; if (P.unk_164 >= 0) return; if (P.unk_16C != 0 || (P.unk_08 == 2 && P.unk_10 != 0)) { P.unk_17C = 0; save_card_step_0039BEB8 = 3; save_screen_flags_0039BEB8 = (save_screen_flags_0039BEB8 & 0x40) | ASIA_OR(0x401, 1); } else { P.unk_17C = 1; save_card_step_0039BEB8 = 1; }
}
/* localdecomp:end func_0039BEB8 */

/* localdecomp:start func_0039BF40 */
extern s32 save_card_step_0039BF40;
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
/* Save screen state 26, warning about an unformatted card: either answer (flags 0x2020) goes
   back to the unformatted state. */
void save_card_state_prompt_begin_unformatted(void) {
    if (memory_card_type[0] != 2) { save_card_step_0039BF40 = 4; return; }
    if (D_001D4CEC_0039BF40.i & 0x2020) {
        save_card_step_0039BF40 = 7;
        D_001D4CEC_0039BF40.b.f5 = 0;
        D_001D4CEC_0039BF40.b.f13 = 0;
    }
}
/* localdecomp:end func_0039BF40 */

/* localdecomp:start func_0039BF98 */
extern SaveCardTypeView memory_card_state_0039BF98;
extern s32 save_card_step_0039BF98;
extern s32 save_screen_flags_0039BF98;
/* Save screen state 27, warning about a card without a save: either answer (flags 0x2020) goes
   back to the no-save state. */
void save_card_state_prompt_begin_no_save(void) {
    s32 v;
    if (memory_card_state_0039BF98.unk_08 != 2) { save_card_step_0039BF98 = 4; return; }
    if (save_screen_flags_0039BF98 & 0x2020) {
        save_card_step_0039BF98 = 0xE;
        save_screen_flags_0039BF98 &= ~0x20;
        save_screen_flags_0039BF98 &= ~0x2000;
    }
}
/* localdecomp:end func_0039BF98 */

/* localdecomp:start func_0039BFF0 */
#ifdef VERSION_ASIA
extern s32 overlay_message_flags_g;
extern void func_0039C408(void);
extern s32 memory_card_type_0039BFF0[];
extern u32 overlay_message_flags_0039BFF0;
extern s32 overlay_message_id_0039BFF0;
__asm__(".extern overlay_message_flags_0039BFF0, 16");
__asm__(".extern overlay_message_id_0039BFF0, 16");
void save_card_state_prompt_overwrite(void) {
    s32 next_state;
    extern struct MemoryCardState memory_card_state_overwrite[];
    struct MemoryCardState *card = memory_card_state_overwrite;
    if (card->type != 2) {
        if (card->unk_17C != 0) {
            overlay_message_id_0039BFF0 = 3;
            overlay_message_flags_g |= 1;
            return;
        }
        next_state = 4;
    } else {
        u32 flags = ASIA_OR(overlay_message_flags_g, overlay_message_flags_0039BFF0);
        if (flags & 0x20) {
            func_0039C408();
            next_state = 0x12;
        } else if (flags & 0x2000) {
            next_state = 0x1D;
        } else {
            return;
        }
    }
    overlay_message_id_0039BFF0 = next_state;
}
#else
extern u32 save_screen_flags_0039BFF0;
extern s32 save_card_step_0039BFF0;
/* Save screen state 33, asks before overwriting a slot: 'no' (flag 0x20) returns to the has-save
   state, 'yes' (flag 0x2000) starts the save. */
void save_card_state_prompt_overwrite(void) {
    s32 next_state;
    if (memory_card_type[0] != 2) {
        next_state = 4;
    } else {
        u32 flags = save_screen_flags_0039BFF0;
        if (flags & 0x20) {
            save_card_clear_answers();
            next_state = 0x12;
        } else if (flags & 0x2000) {
            next_state = 0x1D;
        } else {
            return;
        }
    }
    save_card_step_0039BFF0 = next_state;
}
#endif
/* localdecomp:end func_0039BFF0 */

/* localdecomp:start func_0039C050 */
extern struct MemoryCardState memory_card_state_0039C050[];
__asm__(".extern D_001D62FC_0039C050, 4");
__asm__(".extern D_001D6300_0039C050, 4");
__asm__(".extern D_001D62F4, 4");
__asm__(".extern D_001D62F8_0039C050, 4");
__asm__(".extern D_001D6304_0039C050, 4");
__asm__(".extern D_001D9FA0, 1");
extern s32 save_card_load_start_callback_0039C050;
extern s32 save_card_load_done_callback_0039C050;
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039C050;
extern s32 save_card_create_done_callback_0039C050;
extern s8 save_card_is_load;
extern SaveCardFlagBits save_screen_flags_f_396E80;
extern s8 save_card_trouble;
extern s32 save_card_select_slot_0039C050();
/* Selects the save slot and, if it is valid, flags a new request (0x10), clears the other
   requests and callbacks and keeps callback as the after-create one. Returns 0 for a bad slot. */
s32 save_card_request_create(s32 slot, s32 callback_fn) {
    s32 ok = save_card_select_slot_0039C050(slot);
    if (ok) {
        struct MemoryCardState *card = memory_card_state_0039C050;
        save_screen_flags_f_396E80.b4 = 1;
        save_screen_flags_f_396E80.b2 = 0;
        save_screen_flags_f_396E80.b1 = 0;
        save_screen_flags_f_396E80.b6 = 0;
        save_card_create_done_callback_0039C050 = callback_fn;
        card->job_card2 = 0;
        card->unk_10 = 0;
        save_card_save_start_callback = 0;
        save_card_save_done_callback_0039C050 = 0;
        save_card_load_start_callback_0039C050 = 0;
        save_card_load_done_callback_0039C050 = 0;
        save_card_trouble = 0;
        save_card_is_load = 0;
        save_card_clear_answers();
    }
    return ok;
}
/* localdecomp:end func_0039C050 */

/* localdecomp:start func_0039C0E8 */
__asm__(".extern D_001D62F4, 4");
__asm__(".extern D_001D62F8_0039C0E8, 4");
__asm__(".extern D_001D6308_0039C0E8, 4");
__asm__(".extern D_001D62FC_0039C0E8, 4");
__asm__(".extern D_001D6300_0039C0E8, 4");
__asm__(".extern D_001D6304_0039C0E8, 4");
__asm__(".extern D_001D9FA0, 1");
extern s32 save_card_save_done_callback_0039C0E8;
extern s32 save_card_request_slot_0039C0E8;
extern s32 save_card_load_start_callback_0039C0E8;
extern s32 save_card_load_done_callback_0039C0E8;
extern s32 save_card_create_done_callback_0039C0E8;
extern s32 save_screen_flags_0039C0E8;
extern struct MemoryCardState memory_card_state_0039C0E8[];
/* Requests a save to a slot: stores the two save callbacks, sets the save flag (2) and clears
   the load, message and overwrite flags. */
void save_card_request_save(s32 on_start, s32 slot, s32 on_done) {
    struct MemoryCardState *card = memory_card_state_0039C0E8;
    s32 x;
    save_card_save_start_callback = on_start;
    save_card_save_done_callback_0039C0E8 = on_done;
    save_card_request_slot_0039C0E8 = slot;
    card->job_card2 = 0;
    save_card_load_start_callback_0039C0E8 = 0;
    save_card_load_done_callback_0039C0E8 = 0;
    save_card_create_done_callback_0039C0E8 = 0;
    save_card_trouble = 0;
    save_card_is_load = 0;
    save_card_clear_answers();
    card->unk_10 = 0;
    save_screen_flags_0039C0E8 &= ~4; save_screen_flags_0039C0E8 |= 2; save_screen_flags_0039C0E8 &= ~0x40; save_screen_flags_0039C0E8 &= ~0x10; save_screen_flags_0039C0E8 &= ~0x4000;
}
/* localdecomp:end func_0039C0E8 */

/* localdecomp:start func_0039C170 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 save_screen_flags_0039BD90_lui;
__asm__(".extern D_001D4CEC_0039BD90_lui, 16");
/*
 * Retail reaches the flags word at 0x001D4CEC with lui/%lo on both sides: the load with the high
 * half in the register it loads into (the assembler's expansion, as in `save_card_answer_yes` /
 * `save_card_dismiss_message`), the store with lui $at (the .extern size hint keeps the global out of the small
 * data area, so the assembler expands the reference, as in `save_card_state_prompt_begin_no_save` / `save_card_request_create`).
 */

extern void save_card_request_save_0039C170();
extern s32 save_screen_flags_0039C170;
__asm__(".extern D_001D4CEC_0039C170, 16");
/* Requests a save like `save_card_request_save`, and sets flag 0x4000 so a used slot is overwritten without
   asking. */
void save_card_request_overwrite(void *on_start, s32 slot, void *on_done) {
    s32 flags;
    save_card_request_save_0039C170(on_start, slot, on_done);
    flags = save_screen_flags_0039BD90_lui;
    save_screen_flags_0039C170 = flags | 0x4000;
}
/* localdecomp:end func_0039C170 */

/* localdecomp:start func_0039C1A0 */
extern struct MemoryCardState memory_card_state_0039C1A0[];
__asm__(".extern D_001D62FC_0039C1A0, 4");
__asm__(".extern D_001D6300_0039C1A0, 4");
__asm__(".extern D_001D6308_0039C1A0, 4");
__asm__(".extern D_001D62F4, 4");
__asm__(".extern D_001D62F8_0039C1A0, 4");
__asm__(".extern D_001D6304_0039C1A0, 4");
__asm__(".extern D_001D9FA8, 1");
extern s32 save_card_load_start_callback_0039C1A0;
extern s32 save_card_load_done_callback_0039C1A0;
extern s32 save_card_request_slot_0039C1A0;
extern s32 save_card_save_done_callback_0039C1A0;
extern s32 save_card_create_done_callback_0039C1A0;
extern SaveCardFlagBits save_screen_flags_f_396FD0;
extern s8 save_card_is_load_0039C1A0;
/* Requests a load from a slot: stores the two load callbacks, sets the load flag (4) and clears
   the save, message and overwrite flags. */
void save_card_request_load(s32 on_start, s32 slot, s32 on_done) {
    struct MemoryCardState *card = memory_card_state_0039C1A0;
    save_card_load_start_callback_0039C1A0 = on_start;
    save_card_load_done_callback_0039C1A0 = on_done;
    card->job_card2 = 0;
    card->unk_10 = 0;
    save_card_request_slot_0039C1A0 = slot;
    save_card_save_start_callback = 0;
    save_card_save_done_callback_0039C1A0 = 0;
    save_card_create_done_callback_0039C1A0 = 0;
    save_card_trouble = 0;
    save_card_clear_answers();
    save_card_is_load_0039C1A0 = 1;
    save_screen_flags_f_396FD0.b2 = 1;
    save_screen_flags_f_396FD0.b1 = 0;
    save_screen_flags_f_396FD0.b6 = 0;
    save_screen_flags_f_396FD0.b4 = 0;
    save_screen_flags_f_396FD0.b14 = 0;
}
/* localdecomp:end func_0039C1A0 */

/* localdecomp:start func_0039C228 */
/*
 * Without the hint the store is lui $at, 0x1d / sw $a0, 0x62f0($at) (hi/lo), which is one
 * instruction too many and shifts the branch offset.
 */

extern s32 save_card_chosen_slot;
__asm__(".extern D_001D62F0, 4");
/*
 * Records a chosen save slot (0 to 3) and sets flag 0x1000. Returns 1, or 0 when the slot is out
 * of range. `save_card_select_slot` (boot_elf), PAL.
 */
s32 save_card_select_slot(u32 slot) {
    if (slot >= 4) return 0;
    save_card_chosen_slot = slot;
    save_screen_flags_g |= 0x1000;
    return 1;
}
/* localdecomp:end func_0039C228 */

extern s32 D_00142578[];

/* localdecomp:start func_0039C250 */
extern s32 save_screen_flags_0039C250;
/* Flags a re-check of the card (0x800) and clears the card word. */
void save_card_request_recheck(void) {
    D_00142578[0] = 0;
    save_screen_flags_0039C250 |= 0x800;
}
/* localdecomp:end func_0039C250 */

/* localdecomp:start func_0039C270 */
extern s32 save_screen_flags_0039C270;
/* Answers 'yes' to the current save screen prompt (flag 0x2000). */
void save_card_answer_yes(void) {
    save_screen_flags_0039C270 |= 0x2000;
}
/* localdecomp:end func_0039C270 */
