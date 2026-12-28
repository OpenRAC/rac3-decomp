#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_card_state_prompt_begin_unformatted.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39A6E0.c's earlier functions */
extern struct MemoryCardState memory_card_state;
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_g;
extern s32 memory_card_type[];
extern void save_card_clear_answers(void);
extern u16 save_card_request_slot;

extern struct MemoryCardState memory_card_state_0039BAD8[];
extern s32 overlay_message_flags_0039BAD8;
#define P D_142430_0039BAD8[0]
/* localdecomp:start func_0039BAD8 */
extern s32 overlay_message_id_0039BAD8_lui;
__asm__(".extern D_001D4CE8_0039BAD8_lui, 16");
/* Save screen state 28: when the card is free, shows the warning (state 3) on a card problem,
   otherwise returns to state 1. */
void save_card_state_verify_card(void) {
    struct MemoryCardState *card = memory_card_state_0039BAD8;
    if (card->state != 2) return;
    if (card->timer >= 0) return;
    if (card->message != 0 || (card->type == 2 && card->unk_10 != 0)) {
        card->unk_17C = 0;
        overlay_message_id_0039BAD8_lui = 3;
        overlay_message_flags_0039BAD8 = (overlay_message_flags_0039BAD8 & 0x40) | ASIA_OR(0x401, 1);
    } else {
        memory_card_state_0039BAD8[0].unk_17C = 1;
        overlay_message_id_0039BAD8_lui = 1;
    }
}
/* localdecomp:end func_0039BAD8 */

typedef struct { u32 unk_00:5; u32 f5:1; u32 b6:7; u32 f13:1; u32 rest:18; } SaveCardStatePromptBeginUnformattedSaveCardAnswerBits;
extern s32 overlay_message_id_0039BB60;
extern union { s32 i; SaveCardStatePromptBeginUnformattedSaveCardAnswerBits b; } D_001D4CEC_0039BB60;
/* localdecomp:start func_0039BB60 */
/* Sized small-data scalars through $gp, the two stores through lui/%lo (alias with size hint). */
__asm__(".extern D_001D4CE8_0039BB60, 16");
__asm__(".extern D_001D4CEC_0039BB60, 16");
/* Save screen state 26, warning about an unformatted card: either answer (flags 0x2020) goes
   back to the unformatted state. */
void save_card_state_prompt_begin_unformatted(void) {
    if (memory_card_type[0] != 2) { overlay_message_id_g = 4; return; }
    if (overlay_message_flags_g & 0x2020) {
        overlay_message_id_0039BB60 = 7;
        D_001D4CEC_0039BB60.i = overlay_message_flags_g & ~0x20;
        D_001D4CEC_0039BB60.i = D_001D4CEC_0039BB60.i & ~0x2000;
    }
}
/* localdecomp:end func_0039BB60 */

/*
 * Retail reaches 0x1D4CE8/0x1D4CEC twice each: through $gp in the branch delay slots, and with the
 * assembler's lui $at macro for the two stores at the end. One symbol can only have one form, so
 * each address gets two names: the sized scalar (`overlay_message_id_g` /
 * `overlay_message_flags_g`) stays in $gp, and the per-function alias with the .extern size hint
 * is not small, so the assembler expands it to lui $at + sw.
 */

/* localdecomp:start func_0039BBB8 */
extern SaveCardTypeView memory_card_state_0039BBB8;
extern s32 overlay_message_id_0039BBB8;
extern s32 overlay_message_flags_0039BBB8;
__asm__(".extern D_001D4CE8_0039BBB8, 16");
__asm__(".extern D_001D4CEC_0039BBB8, 16");
/* Save screen state 27, warning about a card without a save: either answer (flags 0x2020) goes
   back to the no-save state. */
void save_card_state_prompt_begin_no_save(void) {
    if (memory_card_state_0039BBB8.unk_08 != 2) { overlay_message_id_g = 4; return; }
    if (overlay_message_flags_g & 0x2020) {
        overlay_message_id_0039BBB8 = 0xE;
        overlay_message_flags_0039BBB8 = overlay_message_flags_g & ~0x20;
        overlay_message_flags_0039BBB8 = overlay_message_flags_0039BBB8 & ~0x2000;
    }
}
/* localdecomp:end func_0039BBB8 */

