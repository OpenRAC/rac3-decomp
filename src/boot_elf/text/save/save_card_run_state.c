#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_run_state.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/save_types.h"
#include "structs/frontbin_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_card_run_state(void);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_0039B1C0 */
__asm__(".extern D_001D4CE8_g_00395FF0, 4");
__asm__(".extern D_001D9FA4_g_00395FF0, 4");
extern struct MemoryCardState memory_card_state_0039B1C0[];
extern u8 save_card_trouble;
extern s32 save_card_step_g_00395FF0;
extern s32 save_card_step_0039B1C0;
extern volatile s32 save_screen_flags_0039B1C0;
extern s32 save_screen_state_frames_g_00395FF0;
extern s32 save_screen_state_frames;
extern void (*save_card_state_handlers[])(void);
/* Runs the save screen once per frame: notes card trouble, moves to the failure states when a
   save or load has failed, calls the current state's handler and counts the frames spent in that
   state. */
extern s32 save_card_settle_frames;
__asm__(".extern save_card_settle_frames, 4");
extern s32 save_screen_flags_g;
__asm__(".extern save_screen_flags_g, 4");
extern s32 save_screen_flags_lui;
__asm__(".extern save_screen_flags_lui, 16");
void save_card_run_state(void) {
#ifdef VERSION_ASIA
    s32 previous_state;
    s32 flags;
    s32 frames = save_card_settle_frames - 1;
    save_card_settle_frames = frames >= 0 ? frames : 0;
    if (memory_card_state_0039B1C0->message != 0 ||
        (memory_card_state_0039B1C0->type == 2 && memory_card_state_0039B1C0->unk_10 != 0) ||
        memory_card_state_0039B1C0->unk_24 > 0) {
        do { save_card_trouble = 1; } while (0);
        flags = save_screen_flags_lui;
    } else {
        flags = save_screen_flags_g;
    }
    previous_state = save_card_step_g_00395FF0;
#else
    struct MemoryCardState *card = memory_card_state_0039B1C0;
    s32 previous_state;
    s32 flags;
    if (card->message != 0 || (card->type == 2 && card->unk_10 != 0) || card->unk_24 > 0) {
        save_card_trouble = 1;
    }
    previous_state = save_card_step_g_00395FF0;
    flags = save_screen_flags_0039B1C0;
#endif
#ifdef VERSION_ASIA
    if (flags & 0x80) {
        save_card_step_0039B1C0 = 0x18;
        save_screen_flags_lui = (flags & ~0x80) | 0x40;
    }
    flags = save_screen_flags_lui;
    if (flags & 0x100) {
        save_card_step_0039B1C0 = 0x16;
        save_screen_flags_lui = (flags & ~0x100) | 0x40;
    }
#else
    if (flags & 0x80) {
        save_card_step_0039B1C0 = 0x18;
        save_screen_flags_0039B1C0 = (flags & -129) | 0x40;
        flags = save_screen_flags_0039B1C0;
    }
    if (flags & 0x100) {
        save_card_step_0039B1C0 = 0x16;
        save_screen_flags_0039B1C0 = (flags & -257) | 0x40;
    }
#endif
    save_card_state_handlers[save_card_step_0039B1C0]();
    save_screen_state_frames_g_00395FF0 = save_screen_state_frames + 1;
    if (save_card_step_0039B1C0 != previous_state) {
        save_screen_state_frames = 0;
    }
}
/* localdecomp:end func_0039B1C0 */


/* localdecomp:start func_0039B2D0 */
#ifdef VERSION_ASIA
extern struct MemoryCardState memory_card_state;
extern s32 save_card_settle_frames;
__asm__(".extern save_card_settle_frames, 4");
void save_card_state_init(void)
{
        struct MemoryCardState *card = &memory_card_state;
    card->unk_17C = 0;
    card->unk_10 = 0;
    *(s32 *)CORE_ADDRESS(0x001D4CE8) = 4;
    save_card_settle_frames = 5;
}
#else

extern struct MemoryCardState memory_card_state;
extern s32 save_card_step_g;

