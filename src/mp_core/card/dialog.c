#include "common.h"
#include "version.h"
#include "structs/mp_card_dialog.h"
#include "structs/mp_core_records.h"
#include "structs/globals_save.h"
#include "structs/frontbin_records.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_reset_card_dialog_request */
extern struct MpMemcardBlock mp_memcard_block;
extern s32 mp_card_dialog_state_00287D78;

/* Clear the queued command and target card, then enter the format check in state 6. */
void mp_reset_card_dialog_request(void) {
    struct MpMemcardBlock *card = &mp_memcard_block;
    card->request = -1;
    mp_card_dialog_state_00287D78 = 6;
    card->request_card = -1;
}
/* localdecomp:end mp_reset_card_dialog_request */

/* localdecomp:start mp_retry_card_dialog_request */
extern s32 mp_card_dialog_state_00287DA0;
/* Reenter the state 6 format check with both request fields reset to -1. */
void mp_retry_card_dialog_request(void) {
    struct MpMemcardBlock *card = &mp_memcard_block;
    card->request = -1;
    mp_card_dialog_state_00287DA0 = 6;
    card->request_card = -1;
}
/* localdecomp:end mp_retry_card_dialog_request */

/* localdecomp:start mp_check_card_format */
#ifdef VERSION_ASIA
extern s32 save_card_settle_frames;
__asm__(".extern save_card_settle_frames, 4");
extern s32 overlay_message_id_00287DC8;
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_g;
extern volatile s32 overlay_message_flags_00287DC8;
__asm__(".extern overlay_message_flags_00287DC8, 16");
__asm__(".extern overlay_message_id_00287DC8, 16");

void mp_check_card_format(void) {
    extern s32 save_card_settle_frames;
    extern struct MemoryCardState memory_card_state_check[];
    struct MemoryCardState *card;
    struct MemoryCardState *state;
    s32 none; s32 zero;
    overlay_message_flags_g = overlay_message_flags_00287DC8 & ~0x20;
    card = memory_card_state_check;
    none = 0;
    if (card->type != 2) return;
    if (card->unk_10 != 0 && card->held == 0) {
        card->unk_10 = 0;
        overlay_message_id_00287DC8 = 7;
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
    if (save_card_settle_frames > zero) overlay_message_id_00287DC8 = 0xB;
}
#else
extern s32 mp_memcard_block_00287DC8[];
extern s32 mp_card_dialog_state_00287DC8;
extern s32 mp_card_dialog_flags_00287DC8;
/*
 * Clear cancellation and inspect a type 2 card. Route unformatted cards to state 7 and formatted
 * cards to state 11.
 */
void mp_check_card_format(void) {
    struct MpMemcardBlock2 *card = mp_memcard_block_00287DC8;
    mp_card_dialog_flags_00287DC8 &= ~0x20;
    if (card->unk_08 == 2) {
        if (card->unk_14 == 0) {
            mp_card_dialog_state_00287DC8 = 7;
            return;
        }
        if (card->unk_10) {
            card->unk_10 = 0;
            mp_card_dialog_state_00287DC8 = 0xB;
            return;
        }
        mp_card_dialog_state_00287DC8 = 0xB;
    }
}
#endif
/* localdecomp:end mp_check_card_format */

/* localdecomp:start mp_wait_format_prompt */
#ifdef VERSION_ASIA
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_00287E30;
extern s32 overlay_message_id_00287E30;
__asm__(".extern overlay_message_flags_00287E30, 16");
__asm__(".extern overlay_message_id_00287E30, 16");
extern s32 memory_card_type[];
extern u8 D_001D5BDD;
void mp_wait_format_prompt(void) {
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
    if (D_001D5BDD != 0 || (overlay_message_flags_00287E30 & 0x12)) overlay_message_id_00287E30 = 8;
}
#else
typedef struct { u32 active:1, saveRequested:1, loadRequested:1, formatConfirmed:1, probeRequested:1, cancel:1, messageActive:1, showSaveError:1, showLoadError:1, transition:1, reserved10:1, rescan:1, restoreSlot:1, confirm:1, overwrite:1, rest:17; } DialogFlags;
extern DialogFlags mp_card_dialog_flags_00287E30;
extern s32 mp_first_card_type[];
extern u8 mp_card_return_on_cancel;
extern s32 mp_card_dialog_state_00287E30;
/*
 * Wait for a prompt request before entering state 8. Return to card detection if the card is
 * removed.
 */
void mp_wait_format_prompt(void) {
    if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state_00287E30 = 4;
        return;
    }
    if (mp_card_return_on_cancel != 0 || (*(s32 *)&mp_card_dialog_flags_00287E30 & 0x12)) mp_card_dialog_state_00287E30 = 8;
}
#endif
/* localdecomp:end mp_wait_format_prompt */

