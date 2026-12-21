#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern s32 medius_send_account_info(u8 *request, void (*callback)(void *), void *context);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_run_card_rescan */
extern s32 mp_request_mode(s32, s32, s32, s32, u8 *);
extern void mp_clear_card_action(void);
extern s8 mp_card_load_mode_00299728;
__asm__(".extern mp_card_load_mode_00299728, 16");
extern s32 mp_card_action_step;
/* mp_run_card_rescan: Request a rescan, select the load prompts and switch to mode 4 before
   clearing the action. */
void mp_run_card_rescan(void) {
    s32 step;

    step = mp_card_action_step;
    switch (step) {                               /* irregular */
    case 0:
        mp_request_card_rescan();
        mp_card_load_mode_00299728 = 1;
        /* fallthrough */
    case 1:
        mp_request_mode(4, 1, 1, 0, 0);
        mp_card_action_step = (s32) (mp_card_action_step + 1);
        return;
    case 2:
        mp_clear_card_action();
        break;
    }
}
/* localdecomp:end mp_run_card_rescan */

/* localdecomp:start mp_run_card_save */
extern s32 mp_card_action_step;
extern void mp_request_slot_save();
extern void mp_save_settings_callback();
extern s32 mp_request_mode(s32, s32, s32, s32, u8 *);
extern void mp_clear_card_action(void);
/* mp_run_card_save: Request a slot save with the settings writer as its callback. Enter mode 4
   to run the card interface. */
void mp_run_card_save(void) {
    switch (mp_card_action_step) {
    case 0:
        mp_request_slot_save(mp_save_settings_callback, 0, 0);
    /* The first step also issues the mode request. */
    case 1:
        mp_request_mode(4, 1, 1, 0, 0);
        mp_card_action_step++;
        break;
    case 2:
        mp_clear_card_action();
        break;
    }
}
/* localdecomp:end mp_run_card_save */

/* localdecomp:start mp_run_card_overwrite */
extern s32 mp_card_action_step;
extern void mp_request_slot_overwrite();
extern void mp_save_settings_callback();
extern s32 mp_request_mode(s32, s32, s32, s32, u8 *);
extern void mp_clear_card_action(void);
/* mp_run_card_overwrite: Request an overwrite with the settings writer as its callback. Enter
   mode 4 to run the card interface. */
void mp_run_card_overwrite(void) {
    switch (mp_card_action_step) {
    case 0:
        mp_request_slot_overwrite(mp_save_settings_callback, 0, 0);
    /* Fall through on the initial request and repeat on the next step. */
    case 1:
        mp_request_mode(4, 1, 1, 0, 0);
        mp_card_action_step++;
        break;
    case 2:
        mp_clear_card_action();
        break;
    }
}
/* localdecomp:end mp_run_card_overwrite */

/* localdecomp:start mp_run_card_save_prompt */
extern void mp_clear_card_action(void);
extern s32 mp_card_action_step;
extern void mp_request_slot_save();
extern void mp_save_settings_callback();
extern void mp_handle_card_prompt(void);
extern void func_00195008(s32);
extern s32 mp_save_prompt_delay;
extern s32 mp_card_dialog_state;
/* log: from boot_elf twin func_003B38E8 renamed through frontend_pairs.tsv (the US draft called func_003AE438, wrong: retail calls func_00299C88). */
__asm__(".extern mp_card_dialog_state, 16");
extern void mp_draw_card_prompt(void);

/* from boot_elf's func_003B38E8 */
/* mp_run_card_save_prompt: Start a slot save and draw the card message each frame. Wait 30
   frames before taking input, then finish the action when the prompt closes. */
void mp_run_card_save_prompt(void) {
    switch (mp_card_action_step) {
    case 0:
        mp_request_slot_save(mp_save_settings_callback, 0, 0);
        mp_draw_card_prompt();
        mp_save_prompt_delay = 30;
        mp_card_action_step++;
        break;
    case 1:
        mp_draw_card_prompt();
        {
        s32 delay = mp_save_prompt_delay;
        if (delay > 0) {
            delay--;
            mp_save_prompt_delay = delay;
        }
        mp_save_prompt_delay = delay;
        if (delay == 0) {
            mp_handle_card_prompt();
        }
        }
        break;
    case 2:
        if (mp_card_dialog_state == 1 || mp_card_dialog_state == 18) {
            func_00195008(1);
        }
        mp_clear_card_action();
        break;
    }
}
/* localdecomp:end mp_run_card_save_prompt */

