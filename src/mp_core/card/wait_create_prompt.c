#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_wait_create_prompt */
extern s32 mp_first_card_type[];
extern s32 mp_card_dialog_state_00288228;
extern s32 mp_card_dialog_flags_00288228;
/* mp_wait_create_prompt: Check that the card remains present. Advance to state 15 for save or
   probe requests. */
void mp_wait_create_prompt(void) {
    if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state_00288228 = 4;
        return;
    }
    if (mp_card_dialog_flags_00288228 & 0x12) mp_card_dialog_state_00288228 = 15;
}
/* localdecomp:end mp_wait_create_prompt */

/* localdecomp:start mp_handle_create_choice */
extern s32 mp_first_card_type[];
extern s32 mp_card_dialog_flags_00288268;
extern s32 mp_card_dialog_state_00288268;
extern u8 mp_front_end_card_prompts;
/* mp_handle_create_choice: Consume cancellation or advance to save creation on confirmation.
   Startup uses a separate cancellation state. */
void mp_handle_create_choice(void) {
    s32 flags;
    if (mp_first_card_type[0] != 2) { mp_card_dialog_state_00288268 = 4; return; }
    flags = mp_card_dialog_flags_00288268;
    if (flags & 0x20) {
        mp_card_dialog_flags_00288268 = flags ^ 0x20;
        if (mp_front_end_card_prompts != 0) { mp_card_dialog_state_00288268 = 0x1B; } else { mp_card_dialog_state_00288268 = 0xE; }
        return;
    }
    if (flags & 0x2000) { mp_card_dialog_state_00288268 = 0x10; }
}
/* localdecomp:end mp_handle_create_choice */

/* localdecomp:start mp_request_save_creation */
typedef struct { u8 pad[0x15C]; s32 state; s32 step; s32 request; s32 requestCard; s32 error; } CreationRequest;
extern CreationRequest mp_memcard_block_002882D8[];
extern s32 mp_card_dialog_flags_002882D8;
extern s32 mp_card_dialog_state_002882D8;
/* mp_request_save_creation: Queue command 9 on card zero when idle, clear the save and probe
   bits and wait in state 17. */
void mp_request_save_creation(void) {
    CreationRequest *card = mp_memcard_block_002882D8;
    if (card->state == 2 && card->request < 0) {
        card->request = 9;
        mp_card_dialog_flags_002882D8 &= ~2;
        mp_card_dialog_flags_002882D8 &= ~0x10;
        card->requestCard = 0;
        mp_card_dialog_state_002882D8 = 0x11;
    }
}
/* localdecomp:end mp_request_save_creation */

/* localdecomp:start mp_finish_save_creation */
typedef struct { u8 pad[0x18]; s16 selectedSlot; u8 padA[0x12E]; s32 cardIndex; u8 padB[0x10]; s32 state; u8 pad2[4]; s32 request; u8 pad3[4]; s32 error; } CreationResult;
extern CreationResult mp_memcard_block_00288338;
extern s32 mp_card_dialog_flags_00288338;
extern s32 mp_card_dialog_state_00288338;
/* mp_finish_save_creation: Wait for the card worker. Latch the creation error or select the
   first card and slot on success. */
void mp_finish_save_creation(void) {
    CreationResult *card = &mp_memcard_block_00288338;
    if (card->state == 2 && card->request < 0) {
        if (card->error != 0) {
            mp_card_dialog_state_00288338 = 0x14;
            mp_card_dialog_flags_00288338 |= 0x40;
        } else {
            card->cardIndex = 0;
            card->selectedSlot = 0;
            mp_card_dialog_state_00288338 = 0x1F;
        }
    }
}
/* localdecomp:end mp_finish_save_creation */

/* localdecomp:start mp_choose_save_slot */
__asm__(".extern mp_requested_save_slot, 2");
__asm__(".extern mp_card_save_selection_callback_002883A0, 4");
typedef struct { u8 pad[0x18]; u16 selectedSlot; u8 pad2[0x15C - 0x1A]; s32 state; s32 pad4; s32 request; } SaveSelection;
extern SaveSelection mp_memcard_block_002883A0[];
extern void (*mp_card_save_selection_callback_002883A0)(void);
extern u16 mp_requested_save_slot;
extern s32 mp_card_dialog_state_002883A0;
extern s32 mp_card_dialog_flags_002883A0;
extern void mp_clear_card_response(void);
/* mp_choose_save_slot: Request confirmation for an occupied slot. Otherwise run the pending
   save callback and record the requested slot. */
void mp_choose_save_slot(void) {
    SaveSelection *card = mp_memcard_block_002883A0;
    if (card->state == 2 && card->request < 0) {
        if (*(s32 *)((u8 *)card + *(s32 *)&mp_requested_save_slot * 0x1C + 0x30) == -1 || (mp_card_dialog_flags_002883A0 & 0x6000) != 0) {
            mp_clear_card_response();
            mp_card_dialog_flags_002883A0 &= ~0x4000;
            if (mp_card_save_selection_callback_002883A0) {
                mp_card_save_selection_callback_002883A0();
                mp_card_save_selection_callback_002883A0 = 0;
            }
            card->selectedSlot = mp_requested_save_slot;
            mp_card_dialog_state_002883A0 = 0x19;
        } else {
            mp_card_dialog_state_002883A0 = 0x21;
        }
    }
}
/* localdecomp:end mp_choose_save_slot */

/* localdecomp:start mp_choose_load_slot */
__asm__(".extern mp_requested_save_slot, 2");
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern mp_card_load_selection_callback, 4");
__asm__(".extern mp_requested_save_slot, 2");
typedef struct { u8 pad[0x18]; u16 selectedSlot; u8 pad2[0x148 - 0x1A]; s32 cardIndex; u8 pad3[0x10]; s32 state; s32 pad4; s32 request; } LoadSelection;
extern LoadSelection mp_memcard_block_00288460[];
extern void (*mp_card_load_selection_callback)(void);
extern u16 mp_requested_save_slot;
extern s32 mp_card_dialog_state_00288460;
/* mp_choose_load_slot: When idle, invoke the pending load callback and select the requested
   slot on the first card. */
void mp_choose_load_slot(void) {
    LoadSelection *card = mp_memcard_block_00288460;
    if (card->state == 2 && card->request < 0) {
        if (mp_card_load_selection_callback) {
            mp_card_load_selection_callback();
            mp_card_load_selection_callback = 0;
        }
        card->selectedSlot = mp_requested_save_slot;
        card->cardIndex = 0;
        mp_card_dialog_state_00288460 = 0x17;
    }
}
/* localdecomp:end mp_choose_load_slot */