/* localdecomp:start func_0039BC10 */
extern s32 memory_card_type_0039BC10[];
extern u32 overlay_message_flags_0039BC10;
extern s32 overlay_message_id_0039BC10;
__asm__(".extern D_001D4CEC_0039BC10, 16");
__asm__(".extern D_001D4CE8_0039BC10, 16");
/* Save screen state 33, asks before overwriting a slot: 'no' (flag 0x20) returns to the has-save
   state, 'yes' (flag 0x2000) starts the save. */
void save_card_state_prompt_overwrite(void) {
    s32 next_state;
#ifdef VERSION_ASIA
    extern struct MemoryCardState memory_card_state_overwrite[];
    struct MemoryCardState *card = memory_card_state_overwrite;
    if (card->type != 2) {
#else
    if (memory_card_type_0039BC10[0] != 2) {
#endif
#ifdef VERSION_ASIA
        if (card->unk_17C != 0) {
            overlay_message_id_0039BC10 = 3;
            overlay_message_flags_g |= 1;
            return;
        }
#endif
        next_state = 4;
    } else {
        u32 flags = ASIA_OR(overlay_message_flags_g, overlay_message_flags_0039BC10);
        if (flags & 0x20) {
            save_card_clear_answers();
            next_state = 0x12;
        } else if (flags & 0x2000) {
            next_state = 0x1D;
        } else {
            return;
        }
    }
    overlay_message_id_0039BC10 = next_state;
}
/* localdecomp:end func_0039BC10 */

/*
 * From the NTSC decomp's func_00396E80. Retail reaches 0x1D4CEC through $gp for the
 * load but through lui/%lo for the store, and reaches 0x1D9FA8 through lui/%lo too: the load keeps
 * a sized (small data) declaration; the stores go through `lui $at`, the assembler's expansion of
 * a store to a global it does not know to be small (SN's single-pass Ps2EeAs had not seen their
 * sizes yet). Those globals are declared sized (gcc leaves the store to the assembler as one
 * macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md).
 */


/* localdecomp:start func_0039BC70 */
extern struct MemoryCardState memory_card_state_0039BC70[];
__asm__(".extern D_001D62FC_0039BC70, 4");
__asm__(".extern D_001D6300_0039BC70, 4");
__asm__(".extern D_001D62F4, 4");
__asm__(".extern D_001D62F8_0039BC70, 4");
__asm__(".extern D_001D6304_0039BC70, 4");
__asm__(".extern D_001D9FA0, 1");
extern s32 D_001D62FC_0039BC70;
extern s32 D_001D6300_0039BC70;
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039BC70;
extern s32 D_001D6304_0039BC70;
extern s8 save_card_is_load;
extern s32 overlay_message_flags_0039BC70;
extern s8 save_card_trouble;
__asm__(".extern D_001D4CEC_0039BC70, 16");
__asm__(".extern D_001D9FA8, 16");
extern s32 save_card_select_slot();
/* Selects the save slot and, if it is valid, flags a new request (0x10), clears the other
   requests and callbacks and keeps callback as the after-create one. Returns 0 for a bad slot. */
s32 save_card_request_create(s32 slot, s32 callback) {
    s32 ok = save_card_select_slot(slot);
    if (ok) {
        struct MemoryCardState *card = memory_card_state_0039BC70;
        s32 flags = overlay_message_flags_g;
        flags |= 0x10;
        flags &= -5;
        flags &= -3;
        flags &= -0x41;
        overlay_message_flags_0039BC70 = flags;
        D_001D6304_0039BC70 = callback;
        card->job_card2 = 0;
        card->unk_10 = 0;
        save_card_save_start_callback = 0;
        save_card_save_done_callback_0039BC70 = 0;
        D_001D62FC_0039BC70 = 0;
        D_001D6300_0039BC70 = 0;
        save_card_trouble = 0;
        save_card_is_load = 0;
        save_card_clear_answers();
    }
    return ok;
}
/* localdecomp:end func_0039BC70 */

extern s32 save_card_save_done_callback_0039BD08;
extern s32 save_card_request_slot_0039BD08;
extern s32 D_001D62FC_0039BD08;
extern s32 D_001D6300_0039BD08;
extern s32 D_001D6304_0039BD08;
extern s32 overlay_message_flags_0039BD08;
extern struct MemoryCardState memory_card_state_0039BD08[];
/* localdecomp:start func_0039BD08 */
__asm__(".extern D_001D62F4, 4");
__asm__(".extern D_001D62F8_0039BD08, 4");
__asm__(".extern D_001D6308_0039BD08, 4");
__asm__(".extern D_001D62FC_0039BD08, 4");
__asm__(".extern D_001D6300_0039BD08, 4");
__asm__(".extern D_001D6304_0039BD08, 4");
__asm__(".extern D_001D9FA0, 1");
__asm__(".extern D_001D4CEC_0039BD08, 16");
extern u8 save_card_trouble_0039BEA8;
__asm__(".extern D_001D9FA8_0039BEA8, 16");
/* Requests a save to a slot: stores the two save callbacks, sets the save flag (2) and clears
   the load, message and overwrite flags. */
void save_card_request_save(s32 on_start, s32 slot, s32 on_done) {
    struct MemoryCardState *card = memory_card_state_0039BD08;
    s32 flags;
    save_card_save_start_callback = on_start;
    save_card_save_done_callback_0039BD08 = on_done;
    save_card_request_slot_0039BD08 = slot;
    card->job_card2 = 0;
    D_001D62FC_0039BD08 = 0;
    D_001D6300_0039BD08 = 0;
    D_001D6304_0039BD08 = 0;
    save_card_trouble_0039BEA8 = 0;
    save_card_is_load = 0;
    save_card_clear_answers();
    flags = overlay_message_flags_0039BD08;
    flags &= ~4;
    card->unk_10 = 0;
    flags |= 2;
    flags &= ~0x40;
    flags &= ~0x10;
    flags &= ~0x4000;
    overlay_message_flags_0039BD08 = flags;
}
/* localdecomp:end func_0039BD08 */

/* localdecomp:start func_0039BD90 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 overlay_message_flags_0039BD90_lui;
__asm__(".extern D_001D4CEC_0039BD90_lui, 16");
/*
 * Retail reaches the flags word at 0x001D4CEC with lui/%lo on both sides: the load with the high
 * half in the register it loads into (the assembler's expansion, as in `save_card_answer_yes` /
 * `save_card_dismiss_message`), the store with lui $at (the .extern size hint keeps the global out
 * of the small data area, so the assembler expands the reference, as in
 * `save_card_state_prompt_begin_no_save` / `save_card_request_create`).
 */

extern void save_card_request_save();
extern s32 overlay_message_flags_0039BD90;
__asm__(".extern D_001D4CEC_0039BD90, 16");
/* Requests a save like `save_card_request_save`, and sets flag 0x4000 so a used slot is overwritten without
   asking. */
void save_card_request_overwrite(void *on_start, s32 slot, void *on_done) {
    s32 flags;
    save_card_request_save(on_start, slot, on_done);
    flags = overlay_message_flags_0039BD90_lui;
    overlay_message_flags_0039BD90 = flags | 0x4000;
}
/* localdecomp:end func_0039BD90 */

/* localdecomp:start func_0039BDC0 */
extern struct MemoryCardState memory_card_state_0039BDC0[];
extern s32 D_001D62FC_0039BDC0;
extern s32 D_001D6300_0039BDC0;
extern s32 save_card_request_slot_0039BDC0;
extern s32 save_card_save_done_callback_0039BDC0;
extern s32 D_001D6304_0039BDC0;
extern s8 save_card_trouble_g_0039BDC0;
extern s8 save_card_is_load_0039BDC0;
extern s32 overlay_message_flags_r_0039BDC0;
extern s32 overlay_message_flags_w_0039BDC0;
__asm__(".extern D_001D9FA8_g_0039BDC0, 4");
__asm__(".extern D_001D9FA0_0039BDC0, 16");
__asm__(".extern D_001D4CEC_r_0039BDC0, 16");
__asm__(".extern D_001D4CEC_w_0039BDC0, 16");
/* Requests a load from a slot: stores the two load callbacks, sets the load flag (4) and clears
   the save, message and overwrite flags. */
void save_card_request_load(s32 on_start, s32 slot, s32 on_done) {
    struct MemoryCardState *card = memory_card_state_0039BDC0;
    s32 flags;
    D_001D62FC_0039BDC0 = on_start;
    D_001D6300_0039BDC0 = on_done;
    card->job_card2 = 0;
    card->unk_10 = 0;
    save_card_request_slot_0039BDC0 = slot;
    save_card_save_start_callback = 0;
    save_card_save_done_callback_0039BDC0 = 0;
    D_001D6304_0039BDC0 = 0;
    save_card_trouble_g_0039BDC0 = 0;
    save_card_clear_answers();
    save_card_is_load_0039BDC0 = 1;
    flags = overlay_message_flags_r_0039BDC0;
    flags |= 4;
    flags &= ~2;
    flags &= ~0x40;
    flags &= ~0x10;
    flags &= ~0x4000;
    overlay_message_flags_w_0039BDC0 = flags;
}
/* localdecomp:end func_0039BDC0 */

/* localdecomp:start func_0039BE48 */
extern s32 save_card_chosen_slot;
/* Records a chosen save slot (0 to 3) and sets flag 0x1000. Returns 1, or 0 when the slot is out
   of range. */
s32 save_card_select_slot(u32 slot) {
    if (slot >= 4) return 0;
    save_card_chosen_slot = slot;
    overlay_message_flags_g |= 0x1000;
    return 1;
}
/* localdecomp:end func_0039BE48 */

/* From the NTSC decomp's func_00397080. */


extern s32 D_00142578[];
/* localdecomp:start func_0039BE70 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 overlay_message_flags_0039BE70_lui;
__asm__(".extern D_001D4CEC_0039BE70_lui, 16");
extern s32 overlay_message_flags_0039BE70;
/* Flags a re-check of the card (0x800) and clears the card word. */
void save_card_request_recheck(void) {
    s32 flags = overlay_message_flags_0039BE70_lui;
    D_00142578[0] = 0;
    overlay_message_flags_0039BE70 = flags | 0x800;
}
/* localdecomp:end func_0039BE70 */

/* From the NTSC decomp's func_003970A0. */


/* localdecomp:start func_0039BE90 */
extern s32 overlay_message_flags_0039BE90_lui;
__asm__(".extern D_001D4CEC_0039BE90_lui, 16");
extern s32 overlay_message_flags_0039BE90;
/* Answers 'yes' to the current save screen prompt (flag 0x2000). */
void save_card_answer_yes(void) {
    /* retail reaches the flag through lui/lw for the read and through $gp for
       the write; the read's alias (sized, with an `.extern X, 16` hint) gives the assembler's reused-register
       load, the sized alias keeps the store in the small data area. */
    overlay_message_flags_0039BE90 = overlay_message_flags_0039BE90_lui | 0x2000;
}
/* localdecomp:end func_0039BE90 */

/* From the NTSC decomp's func_003970B8. */

/* Retail reads the byte through lui/%lo and writes it through $gp: the read is a constant
   address (base and destination are the same register), the write a sized (small data) global. */

/* localdecomp:start func_0039BEA8 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern u8 save_card_trouble_g;
/* the load is the assembler's `lui` expansion (one register), see `save_card_request_create` */
__asm__(".extern D_001D9FA8_0039BEA8, 16");
/* Returns the card trouble flag and clears it. */
u8 save_card_take_trouble_flag(void) {
    u8 trouble = save_card_trouble_0039BEA8;
    save_card_trouble_g = 0;
    return trouble;
}
/* localdecomp:end func_0039BEA8 */

LINKER_REMNANT("asm/remnants", func_0039BEB8);

/* localdecomp:start func_0039BEC0 */
/* Sets the card's selected slot to v and, if the card is free, orders job 0xD. */
void save_card_read_game(s16 slot) {
    struct MemoryCardState *card = (struct MemoryCardState *)&memory_card_state;
    s32 job = card->timer;
    card->save_slot = slot;
    card->job_card2 = 0;
    if (job < 0) {
        card->job_card = 0;
        card->timer = 0xD;
    }
}
/* localdecomp:end func_0039BEC0 */

/*
 * The retail reaches the globals at 0x1D4BE0, 0x1D545C and 0x1A9318 with adjacent lui/%hi-%lo
 * pairs (the assembler's `la`/`lw` macro form), so each is declared with a size hint above the
 * small-data limit, which is what steers the compiler to that form; 0x1A9318 stays an array so
 * that the pointer is the left operand of the sum, as in retail. 0x1D6308 is reached through $gp
 * in the retail (a 2-byte object for the sh, a 4-byte object for the index), so it keeps a small
 * size. The retail rebuilds the 0x1D4BE0 and 0x1D545C addresses at every use, so each use gets its
 * own alias.
 */

/* localdecomp:start func_0039BEF0 */
__asm__(".extern D_001D6308, 2");
__asm__(".extern D_001D6308_0039BD08, 4");
__asm__(".extern D_001D545C_0039BEF0b, 16");
__asm__(".extern D_001D545C_0039BEF0c, 16");
__asm__(".extern D_001D4BE0_0039BEF0b, 16");
__asm__(".extern D_001D4BE0_0039BEF0c, 16");
__asm__(".extern D_001A9318_0039BEF0b, 16");
extern struct MemoryCardState memory_card_state_0039BEF0[];
extern s32 level_current_0039BEF0b;
extern s32 level_current_0039BEF0c;
extern s32 rtc_clock_now_0039BEF0b;
extern s32 rtc_clock_now_0039BEF0c;
extern u8 save_level_map_masks[];
extern void boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void map_mask_store();
extern void save_data_build();

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 level;
} SaveCardStatePromptBeginUnformattedCard;

