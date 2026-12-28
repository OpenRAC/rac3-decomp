#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_card_run_state.h"
#include "structs/frontbin_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_card_run_state(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_0039ADD0);

/* localdecomp:start func_0039ADD8 */
/* Save screen state 34: does nothing. */
void save_card_state_idle(void) {
}
/* localdecomp:end func_0039ADD8 */

extern struct MemoryCardState memory_card_state_0039ADE0[];
extern u8 save_card_trouble;
extern s32 overlay_message_id_g_0039ADE0;
extern s32 D_001D9FA4_g_0039ADE0;
extern void (*D_003322F8[])(void);
/* localdecomp:start func_0039ADE0 */
extern s32 overlay_message_flags_l_0039ADE0;
extern s32 overlay_message_id_l_0039ADE0;
extern s32 D_001D9FA4_l_0039ADE0;
__asm__(".extern D_001D4CEC_l_0039ADE0, 16");
__asm__(".extern D_001D4CE8_l_0039ADE0, 16");
__asm__(".extern D_001D9FA4_l_0039ADE0, 16");
__asm__(".extern D_001D9FA8_0039ADE0, 16");
/* Frames left in which the save screen does not yet report a missing card. */
extern s32 save_card_settle_frames;
extern s32 overlay_message_flags_g;
/* Runs the save screen once per frame: notes card trouble, moves to the failure states when a
   save or load has failed, calls the current state's handler and counts the frames spent in that
   state. */
void save_card_run_state(void) {
#ifdef VERSION_ASIA
    s32 previous_state;
    s32 flags;
    s32 frames = save_card_settle_frames - 1;
    save_card_settle_frames = frames >= 0 ? frames : 0;
    if (memory_card_state_0039ADE0->message != 0 ||
        (memory_card_state_0039ADE0->type == 2 && memory_card_state_0039ADE0->unk_10 != 0) ||
        memory_card_state_0039ADE0->unk_24 > 0) {
        do { save_card_trouble = 1; } while (0);

        flags = overlay_message_flags_l_0039ADE0;
    } else {
        flags = overlay_message_flags_g;
    }
    previous_state = overlay_message_id_g_0039ADE0;
    if (flags & 0x80) {
        overlay_message_id_l_0039ADE0 = 0x18;
        overlay_message_flags_l_0039ADE0 = (flags & ~0x80) | 0x40;
    }
#else
    struct MemoryCardState *card = memory_card_state_0039ADE0;
    s32 previous_state;
    if (card->message != 0 || (card->type == 2 && card->unk_10 != 0) || card->unk_24 > 0) {
        save_card_trouble = 1;
    }
    previous_state = overlay_message_id_g_0039ADE0;
    if (overlay_message_flags_l_0039ADE0 & 0x80) {
        overlay_message_id_l_0039ADE0 = 0x18;
        overlay_message_flags_l_0039ADE0 = (overlay_message_flags_l_0039ADE0 & ~0x80) | 0x40;
    }
#endif
    if (overlay_message_flags_l_0039ADE0 & 0x100) {
        overlay_message_id_l_0039ADE0 = 0x16;
        overlay_message_flags_l_0039ADE0 = (overlay_message_flags_l_0039ADE0 & ~0x100) | 0x40;
    }
    D_003322F8[overlay_message_id_l_0039ADE0]();
    D_001D9FA4_g_0039ADE0 = D_001D9FA4_l_0039ADE0 + 1;
    if (overlay_message_id_l_0039ADE0 != previous_state) {
        D_001D9FA4_l_0039ADE0 = 0;
    }
}
/* localdecomp:end func_0039ADE0 */

extern struct MemoryCardState memory_card_state;
extern s32 overlay_message_id_g;
/* localdecomp:start func_0039AEF0 */
extern s32 save_card_settle_frames;
__asm__(".extern save_card_settle_frames, 4");
/* Adapted from the NTSC decomp draft (GPL-3.0; THIRD_PARTY_NOTICES.md).
 * The fixed-address flag store must remain a full-address assembler macro. */
void save_card_state_init(void)
{
    /* Save screen state 0: resets the card fields it uses and goes to state 4. */
    struct MemoryCardState *card = &memory_card_state;
#ifdef VERSION_ASIA
    card->unk_17C = 0;
    card->unk_10 = 0;
    *(s32 *)CORE_ADDRESS(0x001D4CE8) = 4;
    save_card_settle_frames = 5;
#else
    *(s32 *)CORE_ADDRESS(0x001D4CE8) = 4;
    card->unk_17C = 0;
    card->unk_10 = 0;
#endif
}
/* localdecomp:end func_0039AEF0 */

/* localdecomp:start func_0039AF10 */
__asm__(".extern D_001D4CE8_00396122, 4");
__asm__(".extern D_001D4CEC_00396122, 4");
extern struct MemoryCardState memory_card_state_0039AF10;
extern s32 overlay_message_id_00396122;
extern s32 overlay_message_flags_00396122;
extern s32 overlay_message_id_0039AF10;
extern s32 overlay_message_flags_0039AF10;
__asm__(".extern D_001D4CE8_0039AF10, 16");
__asm__(".extern D_001D4CEC_0039AF10, 16");
/* Save screen state 1, the card has a usable save: waits for a save or load request or a
   failure, and leaves when the card stops being ready. */