/* Save screen state 0: resets the card fields it uses and goes to state 4. */
void save_card_state_init(void) {
    struct MemoryCardState *card = &memory_card_state;
    save_card_step_g = 4;
    card->unk_17C = 0;
    card->unk_10 = 0;
}
#endif
/* localdecomp:end func_0039B2D0 */

/* localdecomp:start func_0039B2F0 */
__asm__(".extern D_001D4CE8_00396122, 4");
__asm__(".extern D_001D4CEC_00396122, 4");
extern struct MemoryCardState memory_card_state_0039B2F0;
extern s32 save_card_step_00396122;
extern s32 save_screen_flags_00396122;
extern s32 save_card_step_0039B2F0;
extern s32 save_screen_flags_0039B2F0;
/* Save screen state 1, the card has a usable save: waits for a save or load request or a
   failure, and leaves when the card stops being ready. */
void save_card_state_good_save(void) {
    if (memory_card_state_0039B2F0.unk_17C == 0 && memory_card_state_0039B2F0.type != 2) {
        save_card_step_00396122 = 4;
        return;
    }
    if (memory_card_state_0039B2F0.unk_17C != 0 && memory_card_state_0039B2F0.type != 2) {
        memory_card_state_0039B2F0.unk_17C = 0;
        save_card_step_0039B2F0 = 3;
        save_screen_flags_00396122 = save_screen_flags_00396122 | 1;
        return;
    }
    if (save_screen_flags_0039B2F0 & 4) {
        save_card_step_00396122 = 0x1E;
        return;
    }
    if (save_screen_flags_0039B2F0 & 2) {
        save_card_step_00396122 = 0x1D;
        return;
    }
    if (memory_card_state_0039B2F0.unk_17C == 0 || (memory_card_state_0039B2F0.type == 2 && memory_card_state_0039B2F0.unk_10 != 0)) {
        save_card_step_00396122 = 5;
        return;
    }
    if (save_screen_flags_0039B2F0 & 0x80) {
        save_card_step_0039B2F0 = 0x18;
        save_screen_flags_00396122 = (save_screen_flags_0039B2F0 ^ 0x80) | 0x40;
        return;
    }
    if (save_screen_flags_0039B2F0 & 0x100) {
        save_card_step_0039B2F0 = 0x16;
        save_screen_flags_00396122 = (save_screen_flags_0039B2F0 ^ 0x100) | 0x40;
        return;
    }
    if (save_screen_flags_0039B2F0 & 0x200) {
        save_screen_flags_0039B2F0 = save_screen_flags_0039B2F0 ^ 0x200;
        save_card_step_0039B2F0 = 0x1C;
    }
}
/* localdecomp:end func_0039B2F0 */

/* localdecomp:start func_0039B418 */
__asm__(".extern D_001D6300_0039B418, 4");
extern s32 save_card_step_0039B418;
extern s32 (*save_card_load_done_callback)();
extern struct MemoryCardState memory_card_state_0039B418[];

/*
 * Save screen state 2: runs the pending after-load callback once and goes to state 1. Ps2EeAs only
 * uses $gp for this if it knows it is small before the use.
 */
void save_card_state_after_load(void) {
    if (save_card_load_done_callback != 0) {
        save_card_load_done_callback();
        save_card_load_done_callback = 0;
    }
    if (memory_card_state_0039B418->message == 0) {
        memory_card_state_0039B418->unk_17C = 1;
    }
    save_card_step_0039B418 = 1;
}
/* localdecomp:end func_0039B418 */

extern u8 save_screen_flags_0039B468;
extern s32 save_card_step_0039B468;
/* localdecomp:start func_0039B468 */
#ifdef VERSION_ASIA
extern void func_0039C3D0(void);
extern s32 overlay_message_id_warning;
extern u8 overlay_message_flags_warning;
__asm__(".extern overlay_message_id_warning, 16");
__asm__(".extern overlay_message_flags_warning, 16");
void save_card_state_warning_front(void)
{
        if ((overlay_message_flags_warning ^ 1) & 1) {
        func_0039C3D0();
        overlay_message_id_warning = 4;
    }
}
#else
/* Save screen state 3, a warning is showing: goes to state 4 once flag bit 0 is cleared. */
void save_card_state_warning_front(void) {
    if ((save_screen_flags_0039B468 ^ 1) & 1) {
        save_card_step_0039B468 = 4;
    }
}
#endif
/* localdecomp:end func_0039B468 */