/* Writes the current level's map data and then the whole game state into buffer and orders job
   0x13 for the chosen slot. level is stored for the slot; -1 means the current level. */
void save_card_write_game(s32 buffer, s32 level) {
    struct MemoryCardState *card = memory_card_state_0039BEF0;
    boot_sce_cd_read_clock(&rtc_clock_now_0039BEF0b);
    sce_scf_get_local_time_from_rtc(&rtc_clock_now_0039BEF0c);
    map_mask_store(save_level_map_masks + (level_current_0039BEF0b << 11));
    save_data_build(buffer);
    card->io_buffer = buffer;
    *(u16 *)&card->save_slot = save_card_request_slot;
    card->job_card2 = 0;
    if (level == -1) {
        ((SaveCardStatePromptBeginUnformattedCard *)((u8 *)card + save_card_request_slot_0039BD08 * 0x1C))->level = level_current_0039BEF0c;
    } else {
        ((SaveCardStatePromptBeginUnformattedCard *)((u8 *)card + save_card_request_slot_0039BD08 * 0x1C))->level = level;
    }
    if (memory_card_state_0039BEF0->timer < 0) {
        memory_card_state_0039BEF0->job_card = 0;
        memory_card_state_0039BEF0->timer = 0x13;
    }
}
/* localdecomp:end func_0039BEF0 */