void save_card_state_good_save(void) {
    if (memory_card_state_0039AF10.unk_17C == 0 && memory_card_state_0039AF10.type != 2) {
        overlay_message_id_00396122 = 4;
        return;
    }
    if (memory_card_state_0039AF10.unk_17C != 0 && memory_card_state_0039AF10.type != 2) {
        memory_card_state_0039AF10.unk_17C = 0;
        overlay_message_id_0039AF10 = 3;
        overlay_message_flags_00396122 = overlay_message_flags_00396122 | 1;
        return;
    }
    if (overlay_message_flags_0039AF10 & 4) {
        overlay_message_id_00396122 = 0x1E;
        return;
    }
    if (overlay_message_flags_0039AF10 & 2) {
        overlay_message_id_00396122 = 0x1D;
        return;
    }
    if (memory_card_state_0039AF10.unk_17C == 0 || (memory_card_state_0039AF10.type == 2 && memory_card_state_0039AF10.unk_10 != 0)) {
        overlay_message_id_00396122 = 5;
        return;
    }
    if (overlay_message_flags_0039AF10 & 0x80) {
        overlay_message_id_0039AF10 = 0x18;
        overlay_message_flags_00396122 = (overlay_message_flags_0039AF10 ^ 0x80) | 0x40;
        return;
    }
    if (overlay_message_flags_0039AF10 & 0x100) {
        overlay_message_id_0039AF10 = 0x16;
        overlay_message_flags_00396122 = (overlay_message_flags_0039AF10 ^ 0x100) | 0x40;
        return;
    }
    if (overlay_message_flags_0039AF10 & 0x200) {
        overlay_message_flags_0039AF10 = overlay_message_flags_0039AF10 ^ 0x200;
        overlay_message_id_0039AF10 = 0x1C;
    }
}
/* localdecomp:end func_0039AF10 */


/* localdecomp:start func_0039B038 */
extern s32 overlay_message_id_0039B038;
__asm__(".extern D_001D4CE8_0039B038, 16");
extern s32 (*D_001D6300_0039B038)();
extern struct MemoryCardState memory_card_state_0039B038[];

/* Save screen state 2: runs the pending after-load callback once and goes to state 1. */
void save_card_state_after_load(void) {
    if (D_001D6300_0039B038 != 0) {
        D_001D6300_0039B038();
        D_001D6300_0039B038 = 0;
    }
    if (memory_card_state_0039B038->message == 0) {
        memory_card_state_0039B038->unk_17C = 1;
    }
    overlay_message_id_0039B038 = 1; /* `overlay_message_id` */
}
/* localdecomp:end func_0039B038 */

/* localdecomp:start func_0039B088 */
extern s32 overlay_message_id_warning;
extern u8 overlay_message_flags_warning;
__asm__(".extern overlay_message_id_warning, 16");
__asm__(".extern overlay_message_flags_warning, 16");
/* Fixed addresses preserve the two independent assembler address macros. */
void save_card_state_warning_front(void)
{
    /* Save screen state 3, a warning is showing: goes to state 4 once flag bit 0 is cleared. */
#ifdef VERSION_ASIA
    extern void save_card_clear_requests(void);

    if ((overlay_message_flags_warning ^ 1) & 1) {
        save_card_clear_requests();
        overlay_message_id_warning = 4;
    }
#else
    if ((*(u8 *)CORE_ADDRESS(0x001D4CEC) ^ 1) & 1) {
        *(s32 *)CORE_ADDRESS(0x001D4CE8) = 4;
    }
#endif
}
/* localdecomp:end func_0039B088 */

/*
 * Retail reaches 0x1D4CE8 through lui/%lo here (the assembler expands the $gp-relative reference
 * of a symbol it is told is not small), while the same variable is reached through $gp later in
 * the file (`save_screen_state_format_pending`). The per-function alias plus the .extern size hint
 * give that form; see docs/wiki/Matching-Patterns.md ("Mixed access in one function").
 */

/* localdecomp:start func_0039B0B0 */

extern s32 overlay_message_id_0039B0B0;
/* Ps2EeAs/ee-as only use $gp for a symbol it knows is small before the use. */
__asm__(".extern D_001D4CE8_0039B0B0, 16");

/* Save screen state 4: cancels the card job and goes on to check the card (state 6). */
void save_card_state_clear_jobs(void) {
    struct MemoryCardState *card = &memory_card_state;
    card->timer = -1;
    overlay_message_id_0039B0B0 = 6;
    card->job_card = -1;
}
/* localdecomp:end func_0039B0B0 */

/*
 * The draft wrote the game global at 0x001D4CE8 through the sized alias `overlay_message_id_g`,
 * which is small data, so gcc addressed it relative to $gp ("sw $v1, -0x7bc8($gp)"). Retail builds
 * that address with lui + offset ("lui $at, 0x1d" / "sw $v1, 0x4ce8($at)"), i.e. the address is a
 * plain constant there, so it is written as one here.
 */

