#include "common.h"
#include "structs/mp_card_dialog.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_reset_card_dialog_request */
extern CardRequest mp_memcard_block;
extern s32 mp_card_dialog_state_00287D78;

/* mp_reset_card_dialog_request: Clear the queued command and target card, then enter the format
   check in state 6. */
void mp_reset_card_dialog_request(void) {
    CardRequest *card = &mp_memcard_block;
    card->request = -1;
    mp_card_dialog_state_00287D78 = 6;
    card->requestCard = -1;
}
/* localdecomp:end mp_reset_card_dialog_request */

/* localdecomp:start mp_retry_card_dialog_request */
extern CardRequest mp_memcard_block;
extern s32 mp_card_dialog_state_00287DA0;
/* mp_retry_card_dialog_request: Reenter the state 6 format check with both request fields reset
   to -1. */
void mp_retry_card_dialog_request(void) {
    CardRequest *card = &mp_memcard_block;
    card->request = -1;
    mp_card_dialog_state_00287DA0 = 6;
    card->requestCard = -1;
}
/* localdecomp:end mp_retry_card_dialog_request */

/* localdecomp:start mp_check_card_format */
extern s32 mp_memcard_block_00287DC8[];
extern s32 mp_card_dialog_state_00287DC8;
extern s32 mp_card_dialog_flags_00287DC8;
/* mp_check_card_format: Clear cancellation and inspect a type 2 card. Route unformatted cards
   to state 7 and formatted cards to state 11. */
void mp_check_card_format(void) {
    s32 *card = mp_memcard_block_00287DC8;
    mp_card_dialog_flags_00287DC8 &= ~0x20;
    if (card[2] == 2) {
        if (card[5] == 0) {
            mp_card_dialog_state_00287DC8 = 7;
            return;
        }
        if (card[4]) {
            card[4] = 0;
            mp_card_dialog_state_00287DC8 = 0xB;
            return;
        }
        mp_card_dialog_state_00287DC8 = 0xB;
    }
}
/* localdecomp:end mp_check_card_format */

/* localdecomp:start mp_wait_format_prompt */
typedef struct { u32 active:1, saveRequested:1, loadRequested:1, formatConfirmed:1, probeRequested:1, cancel:1, messageActive:1, showSaveError:1, showLoadError:1, transition:1, reserved10:1, rescan:1, restoreSlot:1, confirm:1, overwrite:1, rest:17; } DialogFlags;
extern DialogFlags mp_card_dialog_flags_00287E30;
extern s32 mp_first_card_type[];
extern u8 mp_card_return_on_cancel;
extern s32 mp_card_dialog_state_00287E30;
/* mp_wait_format_prompt: Wait for a prompt request before entering state 8. Return to card
   detection if the card is removed. */
void mp_wait_format_prompt(void) {
    if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state_00287E30 = 4;
        return;
    }
    if (mp_card_return_on_cancel != 0 || (*(s32 *)&mp_card_dialog_flags_00287E30 & 0x12)) mp_card_dialog_state_00287E30 = 8;
}
/* localdecomp:end mp_wait_format_prompt */

/* localdecomp:start mp_handle_format_choice */
extern s32 mp_memcard_block_00287E80[];
extern s32 mp_card_dialog_state_00287E80;
extern s32 mp_card_dialog_flags_00287E80;
extern u8 mp_front_end_card_prompts;
extern void mp_clear_card_response(void);
/* mp_handle_format_choice: Consume cancellation or format confirmation. On confirmation advance
   to the handler that queues formatting. */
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
/* localdecomp:end mp_handle_format_choice */

/* localdecomp:start mp_request_card_format */
extern CardRequest mp_memcard_block;
extern s32 mp_card_dialog_state_00287F10;
/* mp_request_card_format: Clear the card result and post command 3 for card zero when free.
   Move to the format wait state. */
void mp_request_card_format(void) {
    CardRequest *card = &mp_memcard_block;
    card->result = 0;
    if (card->request < 0) {
        card->requestCard = 0;
        card->request = 3;
    }
    mp_card_dialog_state_00287F10 = 10;
}
/* localdecomp:end mp_request_card_format */

/* localdecomp:start mp_poll_card_format */
typedef struct { u8 pad[0x15C]; s32 state; s32 step; s32 request; s32 requestCard; s32 error; } FormatStatus;
extern FormatStatus mp_memcard_block_00287F40[];
extern s32 mp_card_dialog_flags_00287F40;
extern s32 mp_card_dialog_state_00287F40;
/* mp_poll_card_format: Wait until the card worker is idle. Continue to save creation on success
   or latch the error dialog. */
void mp_poll_card_format(void) {
    FormatStatus *card = mp_memcard_block_00287F40;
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
extern int mp_card_dialog_state_00287FA0;

/* mp_wait_card_scan_request: Advance to the directory scan for a save, load or refresh request
   on a type 2 card. */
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
/* mp_start_card_scan: Post directory command 7 to the idle card worker and clear the refresh
   bit. */
void mp_start_card_scan(void) {
    s32 *card = mp_memcard_block_00287FE0;
    if (card[0x15C/4] == 2 && card[0x164/4] < 0) {
        card[0x164/4] = 7;
        card[4] = 0;
card[0x168/4] = 0;
        mp_card_dialog_state_00287FE0 = 0xD;
        mp_card_dialog_flags_00287FE0.bits.rescan = 0;
    }
}
/* localdecomp:end mp_start_card_scan */

/* localdecomp:start mp_poll_card_scan */
typedef struct { u8 p0[8]; s32 type; s32 freeClusters; u8 p10[8]; s16 fileStatus; u8 p1A[6]; s32 reclaimable; u8 p24[0x15C - 0x24]; s32 state; u8 p160[4]; s32 request; u8 p168[4]; s32 error; } ScanResult;
extern ScanResult mp_memcard_block_00288038[];
extern s32 mp_card_dialog_state_00288038;
/* mp_poll_card_scan: Wait for directory results. Choose card detection, save creation, slot
   selection or the low-space warning. */
void mp_poll_card_scan(void) {
    ScanResult *card = mp_memcard_block_00288038;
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
    if (card->fileStatus == -2) {
        /* A replacement save can reuse the old directory's clusters toward the 600 required. */
        if (card->freeClusters + card->reclaimable < 0x258) {
            mp_card_dialog_state_00288038 = 0x15;
            return;
        }
        mp_card_dialog_state_00288038 = 0xE;
        return;
    }
    if (card->fileStatus >= -1) {
        mp_card_dialog_state_00288038 = 0x12;
    }
}
/* localdecomp:end mp_poll_card_scan */

/* localdecomp:start mp_start_card_rescan */
typedef struct { u8 pad0[0x10]; s32 result; u8 pad[0x15C-0x14]; s32 state; s32 step; s32 request; s32 requestCard; s32 error; } ScanRequest;
extern ScanRequest mp_memcard_block_002880D0[];
extern s32 mp_card_dialog_flags_002880D0;
extern s32 mp_card_dialog_state_002880D0;
/* mp_start_card_rescan: Post directory command 7 for card zero and select state 32 to check its
   result. */
void mp_start_card_rescan(void) {
    ScanRequest *card = mp_memcard_block_002880D0;
    if (card->state == 2 && card->request < 0) {
        card->request = 7;
        card->result = 0;
        card->requestCard = 0;
        mp_card_dialog_flags_002880D0 &= ~0x800;
        mp_card_dialog_state_002880D0 = 0x20;
    }
}
/* localdecomp:end mp_start_card_rescan */