/* localdecomp:start mp_handle_format_choice */
#ifdef VERSION_ASIA
extern s32 overlay_message_flags_00287E80;
extern u8 front_end_active_00287E80;
extern s32 overlay_message_id_00287E80_lui;
__asm__(".extern overlay_message_flags_00287E80, 16");
__asm__(".extern front_end_active_00287E80, 16");
__asm__(".extern overlay_message_id_00287E80_lui, 16");
extern s32 memory_card_state_00287E80[];
extern s32 overlay_message_id_00287E80;
extern void mp_clear_card_response(void);
void mp_handle_format_choice(void) {
    s32 flags;
    if (memory_card_state_00287E80[2] != 2) {
        overlay_message_id_00287E80 = 4;
        return;
    }
    if (memory_card_state_00287E80[4] != 0) {
        overlay_message_id_00287E80 = 5;
        return;
    }
    flags = overlay_message_flags_00287E80;
    if (flags & 0x20) {
        mp_clear_card_response();
        if (front_end_active_00287E80) overlay_message_id_00287E80 = 0x1A;
        else overlay_message_id_00287E80 = 7;
    } else if (flags & 8) {
        overlay_message_flags_00287E80 = flags ^ 8;
        overlay_message_id_00287E80_lui = 9;
    }
}
#else
extern s32 mp_memcard_block_00287E80[];
extern s32 mp_card_dialog_state_00287E80;
extern s32 mp_card_dialog_flags_00287E80;
extern u8 mp_front_end_card_prompts;
extern void mp_clear_card_response(void);
/*
 * Consume cancellation or format confirmation. On confirmation advance to the handler that queues
 * formatting.
 */
void mp_handle_format_choice(void) {
    s32 flags;
    if (mp_memcard_block_00287E80[2] != 2) {
        mp_card_dialog_state_00287E80 = 4;
        return;
    }
    flags = mp_card_dialog_flags_00287E80;
    if (flags & 0x20) {
        mp_clear_card_response();
        if (mp_front_end_card_prompts) mp_card_dialog_state_00287E80 = 0x1A;
        else mp_card_dialog_state_00287E80 = 7;
    } else if (flags & 8) {
        mp_card_dialog_flags_00287E80 = flags ^ 8;
        mp_card_dialog_state_00287E80 = 9;
    }
}
#endif
/* localdecomp:end mp_handle_format_choice */

/* localdecomp:start mp_request_card_format */
extern s32 mp_card_dialog_state_00287F10;
/*
 * Clear the card result and post command 3 for card zero when free. Move to the format wait state.
 */
void mp_request_card_format(void) {
    struct MpMemcardBlock *card = &mp_memcard_block;
    card->result = 0;
    if (card->request < 0) {
        card->request_card = 0;
        card->request = 3;
    }
    mp_card_dialog_state_00287F10 = 10;
}
/* localdecomp:end mp_request_card_format */

/* localdecomp:start mp_poll_card_format */
extern struct MpMemcardBlock mp_memcard_block_00287F40[];
extern s32 mp_card_dialog_flags_00287F40;
extern s32 mp_card_dialog_state_00287F40;
/*
 * Wait until the card worker is idle. Continue to save creation on success or latch the error
 * dialog.
 */
void mp_poll_card_format(void) {
    struct MpMemcardBlock *card = mp_memcard_block_00287F40;
    if (card->state == 2 && card->request < 0) {
        if (card->error) {
            mp_card_dialog_state_00287F40 = 0x13;
            mp_card_dialog_flags_00287F40 |= 0x40;
        } else {
            mp_card_dialog_state_00287F40 = 0x10;
        }
    }
}
/* localdecomp:end mp_poll_card_format */

/* localdecomp:start mp_wait_card_scan_request */
extern int mp_first_card_type[];
extern int mp_card_dialog_state_00287FA0;
extern int mp_card_dialog_flags;