/* localdecomp:start func_0039B490 */


/* Save screen state 4: cancels the card job and goes on to check the card (state 6). */
void save_card_state_clear_jobs(void) {
    struct MemoryCardState *card = &memory_card_state;
    card->timer = -1;
    save_card_step_g = 6;
    card->job_card = -1;
}
/* localdecomp:end func_0039B490 */

/* localdecomp:start func_0039B4B8 */
/* Save screen state 5: the same as state 4, cancels the card job and goes to state 6. */
void save_card_state_clear_jobs_alt(void) {
    struct MemoryCardState *card = &memory_card_state;
    card->timer = -1;
    save_card_step_g = 6;
    card->job_card = -1;
}
/* localdecomp:end func_0039B4B8 */

/* localdecomp:start func_0039B4E0 */
#ifdef VERSION_ASIA
extern s32 overlay_message_id_0039B4E0;
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_g;
extern volatile s32 overlay_message_flags_0039B4E0;
__asm__(".extern overlay_message_flags_0039B4E0, 16");
__asm__(".extern overlay_message_id_0039B4E0, 16");

void save_card_state_check_card(void) {
    extern s32 save_card_settle_frames;
    extern struct MemoryCardState memory_card_state_check[];
    struct MemoryCardState *card;
    struct MemoryCardState *state;
    s32 none; s32 zero;
    overlay_message_flags_g = overlay_message_flags_0039B4E0 & ~0x20;
    card = memory_card_state_check;
    none = 0;
    if (card->type != 2) return;
    if (card->unk_10 != 0 && card->held == 0) {
        card->unk_10 = 0;
        overlay_message_id_0039B4E0 = 7;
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
    if (save_card_settle_frames > zero) overlay_message_id_0039B4E0 = 0xB;
}
#else
extern s32 memory_card_state_0039B4E0[];
extern s32 save_card_step_0039B4E0;
extern s32 save_screen_flags_0039B4E0;
/* Save screen state 6: once a card is ready, goes to the unformatted state when it is not
   formatted, otherwise to the formatted state. */
void save_card_state_check_card(void) {
    struct MemoryCardState *card = memory_card_state_0039B4E0;
    save_screen_flags_0039B4E0 &= ~0x20;
    if (card->type == 2) {
        if (card->held == 0) {
            save_card_step_0039B4E0 = 7;
            return;
        }
        if (card->unk_10) {
            card->unk_10 = 0;
            save_card_step_0039B4E0 = 0xB;
            return;
        }
        save_card_step_0039B4E0 = 0xB;
    }
}
#endif
/* localdecomp:end func_0039B4E0 */

/* localdecomp:start func_0039B548 */
#ifdef VERSION_ASIA
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_0039B548;
extern s32 overlay_message_id_0039B548;
__asm__(".extern overlay_message_flags_0039B548, 16");
__asm__(".extern overlay_message_id_0039B548, 16");
extern s32 memory_card_type[];
extern u8 D_001D5BDD;
void save_card_state_unformatted_front(void) {
    extern struct MemoryCardState memory_card_state_unformatted[];
    struct MemoryCardState *card = memory_card_state_unformatted;
    if (card->type != 2) {
        overlay_message_id_g = 4;
        return;
    }
    if (card->unk_10 != 0) {
        overlay_message_id_g = 5;
        return;
    }
    if (D_001D5BDD != 0 || (overlay_message_flags_0039B548 & 0x12)) overlay_message_id_0039B548 = 8;
}
#else
extern SaveCardFlagBits save_screen_flags_f;
extern s32 memory_card_type[];
extern u8 D_001D5BDD;
/* Save screen state 7, unformatted card: offers to format it when the player wants to save. */
void save_card_state_unformatted_front(void) {
    if (memory_card_type[0] != 2) {
        save_card_step_g = 4;
        return;
    }
    if (D_001D5BDD != 0 || (*(s32 *)&save_screen_flags_f & 0x12)) save_card_step_g = 8;
}
#endif
/* localdecomp:end func_0039B548 */

/* localdecomp:start func_0039B598 */
#ifdef VERSION_ASIA
extern s32 overlay_message_flags_0039B598;
extern u8 front_end_active_0039B598;
extern s32 overlay_message_id_0039B598_lui;
__asm__(".extern overlay_message_flags_0039B598, 16");
__asm__(".extern front_end_active_0039B598, 16");
__asm__(".extern overlay_message_id_0039B598_lui, 16");
extern s32 memory_card_state_0039B598[];
extern s32 overlay_message_id_0039B598;
extern void func_0039C408(void);
void save_card_state_prompt_format_front(void) {
    s32 flags;
    if (memory_card_state_0039B598[2] != 2) {
        overlay_message_id_0039B598 = 4;
        return;
    }
    if (memory_card_state_0039B598[4] != 0) {
        overlay_message_id_0039B598 = 5;
        return;
    }
    flags = overlay_message_flags_0039B598;
    if (flags & 0x20) {
        func_0039C408();
        if (front_end_active_0039B598) overlay_message_id_0039B598 = 0x1A;
        else overlay_message_id_0039B598 = 7;
    } else if (flags & 8) {
        overlay_message_flags_0039B598 = flags ^ 8;
        overlay_message_id_0039B598_lui = 9;
    }
}
#else
#ifdef VERSION_ASIA
extern s32 overlay_message_flags_0039B1B8;
extern u8 front_end_active_0039B1B8;
extern s32 overlay_message_id_0039B1B8_lui;
__asm__(".extern D_001D4CEC_0039B1B8, 16");
__asm__(".extern D_001D5BDC_0039B1B8, 16");
__asm__(".extern D_001D4CE8_0039B1B8_lui, 16");
extern s32 memory_card_state_0039B1B8[];
extern s32 overlay_message_id_0039B1B8;
extern void func_0039C408(void);
void save_card_state_prompt_format_front(void) {
    s32 flags;
    if (memory_card_state_0039B1B8[2] != 2) {
        overlay_message_id_0039B1B8 = 4;
        return;
    }
    if (memory_card_state_0039B1B8[4] != 0) {
        overlay_message_id_0039B1B8 = 5;
        return;
    }
    flags = overlay_message_flags_0039B1B8;
    if (flags & 0x20) {
        func_0039C408();
        if (front_end_active_0039B1B8) overlay_message_id_0039B1B8 = 0x1A;
        else overlay_message_id_0039B1B8 = 7;
    } else if (flags & 8) {
        overlay_message_flags_0039B1B8 = flags ^ 8;
        overlay_message_id_0039B1B8_lui = 9;
    }
}
#else
extern s32 memory_card_state_0039B598[];
extern s32 save_card_step_0039B598;
extern s32 save_screen_flags_0039B598;
extern u8 front_end_active;
extern void save_card_clear_answers(void);
/* Save screen state 8, asks to format the card: 'no' (flag 0x20) backs out, 'yes' (flag 8)
   starts the format. */
void save_card_state_prompt_format_front(void) {
    s32 flags;
    if (memory_card_state_0039B598[2] != 2) {
        save_card_step_0039B598 = 4;
        return;
    }
    flags = save_screen_flags_0039B598;
    if (flags & 0x20) {
        save_card_clear_answers();
        if (front_end_active) save_card_step_0039B598 = 0x1A;
        else save_card_step_0039B598 = 7;
    } else if (flags & 8) {
        save_screen_flags_0039B598 = flags ^ 8;
        save_card_step_0039B598 = 9;
    }
}
#endif
#endif
/* localdecomp:end func_0039B598 */

/* localdecomp:start func_0039B628 */
/* Save screen state 9: orders the card format (job 3) if the card is free and goes on to wait
   for it. */
void save_screen_state_format_pending(void) {
    struct MemoryCardState *card = &memory_card_state;
    card->unk_10 = 0;
    if (card->timer < 0) {
        card->job_card = 0;
        card->timer = 3;
    }
    save_card_step_g = 10;
}
/* localdecomp:end func_0039B628 */

/* localdecomp:start func_0039B658 */
extern struct MemoryCardState memory_card_state_0039B658[];
extern s32 save_screen_flags_0039B658;
extern s32 save_card_step_0039B658;
/* Save screen state 10: waits for the format, then goes to the failure message or on to create a
   save. */
void save_screen_state_formatting(void) {
    struct MemoryCardState *card = memory_card_state_0039B658;
    if (card->state == 2 && card->timer < 0) {
        if (card->message) {
            save_card_step_0039B658 = 0x13;
            save_screen_flags_0039B658 |= 0x40;
        } else {
            save_card_step_0039B658 = 0x10;
        }
    }
}
/* localdecomp:end func_0039B658 */

/* localdecomp:start func_0039B6B8 */
extern s32 save_screen_flags_0039B6B8;
extern s32 save_card_step_0039B6B8;
/* Save screen state 11, formatted card: looks for a save once a save, load or re-check is
   requested. */
void save_card_state_formatted(void) {
    s32 flags;
    if (memory_card_type[0] != 2) {
        save_card_step_0039B6B8 = 4;
        return;
    }
    flags = save_screen_flags_0039B6B8;
    if (flags & 0x806) {
        save_card_step_0039B6B8 = 0xC;
        return;
    }
    if (flags & 0x200) {
        save_card_step_0039B6B8 = 0x1C;
    }
}
/* localdecomp:end func_0039B6B8 */

/* localdecomp:start func_0039B708 */
extern s32 memory_card_state_0039B708[];
extern s32 save_card_step_0039B708;
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
/* Save screen state 12: when the card is free, orders a search for save files (job 7). */
void save_card_state_check_save(void) {
    struct MemoryCardState *card_words = memory_card_state_0039B708;
    if (card_words->state == 2 && card_words->timer < 0) {
        card_words->timer = 7;
        card_words->unk_10 = 0;
card_words->job_card = 0;
        save_card_step_0039B708 = 0xD;
        D_001D4CEC_0039B708.b.f11 = 0;
    }
}
/* localdecomp:end func_0039B708 */

/* localdecomp:start func_0039B760 */
extern struct MemoryCardState memory_card_state_0039B760[];
extern s32 save_card_step_0039B760;
/* Save screen state 13: waits for the search, then goes to the has-save, no-save or
   not-enough-room state. */
extern void save_card_clear_requests(void);
void save_card_state_looking(void) {
    struct MemoryCardState *card = memory_card_state_0039B760;
    if (card->state != 2) return;
    if (card->timer >= 0) return;
#ifdef VERSION_ASIA
    if (card->message != 0) {
        save_card_clear_requests();
        save_card_step_0039B760 = 4;
    } else if (card->type != 2) {
        save_card_step_0039B760 = 4;
    } else if (card->save_slot == -2) {
        if (card->unk_0C + card->unk_20 >= 0x258) save_card_step_0039B760 = 0xE;
        else save_card_step_0039B760 = 0x15;
    } else if (card->save_slot >= -1) {
        save_card_step_0039B760 = 0x12;
    }
#else
    if (card->message != 0) {
        save_card_step_0039B760 = 0xE;
        return;
    }
    if (card->type != 2) {
        save_card_step_0039B760 = 4;
        return;
    }
    if (card->save_slot == -2) {
        if (card->unk_0C + card->unk_20 < 0x258) {
            save_card_step_0039B760 = 0x15;
            return;
        }
        save_card_step_0039B760 = 0xE;
        return;
    }
    if (card->save_slot >= -1) {
        save_card_step_0039B760 = 0x12;
    }
#endif
}
/* localdecomp:end func_0039B760 */

/* localdecomp:start func_0039B7F8 */
extern struct MemoryCardState memory_card_state_0039B7F8[];
extern s32 save_screen_flags_0039B7F8;
extern s32 save_card_step_0039B7F8;
/* Save screen state 31: after a save file has been created, orders another search for saves (job
   7). */
void save_card_state_recheck_pending(void) {
    struct MemoryCardState *card = memory_card_state_0039B7F8;
    if (card->state == 2 && card->timer < 0) {
        card->timer = 7;
        card->unk_10 = 0;
        card->job_card = 0;
        save_screen_flags_0039B7F8 &= ~0x800;
        save_card_step_0039B7F8 = 0x20;
    }
}
/* localdecomp:end func_0039B7F8 */

/* localdecomp:start func_0039B850 */
__asm__(".extern D_001D4CEC_00396682, 4");
__asm__(".extern D_001D62F0_0039B850, 4");
__asm__(".extern D_001D6304_0039B850, 4");
extern struct MemoryCardState memory_card_state_0039B850;
extern s32 save_screen_flags_00396682;
extern s32 save_screen_flags_0039B850;
extern s32 save_card_step_0039B850;
extern void (*save_card_create_done_callback)(void);
extern s32 save_card_chosen_slot;
/* Save screen state 32: waits for the search that follows creating a save, applies a slot chosen
   meanwhile (flag 0x1000), then runs the after-create callback once. */
void save_card_state_recheck(void) {
    s32 next_state;
    s32 value;
    s32 flags;
    s32 flags_now;
    value = memory_card_state_0039B850.state;
    if (value == 2 && memory_card_state_0039B850.timer < 0) {
        if (memory_card_state_0039B850.message != 0) {
            flags = save_screen_flags_00396682;
            next_state = 0x18; save_card_step_0039B850 = next_state; save_screen_flags_00396682 = flags | 0x40;
            goto cb;
        }
        if (memory_card_state_0039B850.type != value) {
            save_card_step_0039B850 = 4;
        } else {
            value = memory_card_state_0039B850.save_slot;
            if (value == -2) {
                if (memory_card_state_0039B850.unk_0C + memory_card_state_0039B850.unk_20 >= 0x258) {
                    flags = save_screen_flags_0039B850;
                    next_state = 0x18; save_card_step_0039B850 = next_state; save_screen_flags_00396682 = flags | 0x40;
                } else {
                    save_card_step_0039B850 = 0x15;
                }
            } else if (value < -1) {
            } else if (value != -1) {
                save_card_step_0039B850 = 0x12;
            } else {
                flags_now = save_screen_flags_0039B850;
                if (flags_now & 0x1000) {
                    s32 slot = *(u16 *)&save_card_chosen_slot;
                    save_card_chosen_slot = value;
                    memory_card_state_0039B850.save_slot = slot;
                    save_screen_flags_0039B850 = flags_now & ~0x1000;
                }
                save_card_step_0039B850 = 0x12;
            }
        }
cb:
        if (save_card_create_done_callback != 0) {
            save_card_create_done_callback();
            save_card_create_done_callback = 0;
        }
    }
}
/* localdecomp:end func_0039B850 */

/* localdecomp:start func_0039B950 */
#ifdef VERSION_ASIA
extern s32 overlay_message_flags_g;
extern s32 overlay_message_id_g;
extern s32 overlay_message_id_0039B950;
__asm__(".extern overlay_message_id_0039B950, 16");
void save_card_state_no_save(void) {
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
    if (overlay_message_flags_g & 0x12) overlay_message_id_0039B950 = 15;
}
#else
extern s32 save_screen_flags_g;
/* Save screen state 14, formatted card without a save: offers to create one when the player
   wants to save. */
void save_card_state_no_save(void) {
    if (memory_card_type[0] != 2) {
        save_card_step_g = 4;
        return;
    }
    if (save_screen_flags_g & 0x12) save_card_step_g = 15;
}
#endif
/* localdecomp:end func_0039B950 */

/* localdecomp:start func_0039B990 */
extern s32 save_screen_flags_0039B990;
extern s32 save_card_step_0039B990;
/* Save screen state 15, asks to create a save file: 'no' (flag 0x20) backs out, 'yes' (flag
   0x2000) goes on to create it. */
void save_card_state_prompt_create_save(void) {
    s32 flags;
    if (memory_card_type[0] != 2) { save_card_step_0039B990 = 4; return; }
    flags = save_screen_flags_0039B990;
    if (flags & 0x20) {
        save_screen_flags_0039B990 = flags ^ 0x20;
        if (front_end_active != 0) { save_card_step_0039B990 = 0x1B; } else { save_card_step_0039B990 = 0xE; }
        return;
    }
    if (flags & 0x2000) { save_card_step_0039B990 = 0x10; }
}
/* localdecomp:end func_0039B990 */

/* localdecomp:start func_0039BA00 */
extern struct MemoryCardState memory_card_state_0039BA00[];
extern s32 save_screen_flags_0039BA00;
extern s32 save_card_step_0039BA00;
/* Save screen state 16: when the card is free, orders a new save file (job 9). */
void save_card_state_create_save_pending(void) {
    struct MemoryCardState *card = memory_card_state_0039BA00;
    if (card->state == 2 && card->timer < 0) {
        card->timer = 9;
        save_screen_flags_0039BA00 &= ~2;
        save_screen_flags_0039BA00 &= ~0x10;
        card->job_card = 0;
        save_card_step_0039BA00 = 0x11;
    }
}
/* localdecomp:end func_0039BA00 */

/* localdecomp:start func_0039BA60 */
#ifdef VERSION_ASIA
extern struct MemoryCardState memory_card_state_0039BA60;
extern s32 overlay_message_flags_0039BA60;
extern s32 overlay_message_flags_0039BA60_lui;
extern s32 overlay_message_id_0039BA60_lui;
__asm__(".extern overlay_message_flags_0039BA60_lui, 16");
__asm__(".extern overlay_message_id_0039BA60_lui, 16");
extern void (*save_card_create_done_callback)(void);
__asm__(".extern D_001D6304_0039B850, 4");
extern s32 save_card_slot_to_keep;
__asm__(".extern save_card_slot_to_keep, 4");

void save_card_state_creating_save(void) {
        struct MemoryCardState *card = &memory_card_state_0039BA60;
    if (card->state == 2 && card->timer < 0) {
        if (card->message != 0) {
            overlay_message_id_0039BA60_lui = 0x14;
            overlay_message_flags_0039BA60 = ASIA_OR(overlay_message_flags_0039BA60, overlay_message_flags_0039BA60_lui) | 0x40;
        } else {
            card->job_card2 = 0;
            card->save_slot = 0;
            if (overlay_message_flags_0039BA60_lui & 0x1000) {
                card->save_slot = save_card_slot_to_keep;
                overlay_message_flags_0039BA60_lui = overlay_message_flags_0039BA60_lui & ~0x1000;
                save_card_slot_to_keep = -1;
            }
            overlay_message_id_0039BA60_lui = 0x12;
        }
        if (save_card_create_done_callback != 0) {
            save_card_create_done_callback();
            save_card_create_done_callback = 0;
        }
    }
}
#else
extern struct MemoryCardState memory_card_state_0039BA60;
extern s32 save_screen_flags_0039BA60;
extern s32 save_card_step_0039BA60;
/* Save screen state 17: waits for the new save file. Shows the failure message on an error,
   otherwise selects slot 0 and searches again. */
void save_card_state_creating_save(void) {
    struct MemoryCardState *card = &memory_card_state_0039BA60;
    if (card->state == 2 && card->timer < 0) {
        if (card->message != 0) {
            save_card_step_0039BA60 = 0x14;
            save_screen_flags_0039BA60 |= 0x40;
        } else {
            card->job_card2 = 0;
            card->save_slot = 0;
            save_card_step_0039BA60 = 0x1F;
        }
    }
}
#endif
/* localdecomp:end func_0039BA60 */

/* localdecomp:start func_0039BAC8 */
__asm__(".extern D_001D6308, 2");
__asm__(".extern D_001D62F4_0039BAC8, 4");
extern struct MemoryCardState memory_card_state_0039BAC8[];
extern void (*save_card_save_start_callback)(void);
extern u16 save_card_request_slot;
extern s32 save_card_step_0039BAC8;
extern s32 save_screen_flags_0039BAC8;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
} SaveCardRunStateCard;