/*
 * Retail reads the flags word with a compiler lui/lw pair whose high half lands in the same
 * register as the loaded value (the assembler's expansion, through an alias declared sized with an
 * `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as
 * one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did)), and
 * writes the word back through $gp (a sized scalar).
 */

/* localdecomp:start func_0039BFD8 */
extern s32 overlay_message_flags_0039BFD8;
__asm__(".extern D_001D4CEC_0039BFD8, 16");
/* Answers 'no' to the current save screen prompt (flag 0x20). */
void save_card_answer_no(void) {
    overlay_message_flags_g = overlay_message_flags_0039BFD8 | 0x20;
}
/* localdecomp:end func_0039BFD8 */

/* localdecomp:start func_0039BFF0 */
extern s32 overlay_message_flags_0039BFF0;
__asm__(".extern D_001D4CEC_0039BFF0, 16");
/*
 * The word is read with lui/lw (the assembler's expansion, through an alias declared sized with an
 * `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as
 * one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did)) and
 * written back through the global (gp-relative).
 */

typedef union {
    s32 i;
    SaveCardFlagBits b;
} SaveCardFlagWord;

/* Drops the pending save, load, format and create requests and the chosen-slot flag. */
void save_card_clear_requests(void) {
    SaveCardFlagWord flags;
    flags.i = overlay_message_flags_0039BFF0;
    flags.b.b1 = 0;
    flags.b.b2 = 0;
    flags.b.b12 = 0;
    flags.b.b3 = 0;
    flags.b.b4 = 0;
    overlay_message_flags_g = flags.i;
}
/* localdecomp:end func_0039BFF0 */