/* Advance to the directory scan for a save, load or refresh request on a type 2 card. */
void mp_wait_card_scan_request(void)
{
    if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state_00287FA0 = 4;
        return;
    }
    if (mp_card_dialog_flags & 0x806)
        mp_card_dialog_state_00287FA0 = 12;
}
/* localdecomp:end mp_wait_card_scan_request */

/* localdecomp:start mp_start_card_scan */
typedef struct { u32 lowFlags:11; u32 rescan:1; u32 rest:20; } ScanFlags;
extern s32 mp_memcard_block_00287FE0[];
extern s32 mp_card_dialog_state_00287FE0;
extern union { s32 word; ScanFlags bits; } mp_card_dialog_flags_00287FE0;
/* Post directory command 7 to the idle card worker and clear the refresh bit. */
void mp_start_card_scan(void) {
    struct MpMemcardBlock2 *card = mp_memcard_block_00287FE0;
    if (card->unk_15C == 2 && card->unk_164 < 0) {
        card->unk_164 = 7;
        card->unk_10 = 0;
card->unk_168 = 0;
        mp_card_dialog_state_00287FE0 = 0xD;
        mp_card_dialog_flags_00287FE0.bits.rescan = 0;
    }
}
/* localdecomp:end mp_start_card_scan */

/* localdecomp:start mp_poll_card_scan */
#ifdef VERSION_ASIA
extern void mp_card_dialog_flags_clear(void);
extern s32 overlay_message_id_00288038_lui;
__asm__(".extern overlay_message_id_00288038_lui, 16");
extern struct MemoryCardState memory_card_state_00288038[];
extern s32 overlay_message_id_00288038;
void mp_poll_card_scan(void) {
    struct MemoryCardState *card = memory_card_state_00288038;
    if (card->state != 2) return;
    if (card->timer >= 0) return;
    {
        if (card->message != 0) {
            mp_card_dialog_flags_clear();
            overlay_message_id_00288038_lui = 4;
        } else if (card->type != 2) {
            overlay_message_id_00288038_lui = 4;
        } else if (card->save_slot == -2) {
            if (card->unk_0C + card->unk_20 >= 0x258) overlay_message_id_00288038_lui = 0xE;
            else overlay_message_id_00288038_lui = 0x15;
        } else if (card->save_slot >= -1) {
            overlay_message_id_00288038_lui = 0x12;
        }
    }
}
#else
extern struct MpMemcardBlock mp_memcard_block_00288038[];
extern s32 mp_card_dialog_state_00288038;
/*
 * Wait for directory results. Choose card detection, save creation, slot selection or the
 * low-space warning.
 */
void mp_poll_card_scan(void) {
    struct MpMemcardBlock *card = mp_memcard_block_00288038;
    if (card->state != 2) return;
    if (card->request >= 0) return;
    if (card->error != 0) {
        mp_card_dialog_state_00288038 = 0xE;
        return;
    }
    if (card->type != 2) {
        mp_card_dialog_state_00288038 = 4;
        return;
    }
    if (card->file_status == -2) {
        /* A replacement save can reuse the old directory's clusters toward the 600 required. */
        if (card->free_clusters + card->reclaimable < 0x258) {
            mp_card_dialog_state_00288038 = 0x15;
            return;
        }
        mp_card_dialog_state_00288038 = 0xE;
        return;
    }
    if (card->file_status >= -1) {
        mp_card_dialog_state_00288038 = 0x12;
    }
}
#endif
/* localdecomp:end mp_poll_card_scan */

/* localdecomp:start mp_start_card_rescan */
extern struct MpMemcardBlock mp_memcard_block_002880D0[];
extern s32 mp_card_dialog_flags_002880D0;
extern s32 mp_card_dialog_state_002880D0;
/* Post directory command 7 for card zero and select state 32 to check its result. */
void mp_start_card_rescan(void) {
    struct MpMemcardBlock *card = mp_memcard_block_002880D0;
    if (card->state == 2 && card->request < 0) {
        card->request = 7;
        card->result = 0;
        card->request_card = 0;
        mp_card_dialog_flags_002880D0 &= ~0x800;
        mp_card_dialog_state_002880D0 = 0x20;
    }
}
/* localdecomp:end mp_start_card_rescan */
