#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_card_state_check.h"
#include "structs/shared_save_records.h"
#include "structs/globals_save.h"








/* localdecomp:start func_L39_005A5238 */
extern struct MpMemcardBlock mp_memcard_block;

/* Save screen state 4: cancels any queued card job and goes on to check the card (state 6). */
void save_card_state_check(void) {
    mp_memcard_block.request = -1;
    *(s32 *)0x2403F8 = 6;
    mp_memcard_block.request_card = -1;
}
/* localdecomp:end func_L39_005A5238 */

/* localdecomp:start func_L39_005A5260 */

/* Save screen state 5: the same as state 4, cancels any queued card job and goes to state 6. */
void save_l39_card_state_recheck(void) {
    mp_memcard_block.request = -1;
    *(s32 *)0x2403F8 = 6;
    mp_memcard_block.request_card = -1;
}
/* localdecomp:end func_L39_005A5260 */

/* localdecomp:start func_L39_005A5288 */
extern s32 mp_card_dialog_state;
extern s32 mp_card_dialog_flags;

/* Save screen state 6: once a card is ready, goes to the unformatted state (7) when it is not
   formatted, otherwise to the formatted state (11). */
void save_card_state_checked(void) {
    struct MpMemcardBlock *card_words = (struct MpMemcardBlock *)&mp_memcard_block;

    mp_card_dialog_flags = mp_card_dialog_flags & ~0x20;
    /* Words 2, 4 and 5 are the first card's type (2 = ready), info result and formatted flag. */
    if (card_words->type == 2) {
        if (card_words->formatted == 0) {
            mp_card_dialog_state = 7;
        } else if (card_words->result != 0) {
            card_words->result = 0;
            mp_card_dialog_state = 0xB;
        } else {
            mp_card_dialog_state = 0xB;
        }
    }
}
/* localdecomp:end func_L39_005A5288 */

/* localdecomp:start func_L39_005A52F0 */
extern s32 mp_first_card_type[];
extern s32 card_dialog_state_mp_sda;
extern u8 D_001D729D_sda;

/* Save screen state 7, unformatted card: offers to format it (state 8) when the player wants to
   save. */
void save_card_state_no_format(void) {
    if (mp_first_card_type[0] != 2) {
        card_dialog_state_mp_sda = 4;
        return;
    }
    if (D_001D729D_sda != 0 || (mp_card_dialog_flags & 0x12) != 0) {
        mp_card_dialog_state = 8;
    }
}
/* localdecomp:end func_L39_005A52F0 */

/* localdecomp:start func_L39_005A5340 */
extern u8 D_L39_002429AC;
extern void save_card_clear_answers(void);

/* Save screen state 8, asks to format the card: 'no' (flag 0x20) backs out, 'yes' (flag 8)
   starts the format (state 9). */
void save_card_state_ask_format(void) {
    if (mp_first_card_type[0] != 2) {
        card_dialog_state_mp_sda = 4;
        return;
    }
    if (mp_card_dialog_flags & 0x20) {
        save_card_clear_answers();
        if (D_L39_002429AC != 0) {
            card_dialog_state_mp_sda = 0x1A;
        } else {
            card_dialog_state_mp_sda = 7;
        }
        return;
    }
    if (mp_card_dialog_flags & 8) {
        mp_card_dialog_flags = mp_card_dialog_flags ^ 8;
        mp_card_dialog_state = 9;
    }
}
/* localdecomp:end func_L39_005A5340 */

/* localdecomp:start func_L39_005A53D0 */

/* Save screen state 9: queues the card format (job 3) if the card is free and goes on to wait
   for it (state 10). */
void save_card_state_format_pending(void) {
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block;
    p->result = 0;
    if (p->request < 0) {
        p->request_card = 0;
        p->request = 3;
    }
    card_dialog_state_mp_sda = 10;
}
/* localdecomp:end func_L39_005A53D0 */

/* localdecomp:start func_L39_005A5400 */
extern s32 card_dialog_flags_mp_sda;

/* Save screen state 10: waits for the format, then goes to the format failed message (19) or on
   to create a save (16). */
void save_card_state_formatting(void) {
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block;
    if (p->state != 2 || p->request >= 0)
        return;
    if (p->error != 0) {
        *(s32 *)0x2403F8 = 0x13;
        card_dialog_flags_mp_sda = *(s32 *)0x2403FC | 0x40;
        return;
    }
    *(s32 *)0x2403F8 = 0x10;
}
/* localdecomp:end func_L39_005A5400 */

/* localdecomp:start func_L39_005A5460 */
extern int mp_first_card_type[];
extern int card_dialog_state_mp_sda;
extern int card_dialog_flags_mp_sda;
extern int mp_card_dialog_state;

/* Save screen state 11, formatted card: looks for a save (state 12) once a save, load or
   re-check is requested. */
void save_card_state_check_existing_save(void)
{
    if (mp_first_card_type[0] != 2) {
        card_dialog_state_mp_sda = 4;
        return;
    }
    if (card_dialog_flags_mp_sda & 0x806)
        mp_card_dialog_state = 12;
}
/* localdecomp:end func_L39_005A5460 */