/* localdecomp:start func_0039C028 */
extern s32 overlay_message_flags_0039C028;
__asm__(".extern D_001D4CEC_0039C028, 16");
/*
 * Retail reads the flags word with lui/lw (the assembler's expansion, through an alias declared
 * sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the
 * assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs
 * did)) and writes it through $gp (the sized global `overlay_message_flags_g`), so the read and
 * the write use different address forms.
 */

/* Clears both prompt answers (flags 0x20 and 0x2000). */
void save_card_clear_answers(void) {
    s32 flags;
    flags = overlay_message_flags_0039C028;
    flags &= -33;
    flags &= -8193;
    overlay_message_flags_g = flags;
}
/* localdecomp:end func_0039C028 */

/*
 * From the NTSC decomp's func_00397258. PAL fix: with the file's flags (split addresses) an extern
 * symbol makes the compiler emit `lui $v1, %hi(D)` + `lw $v0, %lo(D)($v1)`, but retail has the
 * high part in the destination register (`lui $v0, %hi(D)` + `lw $v0, %lo(D)($v0)`): the
 * assembler's expansion, through an alias declared sized with an `.extern X, 16` hint
 * (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the
 * hint makes it expand with lui, as SN's single-pass Ps2EeAs did).
 */

/* localdecomp:start func_0039C048 */
extern s32 overlay_message_flags_0039C048;
__asm__(".extern D_001D4CEC_0039C048, 16");