/* localdecomp:start func_0039B0D8 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 overlay_message_id_0039B0D8;
__asm__(".extern D_001D4CE8_0039B0D8, 16");
/* Save screen state 5: the same as state 4, cancels the card job and goes to state 6. */
void save_card_state_clear_jobs_alt(void) {
    struct MemoryCardState *card = &memory_card_state;
    card->timer = -1;
    overlay_message_id_0039B0D8 = 6;
    card->job_card = -1;
}
/* localdecomp:end func_0039B0D8 */

extern s32 memory_card_state_0039B100[];
extern s32 overlay_message_id_0039B100;
extern s32 overlay_message_flags_0039B100;
/* localdecomp:start func_0039B100 */
extern s32 overlay_message_flags_g;
extern volatile s32 overlay_message_flags_0039B100;
__asm__(".extern D_001D4CEC_0039B100, 16");
__asm__(".extern D_001D4CE8_0039B100, 16");

/* Save screen state 6: once a card is ready, goes to the unformatted state when it is not
   formatted, otherwise to the formatted state. */
void save_card_state_check_card(void) {
#ifdef VERSION_ASIA
    extern s32 save_card_settle_frames;
    extern struct MemoryCardState memory_card_state_check[];
    struct MemoryCardState *card;
    struct MemoryCardState *state;
    s32 none; s32 zero;
    overlay_message_flags_g = overlay_message_flags_0039B100 & ~0x20;
    card = memory_card_state_check;
    none = 0;
    if (card->type != 2) return;
    if (card->unk_10 != 0 && card->held == 0) {
        card->unk_10 = 0;
        overlay_message_id_0039B100 = 7;
    }
    zero = 0;
    if (card->held == none) {
        overlay_message_id_g = 7;
        return;
    }
    if (memory_card_state_check->type == 2) {
        if (memory_card_state_check->unk_10 != 0 && memory_card_state_check->held != 0) {
            memory_card_state_check->unk_10 = zero;
            overlay_message_id_g = 0xB;
            return;
        }
        state = memory_card_state_check;
        if (state->type == 2 && state->unk_10 != zero) return;
    }
    if (save_card_settle_frames > zero) overlay_message_id_0039B100 = 0xB;
#else
    s32 *card;
    overlay_message_flags_g = overlay_message_flags_0039B100 & ~0x20;
    card = memory_card_state_0039B100;
    if (*(volatile s32 *)&card[2] == 2) {
        if (card[5] == 0) {
            overlay_message_id_g = 7;
            return;
        }
        if (card[4]) {
            card[4] = 0;
            overlay_message_id_g = 0xB;
            return;
        }
        overlay_message_id_0039B100 = 0xB;
    }
#endif
}
/* localdecomp:end func_0039B100 */

/*
 * 0x1D4CEC and 0x1D4CE8 are read and written with lui/%hi+%lo, through an alias declared sized
 * with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the
 * assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs
 * did); `overlay_message_id_g` (a plain s32) stays $gp relative, as retail has it.
 */