/* localdecomp:start mp_request_settings_load */
struct SettingsReadRequest { char pad[0x164]; int request; int requestCard; };
extern struct SettingsReadRequest mp_memcard_block;
/* mp_request_settings_load: Queue a multiplayer settings read from card zero when the request
   slot is free. The card worker handles this as request 0x20. */
void mp_request_settings_load(void)
{
    if (mp_memcard_block.request < 0) {
        mp_memcard_block.requestCard = 0;
        mp_memcard_block.request = 0x20;
    }
}
/* localdecomp:end mp_request_settings_load */

/* localdecomp:start mp_card_load_complete_stub */
/* mp_card_load_complete_stub: Empty completion callback for the mode 4 slot load. */
void mp_card_load_complete_stub(void) {
}
/* localdecomp:end mp_card_load_complete_stub */


/* localdecomp:start mp_card_prompt_load_complete_stub */
/* mp_card_prompt_load_complete_stub: Empty completion callback for the slot load with its own
   prompt. */
void mp_card_prompt_load_complete_stub(void) {
}
/* localdecomp:end mp_card_prompt_load_complete_stub */

/* localdecomp:start mp_run_card_load */
extern void mp_clear_card_action(void);
extern s32 mp_request_mode(s32, s32, s32, s32, u8 *);
extern void mp_request_slot_load();
extern void mp_request_settings_load();
extern void mp_card_load_complete_stub();
extern s32 mp_card_action_step;
/* mp_run_card_load: Request a slot load with the settings reader as its selection callback.
   Enter mode 4 and clear the action after the switch. */
void mp_run_card_load(void)
{
  void (*callback)();
  s32 *stepAddress;
  s32 nextStep;
  nextStep = mp_card_action_step;
  stepAddress = &mp_card_action_step;
  switch (*stepAddress)
  {
    case 0:
      callback = &mp_request_settings_load;
      mp_request_slot_load(callback, 0, &mp_card_load_complete_stub);

    /* Issue the mode request on the same update as the load. */
    case 1:
      mp_request_mode(4, 1, 1, 0, 0);
 do { } while (0);
      nextStep = *stepAddress;
      nextStep = (s32) (nextStep + 1);
      mp_card_action_step = nextStep;
      return;

    case 2:
      mp_clear_card_action();
      break;

  }

}
/* localdecomp:end mp_run_card_load */

/* localdecomp:start mp_run_card_load_prompt */
extern s32 mp_card_action_step;
extern s32 mp_load_prompt_delay;
extern void mp_request_slot_load();
extern void mp_request_settings_load();
extern void mp_card_prompt_load_complete_stub();
extern void mp_draw_card_prompt(void);
extern void mp_handle_card_prompt(void);
extern void mp_clear_card_action(void);
/* mp_run_card_load_prompt: Request the slot load and draw the prompt immediately. Allow button
   input after 30 frames and clear the action when the prompt closes. */
void mp_run_card_load_prompt(void) {
    switch (mp_card_action_step) {
    case 0:
        mp_request_slot_load(mp_request_settings_load, 0, mp_card_prompt_load_complete_stub);
        mp_draw_card_prompt();
        mp_load_prompt_delay = 30;
        mp_card_action_step++;
        break;
    case 1:
        mp_draw_card_prompt();
        { s32 delay = mp_load_prompt_delay; if (delay > 0) { delay--; mp_load_prompt_delay = delay; } mp_load_prompt_delay = delay; if (delay == 0) mp_handle_card_prompt(); }
        break;
    case 2:
        mp_clear_card_action();
        break;
    }
}
/* localdecomp:end mp_run_card_load_prompt */

/* localdecomp:start mp_delay_card_exit */
extern s32 mp_card_action_step;
extern void mp_clear_card_action(void);
/* mp_delay_card_exit: Wait two updates before clearing the card action. The dispatcher then
   returns to the previous mode. */
void mp_delay_card_exit(void) {
    switch (mp_card_action_step) {
    case 0: mp_card_action_step = 1; break;
    case 1: mp_card_action_step = 2; break;
    case 2: mp_clear_card_action(); break;
    }
}
/* localdecomp:end mp_delay_card_exit */