/* Returns 1 while a save screen message is up (flag 0x40). */
s32 save_card_message_active(void) {
    return (overlay_message_flags_0039C048 >> 6) & 1;
}
/* localdecomp:end func_0039C048 */


/* localdecomp:start func_0039C060 */
extern s32 overlay_message_flags_0039C060;
__asm__(".extern D_001D4CEC_0039C060, 16");
/* Dismisses the save screen message (clears flag 0x40). */
void save_card_dismiss_message(void) {
    overlay_message_flags_g = overlay_message_flags_0039C060 & ~0x40;
}
/* localdecomp:end func_0039C060 */

/* localdecomp:start func_0039C078 */
extern char save_card_exe_path[];
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern void str_copy_n(char *, void *, s32);
/* Builds the memory card file names from the disc's boot line: keeps the executable path and
   derives a product code from its serial, with the region letter chosen from the serial (E, P or
   K), then copies it into each name. */
void save_card_build_names(u8 *boot_line) {
    s32 i;
    u8 region;

    str_copy_n(save_card_exe_path, boot_line + 8, 0x15);
    region = boot_line[0x12];
    if (region == 'E') {
        save_card_dir_name[2] = 'E';
    } else if (region == 'P') {
        save_card_dir_name[2] = 'I';
    } else if (region == 'K') {
        save_card_dir_name[2] = 'K';
    }
    for (i = 3; i < 7; i++) save_card_dir_name[i] = boot_line[i + 0xD];
    for (i = 8; i < 11; i++) save_card_dir_name[i] = boot_line[i + 0xD];
    for (i = 11; i < 13; i++) save_card_dir_name[i] = boot_line[i + 0xE];
    str_copy_n(save_card_dir_pattern, save_card_dir_name, 0xD);
    str_copy_n(save_card_icon_sys_path, save_card_dir_name, 0xD);
    str_copy_n(save_card_icon_path, save_card_dir_name, 0xD);
    str_copy_n(save_card_padding_path, save_card_dir_name, 0xD);
    str_copy_n(save_card_padding_path + 0x14, save_card_dir_name, 0xD);
    str_copy_n(save_card_net_path, save_card_dir_name, 0xD);
    str_copy_n(save_card_slot_path_format, save_card_dir_name, 0xD);
}
/* localdecomp:end func_0039C078 */