/* localdecomp:start func_0039B168 */
extern s32 overlay_message_flags_0039B168;
extern s32 overlay_message_id_0039B168;
__asm__(".extern D_001D4CEC_0039B168, 16");
__asm__(".extern D_001D4CE8_0039B168, 16");
extern s32 memory_card_type[];
extern u8 D_001D5BDD;
/* Save screen state 7, unformatted card: offers to format it when the player wants to save. */
void save_card_state_unformatted_front(void) {
#ifdef VERSION_ASIA
    extern struct MemoryCardState memory_card_state_unformatted[];
    struct MemoryCardState *card = memory_card_state_unformatted;
    if (card->type != 2) {
#else
    if (memory_card_type[0] != 2) {
#endif
        overlay_message_id_g = 4;
        return;
    }
#ifdef VERSION_ASIA
    if (card->unk_10 != 0) {
        overlay_message_id_g = 5;
        return;
    }
#endif
    if (D_001D5BDD != 0 || (overlay_message_flags_0039B168 & 0x12)) overlay_message_id_0039B168 = 8;
}
/* localdecomp:end func_0039B168 */

/*
 * The US matched it with `@ps2as`; here the file's own flags must do it, so the globals are
 * reached the way retail reaches them: the writes of 0x001D4CE8 that retail does through $gp stay
 * on a sized declaration, the others are plain addresses, so the compiler splits them into lui/lo
 * the way retail does.
 */

/* localdecomp:start func_0039B1B8 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 overlay_message_flags_0039B1B8;
extern u8 front_end_active_0039B1B8;
extern s32 overlay_message_id_0039B1B8_lui;
__asm__(".extern D_001D4CEC_0039B1B8, 16");
__asm__(".extern D_001D5BDC_0039B1B8, 16");
__asm__(".extern D_001D4CE8_0039B1B8_lui, 16");
extern s32 memory_card_state_0039B1B8[];
extern s32 overlay_message_id_0039B1B8;
extern void save_card_clear_answers(void);
/* Save screen state 8, asks to format the card: 'no' (flag 0x20) backs out, 'yes' (flag 8)
   starts the format. */
void save_card_state_prompt_format_front(void) {
    s32 flags;
    if (memory_card_state_0039B1B8[2] != 2) {
        overlay_message_id_0039B1B8 = 4;
        return;
    }
#ifdef VERSION_ASIA
    if (memory_card_state_0039B1B8[4] != 0) {
        overlay_message_id_0039B1B8 = 5;
        return;
    }
#endif
    flags = overlay_message_flags_0039B1B8;
    if (flags & 0x20) {
        save_card_clear_answers();
        if (front_end_active_0039B1B8) overlay_message_id_0039B1B8 = 0x1A;
        else overlay_message_id_0039B1B8 = 7;
    } else if (flags & 8) {
        overlay_message_flags_0039B1B8 = flags ^ 8;
        overlay_message_id_0039B1B8_lui = 9;
    }
}
/* localdecomp:end func_0039B1B8 */

/* localdecomp:start func_0039B248 */
/* Save screen state 9: orders the card format (job 3) if the card is free and goes on to wait
   for it. */
void save_screen_state_format_pending(void) {
    struct MemoryCardState *card = &memory_card_state;
    card->unk_10 = 0;
    if (card->timer < 0) {
        card->job_card = 0;
        card->timer = 3;
    }
    overlay_message_id_g = 10;
}
/* localdecomp:end func_0039B248 */

extern struct MemoryCardState memory_card_state_0039B278[];
extern s32 overlay_message_flags_0039B278;
extern s32 overlay_message_id_0039B278;
/* localdecomp:start func_0039B278 */
extern s32 overlay_message_flags_0039B278_lui;
__asm__(".extern D_001D4CE8_0039B278, 16");
__asm__(".extern D_001D4CEC_0039B278_lui, 16");

/* Save screen state 10: waits for the format, then goes to the failure message or on to create a
   save. */
void save_screen_state_formatting(void) {
    struct MemoryCardState *card = memory_card_state_0039B278;
    if (card->state == 2 && card->timer < 0) {
        if (card->message) {
            s32 flags = overlay_message_flags_0039B278_lui;
            overlay_message_id_0039B278 = 0x13;
            overlay_message_flags_0039B278 = flags | 0x40;
        } else {
            overlay_message_id_0039B278 = 0x10;
        }
    }
}
/* localdecomp:end func_0039B278 */

/*
 * Retail reaches the flag at 0x1D4CE8 through $gp for the two stores that sit in a branch delay
 * slot and through %hi/%lo for the third one. With the default assembler that mix comes from
 * telling the assembler, before the function, that the third store's symbol is not small data (the
 * .extern size hint); the two delay-slot stores keep a symbol whose size the assembler does not
 * know yet.
 */

extern s32 overlay_message_flags_0039B2D8;
extern s32 overlay_message_id_0039B2D8;
__asm__(".extern D_001D4CE8_0039B2D8, 16");

/* localdecomp:start func_0039B2D8 */
/* Save screen state 11, formatted card: looks for a save once a save, load or re-check is
   requested. */
void save_card_state_formatted(void) {
    s32 flags;
    if (memory_card_type[0] != 2) {
        overlay_message_id_g = 4;
        return;
    }
    flags = overlay_message_flags_0039B2D8;
    if (flags & 0x806) {
        overlay_message_id_g = 0xC;
        return;
    }
    if (flags & 0x200) {
        overlay_message_id_0039B2D8 = 0x1C;
    }
}
/* localdecomp:end func_0039B2D8 */

extern s32 memory_card_state_0039B328[];
extern s32 overlay_message_id_0039B328;
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B328;
/* localdecomp:start func_0039B328 */
/*
 * The flag word at 0x1D4CEC is read through $gp (sized global `overlay_message_flags_g`) and
 * written through lui (an alias declared sized with an `.extern X, 16` hint, as the file's other
 * lui-form accesses do); 0x1D4CE8 is written through lui the same way.
 */
__asm__(".extern D_001D4CE8_0039B328, 16");
__asm__(".extern D_001D4CEC_0039B328, 16");

/* Save screen state 12: when the card is free, orders a search for save files (job 7). */
void save_card_state_check_save(void) {
    struct MemoryCardState *card_words = memory_card_state_0039B328;
    if (card_words->state == 2 && card_words->timer < 0) {
        card_words->unk_10 = 0;
        card_words->timer = 7;
        card_words->job_card = 0;
        overlay_message_id_0039B328 = 0xD;
        D_001D4CEC_0039B328.i = overlay_message_flags_g & ~0x800;
    }
}
/* localdecomp:end func_0039B328 */

/* From the NTSC decomp's func_00396590. */


/* localdecomp:start func_0039B380 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 overlay_message_id_0039B380_lui;
__asm__(".extern D_001D4CE8_0039B380_lui, 16");
extern struct MemoryCardState memory_card_state_0039B380[];
extern s32 overlay_message_id_0039B380;
/* Save screen state 13: waits for the search, then goes to the has-save, no-save or
   not-enough-room state. */
void save_card_state_looking(void) {
    struct MemoryCardState *card = memory_card_state_0039B380;
    if (card->state != 2) return;
    if (card->timer >= 0) return;
#ifdef VERSION_ASIA
    {
        extern void save_card_clear_requests(void);

        if (card->message != 0) {
            save_card_clear_requests();
            overlay_message_id_0039B380_lui = 4;
        } else if (card->type != 2) {
            overlay_message_id_0039B380_lui = 4;
        } else if (card->save_slot == -2) {
            if (card->unk_0C + card->unk_20 >= 0x258) overlay_message_id_0039B380_lui = 0xE;
            else overlay_message_id_0039B380_lui = 0x15;
        } else if (card->save_slot >= -1) {
            overlay_message_id_0039B380_lui = 0x12;
        }
    }
#else
    if (card->message != 0) {
        overlay_message_id_0039B380 = 0xE;
        return;
    }
    if (card->type != 2) {
        overlay_message_id_0039B380 = 4;
        return;
    }
    if (card->save_slot == -2) {
        if (card->unk_0C + card->unk_20 >= 0x258) {
            overlay_message_id_0039B380 = 0xE;
            return;
        }
        overlay_message_id_0039B380 = 0x15;
        return;
    }
    if (card->save_slot >= -1) {
        overlay_message_id_0039B380_lui = 0x12;
    }
#endif
}
/* localdecomp:end func_0039B380 */

/*
 * Retail reaches `overlay_message_flags` through $gp for the load but through lui/%lo for the
 * store: the load keeps the sized (small data) declaration, the stores go through an alias
 * declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the
 * access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-
 * pass Ps2EeAs did).
 */

/* localdecomp:start func_0039B418 */
extern s32 overlay_message_id_0039B418;
extern s32 overlay_message_flags_0039B418_lui;
__asm__(".extern D_001D4CE8_0039B418, 16");
__asm__(".extern D_001D4CEC_0039B418_lui, 16");
extern struct MemoryCardState memory_card_state_0039B418[];
extern s32 overlay_message_flags_0039B418;
/* Save screen state 31: after a save file has been created, orders another search for saves (job
   7). */
void save_card_state_recheck_pending(void) {
    struct MemoryCardState *card = memory_card_state_0039B418;
    if (card->state == 2 && card->timer < 0) {
        card->timer = 7;
        card->unk_10 = 0;
        card->job_card = 0;
        overlay_message_id_0039B418 = 0x20;
        overlay_message_flags_0039B418_lui = overlay_message_flags_0039B418 & ~0x800;
    }
}
/* localdecomp:end func_0039B418 */


/* localdecomp:start func_0039B470 */
__asm__(".extern D_001D4CEC_00396682, 4");
__asm__(".extern D_001D4CEC_0039B470, 16");
__asm__(".extern D_001D4CE8_0039B470, 16");
__asm__(".extern D_001D62F0_0039B470, 4");
__asm__(".extern D_001D6304_0039B470, 4");
extern struct MemoryCardState memory_card_state_0039B470;
extern s32 overlay_message_flags_00396682;
extern s32 overlay_message_flags_0039B470;
extern s32 overlay_message_id_0039B470;
extern void (*D_001D6304_0039B470)(void);
extern s32 save_card_chosen_slot;
/* Save screen state 32: waits for the search that follows creating a save, applies a slot chosen
   meanwhile (flag 0x1000), then runs the after-create callback once. */
void save_card_state_recheck(void) {
    s32 next_state;
    s32 value;
    s32 flags;
    s32 flags_now;
    value = memory_card_state_0039B470.state;
    if (value == 2 && memory_card_state_0039B470.timer < 0) {
        if (memory_card_state_0039B470.message != 0) {
            flags = overlay_message_flags_00396682;
            next_state = 0x18; overlay_message_id_0039B470 = next_state; overlay_message_flags_00396682 = flags | 0x40;
            goto cb;
        }
        if (memory_card_state_0039B470.type != value) {
            overlay_message_id_0039B470 = 4;
        } else {
            value = memory_card_state_0039B470.save_slot;
            if (value == -2) {
                if (memory_card_state_0039B470.unk_0C + memory_card_state_0039B470.unk_20 >= 0x258) {
                    flags = overlay_message_flags_0039B470;
                    next_state = 0x18; overlay_message_id_0039B470 = next_state; overlay_message_flags_00396682 = flags | 0x40;
                } else {
                    overlay_message_id_0039B470 = 0x15;
                }
            } else if (value < -1) {
            } else if (value != -1) {
                overlay_message_id_0039B470 = 0x12;
            } else {
                flags_now = overlay_message_flags_0039B470;
                if (flags_now & 0x1000) {
                    s32 slot = *(u16 *)&save_card_chosen_slot;
                    save_card_chosen_slot = value;
                    memory_card_state_0039B470.save_slot = slot;
                    overlay_message_flags_0039B470 = flags_now & ~0x1000;
                }
                overlay_message_id_0039B470 = 0x12;
            }
        }
    cb:
        if (D_001D6304_0039B470 != 0) {
            D_001D6304_0039B470();
            D_001D6304_0039B470 = 0;
        }
    }
}
/* localdecomp:end func_0039B470 */

/*
 * The second store (value 15) is addressed with %hi/%lo (lui $at + sw), like the
 * `memory_card_type`[0] access, so it goes through an alias declared sized with an `.extern X, 16`
 * hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which
 * the hint makes it expand with lui, as SN's single-pass Ps2EeAs did).
 */

/* localdecomp:start func_0039B570 */
extern s32 overlay_message_id_0039B570;
__asm__(".extern D_001D4CE8_0039B570, 16");
/* Save screen state 14, formatted card without a save: offers to create one when the player
   wants to save. */
void save_card_state_no_save(void) {
#ifdef VERSION_ASIA
    extern struct MemoryCardState memory_card_state_no_save[];
    struct MemoryCardState *card = memory_card_state_no_save;
    if (card->state != 2 || card->timer >= 0) return;
    if (card->type != 2) {
        overlay_message_id_g = 4;
        return;
    }
    if (card->unk_10 != 0) {
        overlay_message_id_g = 5;
        return;
    }
#else
    if (memory_card_type[0] != 2) {
        overlay_message_id_g = 4;
        return;
    }
#endif
    if (overlay_message_flags_g & 0x12) overlay_message_id_0039B570 = 15;
}
/* localdecomp:end func_0039B570 */

/* localdecomp:start func_0039B5B0 */
extern u8 front_end_active_0039B5B0;
extern s32 overlay_message_id_0039B5B0_lui;
__asm__(".extern D_001D5BDC_0039B5B0, 16");
__asm__(".extern D_001D4CE8_0039B5B0_lui, 16");
/*
 * The retail code reaches two of the globals through lui + offset instead of $gp, so those two
 * accesses go through an alias declared sized with an `.extern X, 16` hint
 * (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the
 * hint makes it expand with lui, as SN's single-pass Ps2EeAs did).
 */

extern s32 overlay_message_flags_0039B5B0;
extern s32 overlay_message_id_0039B5B0;

/* Save screen state 15, asks to create a save file: 'no' (flag 0x20) backs out, 'yes' (flag
   0x2000) goes on to create it. */
void save_card_state_prompt_create_save(void) {
    s32 flags;
    if (memory_card_type[0] != 2) { overlay_message_id_0039B5B0 = 4; return; }
    flags = overlay_message_flags_0039B5B0;
    if (flags & 0x20) {
        overlay_message_flags_0039B5B0 = flags ^ 0x20;
        if (front_end_active_0039B5B0 != 0) { overlay_message_id_0039B5B0 = 0x1B; } else { overlay_message_id_0039B5B0 = 0xE; }
        return;
    }
    if (flags & 0x2000) { overlay_message_id_0039B5B0_lui = 0x10; }
}
/* localdecomp:end func_0039B5B0 */

extern struct MemoryCardState memory_card_state_0039B620[];
extern s32 overlay_message_flags_0039B620;
extern s32 overlay_message_id_0039B620;
/* localdecomp:start func_0039B620 */
__asm__(".extern D_001D4CEC_0039B620, 16");
__asm__(".extern D_001D4CE8_0039B620, 16");

/* Save screen state 16: when the card is free, orders a new save file (job 9). */
void save_card_state_create_save_pending(void) {
    struct MemoryCardState *card = memory_card_state_0039B620;
    s32 flags;
    if (card->state == 2 && card->timer < 0) {
        flags = overlay_message_flags_g;
        flags &= ~2;
        card->timer = 9;
        flags &= ~0x10;
        overlay_message_flags_0039B620 = flags;
        card->job_card = 0;
        overlay_message_id_0039B620 = 0x11;
    }
}
/* localdecomp:end func_0039B620 */

extern struct MemoryCardState memory_card_state_0039B680;
extern s32 overlay_message_flags_0039B680;
/* localdecomp:start func_0039B680 */
extern s32 overlay_message_flags_0039B680_lui;
extern s32 overlay_message_id_0039B680_lui;
__asm__(".extern D_001D4CEC_0039B680_lui, 16");
__asm__(".extern D_001D4CE8_0039B680_lui, 16");
extern void (*D_001D6304)(void);
__asm__(".extern D_001D6304, 4");
extern s32 save_card_slot_to_keep;
__asm__(".extern save_card_slot_to_keep, 4");

/* Save screen state 17: waits for the new save file. Shows the failure message on an error,
   otherwise selects slot 0 and searches again. */
void save_card_state_creating_save(void) {
#ifdef VERSION_ASIA
    /* It also runs the after-create callback, and keeps the slot that was asked for. */
#endif
    struct MemoryCardState *card = &memory_card_state_0039B680;
    if (card->state == 2 && card->timer < 0) {
        if (card->message != 0) {
            overlay_message_id_0039B680_lui = 0x14;
            overlay_message_flags_0039B680 = ASIA_OR(overlay_message_flags_0039B680, overlay_message_flags_0039B680_lui) | 0x40;
        } else {
#ifdef VERSION_ASIA
            card->job_card2 = 0;
            card->save_slot = 0;
            if (overlay_message_flags_0039B680_lui & 0x1000) {
                card->save_slot = save_card_slot_to_keep;
                overlay_message_flags_0039B680_lui = overlay_message_flags_0039B680_lui & ~0x1000;
                save_card_slot_to_keep = -1;
            }
            overlay_message_id_0039B680_lui = 0x12;
        }
        if (D_001D6304 != 0) {
            D_001D6304();
            D_001D6304 = 0;
#else
            card->save_slot = 0;
            overlay_message_id_0039B680_lui = 0x1F;
            do { card->job_card2 = 0; } while (0);
#endif
        }
    }
}
/* localdecomp:end func_0039B680 */

/*
 * Retail reaches 0x1D4CEC and 0x1D4CE8 both through $gp and through lui, so the two forms need two
 * spellings of the same address.
 */

/* localdecomp:start func_0039B6E8 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 overlay_message_flags_0039B6E8_lui;
extern s32 overlay_message_id_0039B6E8_lui;
__asm__(".extern D_001D4CEC_0039B6E8_lui, 16");
__asm__(".extern D_001D4CE8_0039B6E8_lui, 16");
extern struct MemoryCardState memory_card_state_0039B6E8[];
extern void (*save_card_save_start_callback)(void);
extern u16 save_card_request_slot;
extern s32 overlay_message_flags_0039B6E8;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
} SaveCardRunStateCardView;

/* Save screen state 29: starts the save if the chosen slot is empty or overwriting is already
   allowed (flags 0x6000), otherwise asks before overwriting. */
void save_card_state_save_pending(void) {
    struct MemoryCardState *card = memory_card_state_0039B6E8;
    if (card->state == 2 && card->timer < 0) {
        if (((SaveCardRunStateCardView *)((u8 *)card + *(s32 *)&save_card_request_slot * 0x1C))->unk_30 == -1 || (overlay_message_flags_0039B6E8 & 0x6000) != 0) {
            save_card_clear_answers();
            overlay_message_flags_0039B6E8 = overlay_message_flags_0039B6E8_lui & ~0x4000;
            if (save_card_save_start_callback) {
                save_card_save_start_callback();
                save_card_save_start_callback = 0;
            }
            *(u16 *)&card->save_slot = save_card_request_slot;
            overlay_message_id_0039B6E8_lui = 0x19;
        } else {
            overlay_message_id_0039B6E8_lui = ASIA_OR(0x1F, 0x21);
        }
    }
}
/* localdecomp:end func_0039B6E8 */

/* `save_card_state_load_pending` (frontbin) -- PAL retail, matched with the flags of
   src/frontbin/39A6E0.c (-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack
   -mno-check-zero-division -fno-force-mem).

   The declarations this block needs (S_3969B8, `memory_card_state_0039B7A8`,
   D_001D62FC, `save_card_request_slot`) are the ones the file already has above the
   block, so only the body belongs here.

   Retail reaches the global at 0x1D4CE8 through %hi/%lo here
   (lui $at,0x1d ; sw $v1,0x4ce8($at)), while other functions of this file
   reach the same address through $gp (sw $v2,-0x7BC8($gp)).  With -G8 the
   compiler reaches a global whose size it knows through $gp, so the store
   here goes through a plain address instead: the compiler then splits the
   address into %hi/%lo and keeps the high half in $at. */

/* localdecomp:start func_0039B7A8 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 overlay_message_id_0039B7A8;
__asm__(".extern D_001D4CE8_0039B7A8, 16");
extern struct MemoryCardState memory_card_state_0039B7A8[];
extern void (*D_001D62FC)(void);
/* Save screen state 30: runs the load-start callback, sets the chosen slot and goes on to wait
   for the load. */
void save_card_state_load_pending(void) {
    struct MemoryCardState *card = memory_card_state_0039B7A8;
    if (card->state == 2 && card->timer < 0) {
        if (D_001D62FC) {
            D_001D62FC();
            D_001D62FC = 0;
        }
        *(u16 *)&card->save_slot = save_card_request_slot;
        card->job_card2 = 0;
        overlay_message_id_0039B7A8 = 0x17;
    }
}
/* localdecomp:end func_0039B7A8 */

/*
 * The PAL retail reaches the two globals at 0x001D4CE8 / 0x001D4CEC with absolute addressing (lui
 * + lw/sw), and with $gp-relative addressing for the two stores in the return delay slots. Under
 * this file's flags an unsized global gives gcc's split form (lui $v1 / lw $v0, 0x4CEC($v1))
 * instead. So the absolute accesses go through an alias declared sized with an `.extern X, 16`
 * hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which
 * the hint makes it expand with lui, as SN's single-pass Ps2EeAs did), and the two $gp ones
 * through the sized scalar aliases (`overlay_message_id_g` / `overlay_message_flags_g`, small
 * data).
 */

/* localdecomp:start func_0039B818 */
extern s32 overlay_message_flags_0039B818;
extern s32 overlay_message_id_0039B818;
__asm__(".extern D_001D4CEC_0039B818, 16");
__asm__(".extern D_001D4CE8_0039B818, 16");
extern struct MemoryCardState memory_card_state_0039B818;
/* Save screen state 18, the card holds a save: acts on load, save, re-check and failure flags,
   and leaves when the card is no longer ready. */
void save_card_state_has_save(void) {
    s32 flags = overlay_message_flags_0039B818;
    if (flags & 4) overlay_message_id_0039B818 = 0x1E;
    if (flags & 2) overlay_message_id_0039B818 = 0x1D;
    if (flags & 0x800) overlay_message_id_0039B818 = 0xC;
    if (flags & 0x80) {
        overlay_message_id_0039B818 = 0x18;
        overlay_message_flags_g = (flags ^ 0x80) | 0x40;
        return;
    }
    if (flags & 0x100) {
        overlay_message_id_0039B818 = 0x16;
        overlay_message_flags_g = (flags ^ 0x100) | 0x40;
        return;
    }
    if (memory_card_state_0039B818.type != 2) {
        overlay_message_id_g = 4;
        return;
    }
#ifdef VERSION_ASIA
    if (memory_card_state_0039B818.unk_10 != 0) {
        overlay_message_id_g = 5;
        return;
    }
#endif
    if (memory_card_state_0039B818.unk_17C) overlay_message_id_0039B818 = 1;
}
/* localdecomp:end func_0039B818 */

/* From the NTSC decomp's func_00396AE0. */


/* localdecomp:start func_0039B8D0 */
extern s32 overlay_message_flags_0039B8D0;
extern s32 overlay_message_id_0039B8D0;
__asm__(".extern D_001D4CEC_0039B8D0, 16");
__asm__(".extern D_001D4CE8_0039B8D0, 16");

/* Save screen state 19, format failed message: returns to state 4 once the message is dismissed. */
/* Retail reads the flag through the address register itself
   (lui $v0,0x1D / lw $v0,0x4CEC($v0)) and writes the state through $at
   (lui $at,0x1D / sw $v0,0x4CE8($at)): the assembler's expansions. Under this
   file's flags (split addresses) unsized globals give gcc's split form instead
   (lui $v1 / lw $v0,0x4CEC($v1)), which is what the US needed
   -mno-split-addresses for; both go through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did). */
void save_card_state_format_failed(void) {
    if (!(overlay_message_flags_0039B8D0 & 0x40)) {
        overlay_message_id_0039B8D0 = 4;
    }
}
/* localdecomp:end func_0039B8D0 */

/* localdecomp:start func_0039B8F8 */
extern s32 overlay_message_flags_0039B8F8;
extern s32 overlay_message_id_0039B8F8;
__asm__(".extern D_001D4CEC_0039B8F8, 16");
__asm__(".extern D_001D4CE8_0039B8F8, 16");
/*
 * With an unsized symbol gcc splits the address over two registers ($v1 for the high half, $v0 for
 * the loaded word); the assembler's expansion puts the high half in the load's own register and
 * uses $at for the store. Retail does the latter (see `save_card_state_save_failed`,
 * `save_screen_state_formatting`, `save_card_message_active`), so the two globals go through an
 * alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves
 * the access to the assembler as one macro, which the hint makes it expand with lui, as SN's
 * single-pass Ps2EeAs did).
 */

extern void (*D_001D6304)(void);
/* Save screen state 20, create failed message: runs the after-create callback once and returns
   to state 4 when the message is dismissed. */
void save_card_state_create_failed(void) {
    if (D_001D6304 != 0) {
        D_001D6304();
        D_001D6304 = 0;
    }
    if (!(overlay_message_flags_0039B8F8 & 0x40)) {
        overlay_message_id_0039B8F8 = 4;
    }
}
/* localdecomp:end func_0039B8F8 */

/*
 * Retail reaches `overlay_message_id` with `lui $at` + `sw`, i.e. a lui/lw pair with the high half
 * in $at, not the $gp form a sized global would give: the store goes through an alias declared
 * sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the
 * assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs
 * did).
 */

/* localdecomp:start func_0039B940 */
extern s32 overlay_message_id_0039B940;
__asm__(".extern D_001D4CE8_0039B940, 16");
/* Save screen state 21, not enough room: returns to state 4 when the card is no longer ready. */
void save_card_state_no_room(void) {
#ifdef VERSION_ASIA
    extern struct MemoryCardState memory_card_state_no_room[];
    struct MemoryCardState *card = memory_card_state_no_room;
    if (card->type != 2) {
        overlay_message_id_g = 4;
        return;
    }
    if (card->unk_10 != 0) overlay_message_id_0039B940 = 5;
#else
    if (memory_card_type[0] != 2) {
        overlay_message_id_0039B940 = 4;
    }
#endif
}
/* localdecomp:end func_0039B940 */

/*
 * The `overlay_message_flags` / `overlay_message_id` accesses go through an alias declared sized
 * with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the
 * assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs
 * did): with an unsized symbol gcc splits the address into lui $v1 / lw $v0, the retail wants the
 * high half in the destination register.
 */


/* localdecomp:start func_0039B968 */
extern s32 overlay_message_flags_0039B968;
extern s32 overlay_message_id_0039B968;
__asm__(".extern D_001D4CEC_0039B968, 16");
__asm__(".extern D_001D4CE8_0039B968, 16");
extern void (*D_001D6300)(void);
/* Save screen state 22, load failed message: runs the after-load callback once and returns to
   state 4 when the message is dismissed. */
void save_card_state_load_failed(void) {
    if (D_001D6300 != 0) {
        D_001D6300();
        D_001D6300 = 0;
    }
    if (!(overlay_message_flags_0039B968 & 0x40)) {
        overlay_message_id_0039B968 = 4;
    }
}
/* localdecomp:end func_0039B968 */
