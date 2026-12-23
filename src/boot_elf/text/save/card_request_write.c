#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/card_request_write.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void card_request_write(void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern void *gui_manager_init();
extern void gui_manager_update_image_sources(void *);
extern u8 gui_manager[];
extern u8 front_gui_update_blocked;
extern void gui_context_select();
extern void *gui_manager_init();
extern void gui_manager_update();
extern s32 gui_page_element_sweep();
extern s32 gui_sweep_step();
extern u8 gui_manager[];
extern void *gui_manager_init();
extern void gui_manager_run_deferred_calls();
extern u8 gui_manager[];
extern void *gui_manager_init();
extern void gui_manager_run_deferred_calls_2(void *);
extern void widget3d_set_aspect_correction();
extern s32 gui_manager_select_page();
extern void gui_manager_draw();
extern void *gui_manager_init();
extern s32 front_gui_hidden;
extern s32 letterbox_active;
extern u8 front_gui_draw_blocked;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } GuiManager;
extern GuiManager gui_manager_003B3510;
extern s32 front_task_current;
extern s32 front_task_step;
extern s32 front_task_current;
extern s32 front_task_step;
extern void *front_save_buffer;
extern void *front_save_buffer;

/* localdecomp:start func_003B3610 */
typedef struct { u8 pad0[0x18]; u16 h18; u8 pad1a[0x12E]; s32 f148; u8 pad14c[0x18]; s32 f164; s32 f168; u8 pad16c[8]; s32 f174; } CardMessageCardState;
extern CardMessageCardState memory_card_state;
extern u8 memcard_save_clock;
extern u8 memcard_save_clock_b_003ADCB0;
extern s32 boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void save_data_build();
/* Starts a save: reads and converts the clock, packs the game state into `save_data` and queues
   memory card operation 0x13 for `slot` unless one is already queued. */
void card_request_write(void *save_data, s32 slot) {
    CardMessageCardState *card = &memory_card_state;
    boot_sce_cd_read_clock(&memcard_save_clock);
    sce_scf_get_local_time_from_rtc(&memcard_save_clock_b_003ADCB0);
    save_data_build(save_data);
    card->f174 = (s32)save_data;
    card->h18 = slot;
    card->f148 = 0;
    if (card->f164 < 0) {
        card->f168 = 0;
        card->f164 = 0x13;
    }
}
/* localdecomp:end func_003B3610 */

/* localdecomp:start func_003B3690 */
__asm__(".extern D_001D888C, 4");
extern s32 front_task_step;
extern void (*front_task_leave_callback)();
extern s32 game_mode_pop(s32, s32);
extern void card_screen_close(void);
/* Front-end task 6: runs and clears the one-shot callback `front_task_leave_callback`, leaves the current screen,
   then finishes two frames later. */
void card_screen_run_callback(void) {
    s32 step = front_task_step;
    switch (step) {
    case 0:
        if (front_task_leave_callback != 0) {
            front_task_leave_callback();
            front_task_leave_callback = 0;
        }
        game_mode_pop(0, 0);
        step = front_task_step;
        step += 1;
        front_task_step = step;
        break;
    case 1:
        front_task_step = 2;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B3690 */
