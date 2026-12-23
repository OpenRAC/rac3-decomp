#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_card_state_prompt_begin_unformatted.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 39A6E0.c's earlier functions */
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad1[0x150];
    s32 f164;
    s32 f168;
    u8 pad2[0x10];
    s32 f17c;
} SaveCardJobView;
extern SaveCardJobView memory_card_state;
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_g;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } SaveCardFlagBits;
extern s32 memory_card_type[];
extern void save_card_clear_answers(void);
extern u16 save_card_request_slot;
extern s32 overlay_message_flags[];

typedef struct { u8 p0[8]; s32 card_status; u8 p1[4]; s32 f10; u8 p2[0x15C-0x14]; s32 manager_state; u8 p3[4]; s32 job; u8 p4[4]; s32 error; u8 p5[0x17C-0x170]; s32 f17C; } SaveCardStatusView;
extern SaveCardStatusView memory_card_state_0039BAD8[];
extern s32 overlay_message_id_0039BAD8;
extern s32 overlay_message_flags_0039BAD8;
#define P D_142430_0039BAD8[0]
/* localdecomp:start func_0039BAD8 */
extern s32 overlay_message_id_0039BAD8_lui;
__asm__(".extern D_001D4CE8_0039BAD8_lui, 16");
/* Save screen state 28: when the card is free, shows the warning (state 3) on a card problem,
   otherwise returns to state 1. */
void save_card_state_verify_card(void) {
    SaveCardStatusView *card = memory_card_state_0039BAD8;
    if (card->manager_state != 2) return;
    if (card->job >= 0) return;
    if (card->error != 0 || (card->card_status == 2 && card->f10 != 0)) {
        card->f17C = 0;
        overlay_message_id_0039BAD8_lui = 3;
        overlay_message_flags_0039BAD8 = (overlay_message_flags_0039BAD8 & 0x40) | 1;
    } else {
        memory_card_state_0039BAD8[0].f17C = 1;
        overlay_message_id_0039BAD8_lui = 1;
    }
}
/* localdecomp:end func_0039BAD8 */

typedef struct { u32 b0:5; u32 f5:1; u32 b6:7; u32 f13:1; u32 rest:18; } SaveCardAnswerBits;
extern s32 memory_card_type[];
extern s32 overlay_message_id_0039BB60;
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BB60;
/* localdecomp:start func_0039BB60 */
/* `save_card_state_prompt_begin_unformatted`: sized small-data scalars through $gp, the two stores through lui/%lo (alias with size hint). */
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

/* PAL candidate for `save_card_state_prompt_begin_no_save` (US draft of rac3-uya-decomp func_00396DC8).

   Retail reaches 0x1D4CE8/0x1D4CEC twice each: through $gp in the branch
   delay slots, and with the assembler's lui $at macro for the two stores at
   the end.  One symbol can only have one form, so each address gets two
   names: the sized scalar (`overlay_message_id_g` / `overlay_message_flags_g`) stays in $gp, and
   the per-function alias with the .extern size hint is not small, so the
   assembler expands it to lui $at + sw.  */

/* localdecomp:start func_0039BBB8 */
typedef struct { char pad0[8]; s32 x8; } SaveCardTypeView;
extern SaveCardTypeView memory_card_state_0039BBB8;
extern s32 overlay_message_id_0039BBB8;
extern s32 overlay_message_flags_0039BBB8;
__asm__(".extern D_001D4CE8_0039BBB8, 16");
__asm__(".extern D_001D4CEC_0039BBB8, 16");
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_g;
/* Save screen state 27, warning about a card without a save: either answer (flags 0x2020) goes
   back to the no-save state. */