/* localdecomp:start func_L39_005A54A0 */

/* Save screen state 12: when the card is free, queues a search for save files (job 7) and goes
   to state 13. */
void save_card_state_search(void)
{
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block;

    if (p->state == 2 && p->request < 0) {
        p->result = 0;
        p->request = 7;
        p->request_card = 0;
        *(s32 *)0x002403F8 = 13;
        *(s32 *)0x002403FC = card_dialog_flags_mp_sda & ~0x800;
    }
}
/* localdecomp:end func_L39_005A54A0 */

/* localdecomp:start func_L39_005A54F8 */

/* Save screen state 13: waits for the search, then goes to the has-save (18), no-save (14) or
   not-enough-room (21) state. */
void save_card_state_search_wait(void) {
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block;
    s16 save_index;

    if (p->state != 2 || p->request >= 0) {
        return;
    }
    if (p->error != 0) {
        card_dialog_state_mp_sda = 14;
        return;
    }
    if (p->type != 2) {
        card_dialog_state_mp_sda = 4;
        return;
    }
    save_index = p->file_status;
    if (save_index == -2) {
        if (p->free_clusters + p->reclaimable < 600) {
            card_dialog_state_mp_sda = 21;
        } else {
            card_dialog_state_mp_sda = 14;
        }
        return;
    }
    if (save_index >= -1) {
        *(s32 *)0x2403F8 = 18;
    }
}
/* localdecomp:end func_L39_005A54F8 */

/* localdecomp:start func_L39_005A5590 */

/* Save screen state 31: after a save file has been created, queues another search for saves (job
   7) and goes to state 32. */
void save_card_state_search_again(void)
{
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block;

    if (p->state == 2 && p->request < 0) {
        p->result = 0;
        p->request = 7;
        p->request_card = 0;
        mp_card_dialog_state = 0x20;
        mp_card_dialog_flags = card_dialog_flags_mp_sda & ~0x800;
    }
}
/* localdecomp:end func_L39_005A5590 */

/* localdecomp:start func_L39_005A55E8 */
__asm__(".extern D_001D4CEC_sda, 4");
__asm__(".extern D_001D7990_sda, 4");
__asm__(".extern D_001D79A4_sda, 4");
extern s32 D_001D7990_sda;
extern void (*save_card_create_done_callback_mp)(void);

/* Save screen state 32: waits for the search that follows creating a save, applies a slot chosen
   meanwhile (flag 0x1000), then runs the after-create callback once. */
void save_card_state_search_again_wait(void) {
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block;
    void (*on_created)(void);
    s16 save_index;
    s32 flags;
    u16 slot;

    if (p->state == 2 && p->request < 0) {
        if (p->error != 0) {
            mp_card_dialog_state = 0x18;
            card_dialog_flags_mp_sda = card_dialog_flags_mp_sda | 0x40;
        } else if (p->type != 2) {
            mp_card_dialog_state = 4;
        } else {
            save_index = p->file_status;
            if (save_index == -2) {
                if (p->free_clusters + p->reclaimable < 600) {
                    mp_card_dialog_state = 0x15;
                } else {
                    mp_card_dialog_state = 0x18;
                    card_dialog_flags_mp_sda = mp_card_dialog_flags | 0x40;
                }
            } else if (save_index >= -1) {
                if (save_index == -1) {
                    flags = mp_card_dialog_flags;
                    if (flags & 0x1000) {
                        slot = D_001D7990_sda;
                        D_001D7990_sda = -1;
                        p->file_status = slot;
                        mp_card_dialog_flags = flags & ~0x1000;
                    }
                }
                mp_card_dialog_state = 0x12;
            }
        }
        on_created = save_card_create_done_callback_mp;
        if (on_created != 0) {
            on_created();
            save_card_create_done_callback_mp = 0;
        }
    }
}
/* localdecomp:end func_L39_005A55E8 */

/* localdecomp:start func_L39_005A56E8 */

/* Save screen state 14, formatted card without a save: offers to create one (state 15) when the
   player wants to save. */
void save_card_state_offer_creation(void) {
    if (mp_first_card_type[0] != 2) {
        card_dialog_state_mp_sda = 4;
        return;
    }
    if (card_dialog_flags_mp_sda & 0x12) {
        mp_card_dialog_state = 0xF;
    }
}
/* localdecomp:end func_L39_005A56E8 */

/* localdecomp:start func_L39_005A5728 */

/* Save screen state 15, asks to create a save file: 'no' (flag 0x20) backs out, 'yes' (flag
   0x2000) goes on to create it (state 16). */
void save_card_state_prompt_format(void) {
    if (mp_first_card_type[0] != 2) {
        card_dialog_state_mp_sda = 4;
        return;
    }
    if (mp_card_dialog_flags & 0x20) {
        mp_card_dialog_flags = mp_card_dialog_flags ^ 0x20;
        if (D_L39_002429AC != 0) {
            card_dialog_state_mp_sda = 0x1B;
        } else {
            card_dialog_state_mp_sda = 0xE;
        }
        return;
    }
    if (mp_card_dialog_flags & 0x2000) {
        mp_card_dialog_state = 0x10;
    }
}
/* localdecomp:end func_L39_005A5728 */