LINKER_REMNANT("asm/remnants", func_0039C208);

/* localdecomp:start func_0039C220 */
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 savegame_block_size();
extern s32 save_block_unpack();
extern void hero_gear_invalidate();
/* Restores a saved game image: when its two section sizes match this build, loads the global
   section and then 37 per-level blocks, and runs the post-load fix-up. */
void save_data_restore(struct SaveRecord *data) {
    s32 global_size, level_size, stored_size, level;
    struct SaveRecord *next;
    global_size = savegame_block_size(save_global_section_table);
    level_size = savegame_block_size(save_level_section_table);
    stored_size = *(s32 *)data;
    if (stored_size == global_size) {
        if (data->copy_size == level_size) {
            data = (struct SaveRecord *)(data->unk_08);
            next = (struct SaveRecord *)((u8 *)data + stored_size);
            save_block_unpack(data, next, 0, save_global_section_table);
            data = next;
            for (level = 0; level < 0x25; level++) {
                save_block_unpack(data, (u8 *)data + level_size, level, save_level_section_table);
                data = (struct SaveRecord *)((u8 *)data + level_size);
            }
            hero_gear_invalidate();
        }
    }
}
/* localdecomp:end func_0039C220 */

/* localdecomp:start func_0039C300 */
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 unk_30;
} S_16C580;
extern struct DiscToc disc_toc;
extern struct MemoryCardState memory_card_state_0039C300;
extern S_16C580 D_16C580_0039C300;
extern u8 game_settings[];
extern s32 level_current_0039C300;
extern s32 D_001D4B60_0039C300, overlay_message_flags_0039C300, wrench_current_look, clank_texture_state;
__asm__(".extern D_001D545C_0039C300, 16");
__asm__(".extern D_001D4B60_0039C300, 16");
__asm__(".extern D_001D4CEC_0039C300, 16");
__asm__(".extern D_001D4B90_0039C300, 16");
__asm__(".extern D_001D4BA0_0039C300, 16");
extern void temp_buffer_get();
extern s32 disc_read_update();
extern s32 disc_read();
extern void copy_memory_aligned();
extern void save_data_restore();

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} SaveCardStatePromptBeginUnformattedImage;

/* Resets the game to a fresh state: reads the default save image from disc and restores it while
   keeping the 0xBC bytes at `game_settings`, then sets the level to 1 and clears the card flags and
   selections. */
void game_reset_to_new(void) {
    u8 kept[0xBC];
    u8 *image;
    struct SaveSection *save_data;
    temp_buffer_get(disc_toc.unk_664 << 11, &image);
    disc_read_update(1);
    disc_read(image, disc_toc.unk_660 + disc_toc.base_64C, disc_toc.unk_664);
    save_data = image + ((SaveCardStatePromptBeginUnformattedImage *)image)->unk_10;
    copy_memory_aligned(kept, game_settings, 0xBC);
    save_data_restore(save_data);
    copy_memory_aligned(game_settings, kept, 0xBC);
    level_current_0039C300 = 1;
    if (memory_card_state_0039C300.unk_17C != 0) memory_card_state_0039C300.unk_17C = 0;
    if (memory_card_state_0039C300.save_slot >= 0) memory_card_state_0039C300.save_slot = -1;
    overlay_message_flags_0039C300 &= ~0x200;
    D_001D4B60_0039C300 = -1;
    wrench_current_look = -1;
    clank_texture_state = -1;
    D_16C580_0039C300.unk_30 = -1;
    D_16C580_0039C300.unk_18 = -1;
}
/* localdecomp:end func_0039C300 */
