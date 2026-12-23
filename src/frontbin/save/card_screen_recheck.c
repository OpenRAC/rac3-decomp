#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/card_screen_recheck.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void card_screen_close(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 pad0[0x18]; u16 h18; u8 pad1a[0x12E]; s32 f148; u8 pad14c[0x18]; s32 f164; s32 f168; u8 pad16c[8]; s32 f174; } CardMessageCardState;
extern CardMessageCardState memory_card_state;


/* `card_screen_recheck` (US draft rac3-uya-decomp func_003ADDD0).
   The byte store to the global at 0x001D9FA0: gcc splits an unsized global's
   address into a register of its own (lui $v1 / sb ...,%lo(sym)($v1)), while
   retail has the assembler's expansion, in $at with the low half folded into
   the store; so it goes through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did). */

/* localdecomp:start func_003B3378 */
extern s8 save_card_is_load;
__asm__(".extern D_001D9FA0_003B3378, 16");
extern s32 front_task_step;
/* Card screen 4: asks for the card to be checked again, enters game mode 4, then closes the card
   screen. */
void card_screen_recheck(void) {
    s32 step;

    step = front_task_step;
    switch (step) {                               /* irregular */
    case 0:
        save_card_request_recheck();
        save_card_is_load = 1;
        /* fallthrough */
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        front_task_step = (s32) (front_task_step + 1);
        return;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B3378 */

/* localdecomp:start func_003B3410 */
extern s32 front_task_step;
extern void save_card_request_save();
extern void card_save_to_slot_0();
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void card_screen_close(void);
/* Card screen 2: requests a save of the current game to slot 0, enters game mode 4, then closes
   the card screen. */
void card_screen_save(void) {
    switch (front_task_step) {
    case 0:
        save_card_request_save(card_save_to_slot_0, 0, 0);
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        front_task_step++;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B3410 */

/* localdecomp:start func_003B34A0 */
extern s32 front_task_step;
extern void save_card_request_overwrite();
extern void card_save_to_slot_0();
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void card_screen_close(void);
/* Card screen 1: like `card_screen_save`, but the save overwrites a used slot without asking. */
void card_screen_save_overwrite(void) {
    switch (front_task_step) {
    case 0:
        save_card_request_overwrite(card_save_to_slot_0, 0, 0);
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        front_task_step++;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B34A0 */

extern void save_card_request_save();
extern void card_message_handle_input(void);
extern void boot_screen_step_set(s32);
extern s32 front_task_step;
extern s32 card_check_prompt_delay;
extern s32 overlay_message_id;
/* localdecomp:start func_003B3530 */
/* log: from boot_elf twin func_003B38E8 renamed through frontend_pairs.tsv (the US draft called func_003AE438, wrong: retail calls `card_message_draw`). */
__asm__(".extern D_001D4CE8, 16");
extern void card_message_draw(void);

/* from boot_elf's func_003B38E8 */
void card_screen_save_with_message(void) {
    /* Card screen 7: request a save to slot 0, show the card message for 30 frames, then let the
       player answer it. */
    switch (front_task_step) {
    case 0:
        save_card_request_save(card_save_to_slot_0, 0, 0);
        card_message_draw();
        card_check_prompt_delay = 30;
        front_task_step++;
        break;
    case 1:
        card_message_draw();
        {
        s32 frames_left = card_check_prompt_delay;
        if (frames_left > 0) {
            frames_left--;
            card_check_prompt_delay = frames_left;
        }
        card_check_prompt_delay = frames_left;
        if (frames_left == 0) {
            card_message_handle_input();
        }
        }
        break;
    case 2:
        if (overlay_message_id == 1 || overlay_message_id == 18) {
            boot_screen_step_set(1);
        }
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B3530 */

/* localdecomp:start func_003B3610 */
/* Load start callback: selects slot 0 and queues card job 0xD if no job is pending. */
void card_load_from_slot_0(void) {
    u8 *card = (u8 *)&memory_card_state;
    s32 pending_job = *(s32 *)(card + 0x164);
    *(s16 *)(card + 0x18) = 0;
    *(s32 *)(card + 0x148) = 0;
    if (pending_job < 0) {
        *(s32 *)(card + 0x168) = 0;
        *(s32 *)(card + 0x164) = 0xD;
    }
}
/* localdecomp:end func_003B3610 */