/* Save screen state 29: starts the save if the chosen slot is empty or overwriting is already
   allowed (flags 0x6000), otherwise asks before overwriting. */
void save_card_state_save_pending(void) {
    struct MemoryCardState *card = memory_card_state_0039BAC8;
    if (card->state == 2 && card->timer < 0) {
        if (((SaveCardRunStateCard *)((u8 *)card + *(s32 *)&save_card_request_slot * 0x1C))->unk_30 == -1 || (save_screen_flags_0039BAC8 & 0x6000) != 0) {
            save_card_clear_answers();
            save_screen_flags_0039BAC8 &= ~0x4000;
            if (save_card_save_start_callback) {
                save_card_save_start_callback();
                save_card_save_start_callback = 0;
            }
            *(u16 *)&card->save_slot = save_card_request_slot;
            save_card_step_0039BAC8 = 0x19;
        } else {
            save_card_step_0039BAC8 = ASIA_OR(0x1F, 0x21);
        }
    }
}
/* localdecomp:end func_0039BAC8 */

/* localdecomp:start func_0039BB88 */
__asm__(".extern D_001D62FC, 4");
__asm__(".extern D_001D6308, 2");
extern struct MemoryCardState memory_card_state_0039BB88[];
extern void (*save_card_load_start_callback)(void);
extern s32 save_card_step_0039BB88;
/*
 * Save screen state 30: runs the load-start callback, sets the chosen slot and goes on to wait for
 * the load. Ps2EeAs only uses $gp for these if it knows they are small before the use.
 */
