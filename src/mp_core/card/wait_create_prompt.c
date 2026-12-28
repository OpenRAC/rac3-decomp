#include "common.h"
#include "version.h"
#include "structs/globals_save.h"
#include "structs/frontbin_records.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_wait_create_prompt */
#ifdef VERSION_ASIA
extern s32 overlay_message_id_g;
extern s32 overlay_message_flags_g;
extern s32 overlay_message_id_00288228;
__asm__(".extern overlay_message_id_00288228, 16");
void mp_wait_create_prompt(void) {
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
    if (overlay_message_flags_g & 0x12) overlay_message_id_00288228 = 15;
}
#else
extern s32 mp_first_card_type[];
extern s32 mp_card_dialog_state_00288228;
extern s32 mp_card_dialog_flags_00288228;
/* Check that the card remains present. Advance to state 15 for save or probe requests. */
void mp_wait_create_prompt(void) {
    if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state_00288228 = 4;
        return;
    }
    if (mp_card_dialog_flags_00288228 & 0x12) mp_card_dialog_state_00288228 = 15;
}
#endif
/* localdecomp:end mp_wait_create_prompt */

/* localdecomp:start mp_handle_create_choice */
extern s32 mp_card_dialog_flags_00288268;
extern s32 mp_card_dialog_state_00288268;
extern u8 mp_front_end_card_prompts;
/*
 * Consume cancellation or advance to save creation on confirmation. Startup uses a separate
 * cancellation state.
 */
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
extern struct MpMemcardBlock mp_memcard_block_002882D8[];
extern s32 mp_card_dialog_flags_002882D8;
extern s32 mp_card_dialog_state_002882D8;
/* Queue command 9 on card zero when idle, clear the save and probe bits and wait in state 17. */
void mp_request_save_creation(void) {
    struct MpMemcardBlock *card = mp_memcard_block_002882D8;
    if (card->state == 2 && card->request < 0) {
        card->request = 9;
        mp_card_dialog_flags_002882D8 &= ~2;
        mp_card_dialog_flags_002882D8 &= ~0x10;
        card->request_card = 0;
        mp_card_dialog_state_002882D8 = 0x11;
    }
}
/* localdecomp:end mp_request_save_creation */

/* localdecomp:start mp_finish_save_creation */
#ifdef VERSION_ASIA
extern struct MemoryCardState memory_card_state_00288338;
extern s32 overlay_message_flags_00288338;
extern s32 overlay_message_flags_00288338_lui;
extern s32 overlay_message_id_00288338_lui;
__asm__(".extern overlay_message_flags_00288338_lui, 16");
__asm__(".extern overlay_message_id_00288338_lui, 16");
extern void (*D_001D6304)(void);
__asm__(".extern D_001D6304, 4");
extern s32 save_card_slot_to_keep;
__asm__(".extern save_card_slot_to_keep, 4");

void mp_finish_save_creation(void) {
        struct MemoryCardState *card = &memory_card_state_00288338;
    if (card->state == 2 && card->timer < 0) {
        if (card->message != 0) {
            overlay_message_id_00288338_lui = 0x14;
            overlay_message_flags_00288338 = ASIA_OR(overlay_message_flags_00288338, overlay_message_flags_00288338_lui) | 0x40;
        } else {
            card->job_card2 = 0;
            card->save_slot = 0;
            if (overlay_message_flags_00288338_lui & 0x1000) {
                card->save_slot = save_card_slot_to_keep;
                overlay_message_flags_00288338_lui = overlay_message_flags_00288338_lui & ~0x1000;
                save_card_slot_to_keep = -1;
            }
            overlay_message_id_00288338_lui = 0x12;
        }
        if (D_001D6304 != 0) {
            D_001D6304();
            D_001D6304 = 0;
        }
    }
}
#else
extern struct MpMemcardBlock mp_memcard_block_00288338;
extern s32 mp_card_dialog_flags_00288338;
extern s32 mp_card_dialog_state_00288338;
/*
 * Wait for the card worker. Latch the creation error or select the first card and slot on success.
 */
void mp_finish_save_creation(void) {
    struct MpMemcardBlock *card = &mp_memcard_block_00288338;
    if (card->state == 2 && card->request < 0) {
        if (card->error != 0) {
            mp_card_dialog_state_00288338 = 0x14;
            mp_card_dialog_flags_00288338 |= 0x40;
        } else {
            card->card_index = 0;
            card->file_status = 0;
            mp_card_dialog_state_00288338 = 0x1F;
        }
    }
}
#endif
/* localdecomp:end mp_finish_save_creation */

/* localdecomp:start mp_choose_save_slot */
__asm__(".extern mp_requested_save_slot, 2");
__asm__(".extern mp_card_save_selection_callback_002883A0, 4");
typedef struct {
    /* 0x000 */ u8 pad[0x18];
    /* 0x018 */ u16 selectedSlot;
    /* 0x01A */ u8 pad2[0x15C - 0x1A];
    /* 0x15C */ s32 state;
    /* 0x160 */ s32 pad4;
    /* 0x164 */ s32 request;
} SaveSelection;
extern SaveSelection mp_memcard_block_002883A0[];
extern void (*mp_card_save_selection_callback_002883A0)(void);
extern u16 mp_requested_save_slot;
extern s32 mp_card_dialog_state_002883A0;
extern s32 mp_card_dialog_flags_002883A0;
extern void mp_clear_card_response(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
} WaitCreatePromptCard;

/*
 * Request confirmation for an occupied slot. Otherwise run the pending save callback and record
 * the requested slot.
 */
void mp_choose_save_slot(void) {
    SaveSelection *card = mp_memcard_block_002883A0;
    if (card->state == 2 && card->request < 0) {
        if (((WaitCreatePromptCard *)((u8 *)card + *(s32 *)&mp_requested_save_slot * 0x1C))->unk_30 == -1 || (mp_card_dialog_flags_002883A0 & 0x6000) != 0) {
            mp_clear_card_response();
            mp_card_dialog_flags_002883A0 &= ~0x4000;
            if (mp_card_save_selection_callback_002883A0) {
                mp_card_save_selection_callback_002883A0();
                mp_card_save_selection_callback_002883A0 = 0;
            }
            card->selectedSlot = mp_requested_save_slot;
            mp_card_dialog_state_002883A0 = 0x19;
        } else {
            mp_card_dialog_state_002883A0 = ASIA_OR(0x1F, 0x21);
        }
    }
}
/* localdecomp:end mp_choose_save_slot */

/* localdecomp:start mp_choose_load_slot */
__asm__(".extern mp_requested_save_slot, 2");
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern mp_card_load_selection_callback, 4");
__asm__(".extern mp_requested_save_slot, 2");
typedef struct {
    /* 0x000 */ u8 pad[0x18];
    /* 0x018 */ u16 selectedSlot;
    /* 0x01A */ u8 pad2[0x148 - 0x1A];
    /* 0x148 */ s32 cardIndex;
    /* 0x14C */ u8 pad3[0x10];
    /* 0x15C */ s32 state;
    /* 0x160 */ s32 pad4;
    /* 0x164 */ s32 request;
} LoadSelection;
extern LoadSelection mp_memcard_block_00288460[];
extern void (*mp_card_load_selection_callback)(void);
extern s32 mp_card_dialog_state_00288460;
/* When idle, invoke the pending load callback and select the requested slot on the first card. */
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