/* localdecomp:start func_L39_005A5798 */

/* Save screen state 16: when the card is free, queues a new save file (job 9) and goes to state
   17. */
void save_card_state_create(void)
{
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block;
    s32 flags;

    if (p->state == 2 && p->request < 0) {
        flags = card_dialog_flags_mp_sda;
        flags &= ~2;
        flags &= ~0x10;
        p->request = 9;
        *(s32 *)0x002403FC = flags;
        p->request_card = 0;
        *(s32 *)0x002403F8 = 0x11;
    }
}
/* localdecomp:end func_L39_005A5798 */

/* localdecomp:start func_L39_005A57F8 */

/* Save screen state 17: waits for the new save file. Shows the failure message on an error,
   otherwise selects slot 0 and searches again. */
void save_card_state_create_wait(void)
{
    struct MpMemcardBlock *s = (struct MpMemcardBlock *)&mp_memcard_block;

    if (s->state != 2 || s->request >= 0)
        return;
    if (s->error != 0) {
        card_dialog_flags_mp_sda = *(s32 *)0x2403FC | 0x40;
        *(s32 *)0x2403F8 = 0x14;
    } else {
        s->card_index = 0;
        *(s32 *)0x2403F8 = 0x1F;
        *(u16 *)&s->file_status = 0;
    }
}
/* localdecomp:end func_L39_005A57F8 */

/* localdecomp:start func_L39_005A5860 */
__asm__(".extern D_001D79A8_sda, 4");
__asm__(".extern D_001D7994_sda, 4");
extern s32 save_card_request_slot_mp;
extern void (*save_card_save_start_callback_mp)(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 slot_level;
} SaveCardStateCheckCard;


/* Save screen state 29: starts the save if the chosen slot is empty or overwriting is already
   allowed (flags 0x6000), otherwise asks before overwriting (state 33). */
void save_card_state_start_save(void) {
    struct MpMemcardBlock *card = (struct MpMemcardBlock *)&mp_memcard_block;
    void (*on_start)(void);
    s32 slot;
    s32 slot_level;
    s32 flags;
    u16 chosen_slot;

    if (card->state == 2) {
        if (card->request < 0) {
            slot = save_card_request_slot_mp;
            /* The level stored in the chosen slot, -1 when the slot is empty. */
            slot_level = ((SaveCardStateCheckCard *)((u8 *)card + slot * 0x1C))->slot_level;
            if (slot_level == -1 || (card_dialog_flags_mp_sda & 0x6000) != 0) {
                save_card_clear_answers();
                on_start = save_card_save_start_callback_mp;
                flags = *(s32 *)0x002403FC & ~0x4000;
                card_dialog_flags_mp_sda = flags;
                if (on_start != 0) {
                    on_start();
                    save_card_save_start_callback_mp = 0;
                }
                chosen_slot = save_card_request_slot_mp;
                *(s32 *)0x002403F8 = 0x19;
                *(u16 *)&card->file_status = chosen_slot;
            } else {
                *(s32 *)0x002403F8 = 0x21;
            }
        }
    }
}
/* localdecomp:end func_L39_005A5860 */

/* localdecomp:start func_L39_005A5920 */
__asm__(".extern D_001D799C_sda, 4");
__asm__(".extern D_001D79A8_sda, 4");
extern void (*save_card_load_start_callback_mp)(void);


/* Save screen state 30: runs the load-start callback, sets the chosen slot and goes on to wait
   for the load (state 23). */
void save_card_state_start_load(void) {
    struct MpMemcardBlock *p = (struct MpMemcardBlock *)&mp_memcard_block;
    void (*on_start)(void);

    if (p->state == 2 && p->request < 0) {
        on_start = save_card_load_start_callback_mp;
        if (on_start != 0) {
            on_start();
            save_card_load_start_callback_mp = 0;
        }
        *(u16 *)&p->file_status = save_card_request_slot_mp;
        p->card_index = 0;
        mp_card_dialog_state = 0x17;
    }
}
/* localdecomp:end func_L39_005A5920 */

/* localdecomp:start func_L39_005A5990 */
__asm__(".extern D_001D4CEC_sda, 4");

/* Save screen state 18, the card holds a save: acts on load, save, re-check and failure flags,
   and leaves when the card is no longer ready. */
void save_l39_card_state_has_save(void) {
    s32 flags = mp_card_dialog_flags;

    if (flags & 4) {
        mp_card_dialog_state = 0x1E;
    }
    if (flags & 2) {
        mp_card_dialog_state = 0x1D;
    }
    if (flags & 0x800) {
        mp_card_dialog_state = 0xC;
    }
    if (flags & 0x80) {
        mp_card_dialog_state = 0x18;
        card_dialog_flags_mp_sda = (flags ^ 0x80) | 0x40;
    } else if (flags & 0x100) {
        mp_card_dialog_state = 0x16;
        card_dialog_flags_mp_sda = (flags ^ 0x100) | 0x40;
    } else if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state = 4;
    }
}
/* localdecomp:end func_L39_005A5990 */