void save_card_state_prompt_begin_no_save(void) {
    if (memory_card_state_0039BBB8.x8 != 2) { overlay_message_id_g = 4; return; }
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
extern void save_card_clear_answers(void);
__asm__(".extern D_001D4CEC_0039BC10, 16");
__asm__(".extern D_001D4CE8_0039BC10, 16");
/* Save screen state 33, asks before overwriting a slot: 'no' (flag 0x20) returns to the has-save
   state, 'yes' (flag 0x2000) starts the save. */
void save_card_state_prompt_overwrite(void) {
    s32 next_state;
    if (memory_card_type_0039BC10[0] != 2) {
        next_state = 4;
    } else {
        u32 flags = overlay_message_flags_0039BC10;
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

/* `save_card_request_create`: from the US C of func_00396E80 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags.

   PAL candidate.  Retail reaches 0x1D4CEC through $gp for the load but through lui/%lo for
   the store, and reaches 0x1D9FA8 through lui/%lo too: the load keeps a sized (small data)
   declaration; the stores go through `lui $at`, the assembler's expansion of a store to a
   global it does not know to be small (SN's single-pass Ps2EeAs had not seen their sizes
   yet). Those globals are declared sized (gcc leaves the store to the assembler as one macro)
   with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */


/* localdecomp:start func_0039BC70 */
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } SaveCardCreateView;
extern SaveCardCreateView memory_card_state_0039BC70[];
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
extern s32 overlay_message_flags_g;
extern s32 overlay_message_flags_0039BC70;
extern s8 save_card_trouble;
__asm__(".extern D_001D4CEC_0039BC70, 16");
__asm__(".extern D_001D9FA8, 16");
extern s32 save_card_select_slot();
extern void save_card_clear_answers(void);
/* Selects the save slot and, if it is valid, flags a new request (0x10), clears the other
   requests and callbacks and keeps callback as the after-create one. Returns 0 for a bad slot. */
s32 save_card_request_create(s32 slot, s32 callback) {
    s32 ok = save_card_select_slot(slot);
    if (ok) {
        SaveCardCreateView *card = memory_card_state_0039BC70;
        s32 flags = overlay_message_flags_g;
        flags |= 0x10;
        flags &= -5;
        flags &= -3;
        flags &= -0x41;
        overlay_message_flags_0039BC70 = flags;
        D_001D6304_0039BC70 = callback;
        card->f148 = 0;
        card->f10 = 0;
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

typedef struct { u8 pad[0x10]; s32 x10; u8 padA[0x134]; s32 x148; } S_a;
extern void save_card_clear_answers(void);
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039BD08;
extern s32 save_card_request_slot_0039BD08;
extern s32 D_001D62FC_0039BD08;
extern s32 D_001D6300_0039BD08;
extern s32 D_001D6304_0039BD08;
extern s8 save_card_is_load;
extern s32 overlay_message_flags_0039BD08;
extern s8 save_card_trouble;
extern S_a memory_card_state_0039BD08[];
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
    S_a *card = memory_card_state_0039BD08;
    s32 flags;
    save_card_save_start_callback = on_start;
    save_card_save_done_callback_0039BD08 = on_done;
    save_card_request_slot_0039BD08 = slot;
    card->x148 = 0;
    D_001D62FC_0039BD08 = 0;
    D_001D6300_0039BD08 = 0;
    D_001D6304_0039BD08 = 0;
    save_card_trouble_0039BEA8 = 0;
    save_card_is_load = 0;
    save_card_clear_answers();
    flags = overlay_message_flags_0039BD08;
    flags &= ~4;
    card->x10 = 0;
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
/* PAL candidate for `save_card_request_overwrite` (frontbin).

   Retail reaches the flags word at 0x001D4CEC with lui/%lo on both sides:
   the load with the high half in the register it loads into (the assembler's
   expansion, as in `save_card_answer_yes` / `save_card_dismiss_message`), the store with lui $at
   (the .extern size hint keeps the global out of the small data area, so the
   assembler expands the reference, as in `save_card_state_prompt_begin_no_save` / `save_card_request_create`). */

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
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } SaveCardLoadView;
extern SaveCardLoadView memory_card_state_0039BDC0[];
extern s32 D_001D62FC_0039BDC0;
extern s32 D_001D6300_0039BDC0;
extern s32 save_card_request_slot_0039BDC0;
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039BDC0;
extern s32 D_001D6304_0039BDC0;
extern s8 save_card_trouble_g_0039BDC0;
extern s8 save_card_is_load_0039BDC0;
extern s32 overlay_message_flags_r_0039BDC0;
extern s32 overlay_message_flags_w_0039BDC0;
extern void save_card_clear_answers(void);
__asm__(".extern D_001D9FA8_g_0039BDC0, 4");
__asm__(".extern D_001D9FA0_0039BDC0, 16");
__asm__(".extern D_001D4CEC_r_0039BDC0, 16");
__asm__(".extern D_001D4CEC_w_0039BDC0, 16");
/* Requests a load from a slot: stores the two load callbacks, sets the load flag (4) and clears
   the save, message and overwrite flags. */
void save_card_request_load(s32 on_start, s32 slot, s32 on_done) {
    SaveCardLoadView *card = memory_card_state_0039BDC0;
    s32 flags;
    D_001D62FC_0039BDC0 = on_start;
    D_001D6300_0039BDC0 = on_done;
    card->f148 = 0;
    card->f10 = 0;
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
extern s32 overlay_message_flags_g;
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

/* `save_card_request_recheck`: from the US C of func_00397080 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


extern s32 overlay_message_flags[];
extern s32 D_00142578[];
/* localdecomp:start func_0039BE70 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 overlay_message_flags_0039BE70_lui;
__asm__(".extern D_001D4CEC_0039BE70_lui, 16");
extern s32 overlay_message_flags_0039BE70;
extern s32 D_00142578[];
/* Flags a re-check of the card (0x800) and clears the card word at +0x148. */
void save_card_request_recheck(void) {
    s32 flags = overlay_message_flags_0039BE70_lui;
    D_00142578[0] = 0;
    overlay_message_flags_0039BE70 = flags | 0x800;
}
/* localdecomp:end func_0039BE70 */

/* `save_card_answer_yes`: from the US C of func_003970A0 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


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

/* `save_card_take_trouble_flag`: from the US C of func_003970B8 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */

/* Retail reads the byte through lui/%lo and writes it through $gp: the read is a constant
   address (base and destination are the same register), the write a sized (small data) global. */

/* localdecomp:start func_0039BEA8 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern u8 save_card_trouble_g;
/* the load is the assembler's `lui` expansion (one register), see `save_card_request_create` */
extern u8 save_card_trouble_0039BEA8;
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
extern SaveCardJobView memory_card_state;
/* Sets the card's selected slot to v and, if the card is free, orders job 0xD. */
void save_card_read_game(s16 slot) {
    u8 *card = (u8 *)&memory_card_state;
    s32 job = *(s32 *)(card + 0x164);
    *(s16 *)(card + 0x18) = slot;
    *(s32 *)(card + 0x148) = 0;
    if (job < 0) {
        *(s32 *)(card + 0x168) = 0;
        *(s32 *)(card + 0x164) = 0xD;
    }
}
/* localdecomp:end func_0039BEC0 */

/* Candidate for `save_card_write_game` (PAL retail, frontbin).
   The retail reaches the globals at 0x1D4BE0, 0x1D545C and 0x1A9318 with
   adjacent lui/%hi-%lo pairs (the assembler's `la`/`lw` macro form), so each is
   declared with a size hint above the small-data limit, which is what steers
   the compiler to that form; 0x1A9318 stays an array so that the pointer is
   the left operand of the sum, as in retail.  0x1D6308 is reached through $gp
   in the retail (a 2-byte object for the sh, a 4-byte object for the index),
   so it keeps a small size.  The retail rebuilds the 0x1D4BE0 and 0x1D545C
   addresses at every use, so each use gets its own alias. */

/* localdecomp:start func_0039BEF0 */
__asm__(".extern D_001D6308, 2");
__asm__(".extern D_001D6308_0039BD08, 4");
__asm__(".extern D_001D545C_0039BEF0b, 16");
__asm__(".extern D_001D545C_0039BEF0c, 16");
__asm__(".extern D_001D4BE0_0039BEF0b, 16");
__asm__(".extern D_001D4BE0_0039BEF0c, 16");
__asm__(".extern D_001A9318_0039BEF0b, 16");
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x148 - 0x1A]; s32 f148; u8 p14C[0x18]; s32 f164; s32 f168; u8 p16C[8]; s32 f174; } SaveCardWriteView;
extern SaveCardWriteView memory_card_state_0039BEF0[];
extern u16 save_card_request_slot;
extern s32 save_card_request_slot_0039BD08;
extern s32 level_current_0039BEF0b;
extern s32 level_current_0039BEF0c;
extern s32 rtc_clock_now_0039BEF0b;
extern s32 rtc_clock_now_0039BEF0c;
extern u8 save_level_map_masks[];
extern void boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void map_mask_store();
extern void save_data_build();
/* Writes the current level's map data and then the whole game state into buffer and orders job
   0x13 for the chosen slot. level is stored for the slot; -1 means the current level. */
void save_card_write_game(s32 buffer, s32 level) {
    SaveCardWriteView *card = memory_card_state_0039BEF0;
    boot_sce_cd_read_clock(&rtc_clock_now_0039BEF0b);
    sce_scf_get_local_time_from_rtc(&rtc_clock_now_0039BEF0c);
    map_mask_store(save_level_map_masks + (level_current_0039BEF0b << 11));
    save_data_build(buffer);
    card->f174 = buffer;
    card->h18 = save_card_request_slot;
    card->f148 = 0;
    if (level == -1) {
        *(s32 *)((u8 *)card + save_card_request_slot_0039BD08 * 0x1C + 0x30) = level_current_0039BEF0c;
    } else {
        *(s32 *)((u8 *)card + save_card_request_slot_0039BD08 * 0x1C + 0x30) = level;
    }
    if (memory_card_state_0039BEF0->f164 < 0) {
        memory_card_state_0039BEF0->f168 = 0;
        memory_card_state_0039BEF0->f164 = 0x13;
    }
}
/* localdecomp:end func_0039BEF0 */

/* PAL candidate for `save_card_answer_no`.
   Retail reads the flags word with a compiler lui/lw pair whose high half
   lands in the same register as the loaded value (the assembler's expansion,
   through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did)), and writes the word back through $gp (a sized scalar). */

/* localdecomp:start func_0039BFD8 */
extern s32 overlay_message_flags_0039BFD8;
__asm__(".extern D_001D4CEC_0039BFD8, 16");
extern s32 overlay_message_flags_g;
/* Answers 'no' to the current save screen prompt (flag 0x20). */
void save_card_answer_no(void) {
    overlay_message_flags_g = overlay_message_flags_0039BFD8 | 0x20;
}
/* localdecomp:end func_0039BFD8 */

/* localdecomp:start func_0039BFF0 */
extern s32 overlay_message_flags_0039BFF0;
__asm__(".extern D_001D4CEC_0039BFF0, 16");
/* `save_card_clear_requests`: clears five bits of the flag word at 0x001D4CEC.
   The word is read with lui/lw (the assembler's expansion, through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did))
   and written back through the global (gp-relative). */

typedef union { s32 i; SaveCardFlagBits b; } SaveCardFlagWord;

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
/* PAL candidate for `save_card_clear_answers`.
 *
 * Retail reads the flags word with lui/lw (the assembler's expansion, through
 * an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did)) and writes it
 * through $gp (the sized global `overlay_message_flags_g`), so the read and the write use
 * different address forms. The two cleared bits are 5 and 13 (0x20, 0x2000).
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

/* `save_card_message_active`: from the US C of func_00397258 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags.

   PAL fix: with the file's flags (split addresses) an extern symbol makes the compiler emit
   `lui $v1, %hi(D)` + `lw $v0, %lo(D)($v1)`, but retail has the high part in the destination
   register (`lui $v0, %hi(D)` + `lw $v0, %lo(D)($v0)`): the assembler's expansion, through
   an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did). */

/* localdecomp:start func_0039C048 */
extern s32 overlay_message_flags_0039C048;
__asm__(".extern D_001D4CEC_0039C048, 16");
extern s32 overlay_message_flags[];

/* Returns 1 while a save screen message is up (flag 0x40). */
s32 save_card_message_active(void) {
    return (overlay_message_flags_0039C048 >> 6) & 1;
}
/* localdecomp:end func_0039C048 */

/* `save_card_dismiss_message` (PAL frontbin) - matched with this file's own flags.
 *
 * US draft: rac3-uya-decomp func_00397270, commit 13cf5c5:
 *     D_001D4CEC_f.b6 = 0;
 * The US matched it with `-mno-split-addresses` `@ps2as`; here the file's flags
 * (split addresses, default ee-as) must do it, so the C changed, not the flags.
 *
 * Retail:
 *     lui   $v0, 0x1d
 *     lw    $v0, 0x4cec($v0)      <- read the word at 0x001D4CEC
 *     addiu $v1, $zero, -0x41     <- ~0x40
 *     and   $v0, $v0, $v1
 *     jr    $ra
 *     sw    $v0, -0x7bc4($gp)      <- write it back (same word, $gp relative)
 *
 * The read goes through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did);
 * the write is a plain sized global, so it goes through $gp. One word, two
 * address forms.
 */

extern s32 overlay_message_flags_g;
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
extern void func_0011BB58(char *, void *, s32);
/* Builds the memory card file names from the disc's boot line: keeps the executable path and
   derives a product code from its serial, with the region letter chosen from the serial (E, P or
   K), then copies it into each name. */
void save_card_build_names(u8 *boot_line) {
    s32 i;
    u8 region;

    func_0011BB58(save_card_exe_path, boot_line + 8, 0x15);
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
    func_0011BB58(save_card_dir_pattern, save_card_dir_name, 0xD);
    func_0011BB58(save_card_icon_sys_path, save_card_dir_name, 0xD);
    func_0011BB58(save_card_icon_path, save_card_dir_name, 0xD);
    func_0011BB58(save_card_padding_path, save_card_dir_name, 0xD);
    func_0011BB58(save_card_padding_path + 0x14, save_card_dir_name, 0xD);
    func_0011BB58(save_card_net_path, save_card_dir_name, 0xD);
    func_0011BB58(save_card_slot_path_format, save_card_dir_name, 0xD);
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
void save_data_restore(u8 *data) {
    s32 global_size, level_size, stored_size, level;
    u8 *next;
    global_size = savegame_block_size(save_global_section_table);
    level_size = savegame_block_size(save_level_section_table);
    stored_size = *(s32 *)data;
    if (stored_size == global_size) {
        if (*(s32 *)(data + 4) == level_size) {
            data += 8;
            next = data + stored_size;
            save_block_unpack(data, next, 0, save_global_section_table);
            data = next;
            for (level = 0; level < 0x25; level++) {
                save_block_unpack(data, data + level_size, level, save_level_section_table);
                data += level_size;
            }
            hero_gear_invalidate();
        }
    }
}
/* localdecomp:end func_0039C220 */

/* localdecomp:start func_0039C300 */
typedef struct { u8 pad[0x64C]; s32 f64C; u8 p650[0x10]; s32 f660; s32 f664; } DefaultSaveDiscToc;
typedef struct { u8 pad[0x18]; s16 f18; u8 p1A[0x162]; s32 f17C; } SaveCardResetView;
typedef struct { u8 pad[0x18]; s32 f18; u8 p1C[0x14]; s32 f30; } S_16C580_00397380;
extern DefaultSaveDiscToc disc_toc;
extern SaveCardResetView memory_card_state_0039C300;
extern S_16C580_00397380 D_16C580_0039C300;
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
/* Resets the game to a fresh state: reads the default save image from disc and restores it while
   keeping the 0xBC bytes at `game_settings`, then sets the level to 1 and clears the card flags and
   selections. */
void game_reset_to_new(void) {
    u8 kept[0xBC];
    u8 *image;
    u8 *save_data;
    temp_buffer_get(disc_toc.f664 << 11, &image);
    disc_read_update(1);
    disc_read(image, disc_toc.f660 + disc_toc.f64C, disc_toc.f664);
    save_data = image + *(s32 *)(image + 0x10);
    copy_memory_aligned(kept, game_settings, 0xBC);
    save_data_restore(save_data);
    copy_memory_aligned(game_settings, kept, 0xBC);
    level_current_0039C300 = 1;
    if (memory_card_state_0039C300.f17C != 0) memory_card_state_0039C300.f17C = 0;
    if (memory_card_state_0039C300.f18 >= 0) memory_card_state_0039C300.f18 = -1;
    overlay_message_flags_0039C300 &= ~0x200;
    D_001D4B60_0039C300 = -1;
    wrench_current_look = -1;
    clank_texture_state = -1;
    D_16C580_0039C300.f30 = -1;
    D_16C580_0039C300.f18 = -1;
}
/* localdecomp:end func_0039C300 */