void save_card_state_load_pending(void) {
    struct MemoryCardState *card = memory_card_state_0039BB88;
    if (card->state == 2 && card->timer < 0) {
        if (save_card_load_start_callback) {
            save_card_load_start_callback();
            save_card_load_start_callback = 0;
        }
        *(u16 *)&card->save_slot = save_card_request_slot;
        card->job_card2 = 0;
        save_card_step_0039BB88 = 0x17;
    }
}
/* localdecomp:end func_0039BB88 */

/* localdecomp:start func_0039BBF8 */
#ifdef VERSION_ASIA
extern s32 overlay_message_flags_g;
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_0039BBF8;
extern s32 overlay_message_id_0039BBF8;
__asm__(".extern overlay_message_flags_0039BBF8, 16");
__asm__(".extern overlay_message_id_0039BBF8, 16");
extern struct MemoryCardState memory_card_state_0039BBF8;
void save_card_state_has_save(void) {
    s32 flags = overlay_message_flags_0039BBF8;
    if (flags & 4) overlay_message_id_0039BBF8 = 0x1E;
    if (flags & 2) overlay_message_id_0039BBF8 = 0x1D;
    if (flags & 0x800) overlay_message_id_0039BBF8 = 0xC;
    if (flags & 0x80) {
        overlay_message_id_0039BBF8 = 0x18;
        overlay_message_flags_g = (flags ^ 0x80) | 0x40;
        return;
    }
    if (flags & 0x100) {
        overlay_message_id_0039BBF8 = 0x16;
        overlay_message_flags_g = (flags ^ 0x100) | 0x40;
        return;
    }
    if (memory_card_state_0039BBF8.type != 2) {
        overlay_message_id_g = 4;
        return;
    }
    if (memory_card_state_0039BBF8.unk_10 != 0) {
        overlay_message_id_g = 5;
        return;
    }
    if (memory_card_state_0039BBF8.unk_17C) overlay_message_id_0039BBF8 = 1;
}
#else
extern struct MemoryCardState memory_card_state_0039BBF8;
extern s32 save_card_step_0039BBF8;
extern s32 save_screen_flags_0039BBF8;
/* Save screen state 18, the card holds a save: acts on load, save, re-check and failure flags,
   and leaves when the card is no longer ready. */
void save_card_state_has_save(void) {
    s32 flags = save_screen_flags_0039BBF8;
    if (flags & 4) save_card_step_0039BBF8 = 0x1E;
    if (flags & 2) save_card_step_0039BBF8 = 0x1D;
    if (flags & 0x800) save_card_step_0039BBF8 = 0xC;
    if (flags & 0x80) {
        save_card_step_0039BBF8 = 0x18;
        save_screen_flags_0039BBF8 = (flags ^ 0x80) | 0x40;
        return;
    }
    if (flags & 0x100) {
        save_card_step_0039BBF8 = 0x16;
        save_screen_flags_0039BBF8 = (flags ^ 0x100) | 0x40;
        return;
    }
    if (memory_card_state_0039BBF8.type != 2) {
        save_card_step_0039BBF8 = 4;
        return;
    }
    if (memory_card_state_0039BBF8.unk_17C) save_card_step_0039BBF8 = 1;
}
#endif
/* localdecomp:end func_0039BBF8 */
