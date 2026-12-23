#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/card_request_write.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void card_request_write(void *, s32);


typedef struct { u8 pad0[0x18]; u16 h18; u8 pad1a[0x12E]; s32 f148; u8 pad14c[0x18]; s32 f164; s32 f168; u8 pad16c[8]; s32 f174; } CardMessageCardState;
extern CardMessageCardState memory_card_state;
extern u8 rtc_clock_now;
extern u8 rtc_clock_now_b_003B3258;
extern s32 boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void save_data_build();
/* localdecomp:start func_003B3258 */
/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern void *func_003E6FC0();
extern void func_003E6DB0(void *);
extern u8 gui_manager_003B3258[];
extern u8 front_gui_update_blocked;
extern void func_003E86B0();
extern void *func_003E6FC0();
extern void func_003E6E18();
extern s32 func_003E68D0();
extern s32 func_003E72D0();
extern u8 gui_manager_003B3258[];
extern void *func_003E6FC0();
extern void func_003E6E50();
extern u8 gui_manager_003B3258[];
extern void *func_003E6FC0();
extern void func_003E6EE0(void *);
extern void func_003AA060();
extern void func_003E71C8_003B3510();
extern void func_003E6F70();
extern void *func_003E6FC0();
extern s32 front_gui_hidden;
extern s32 front_letterbox_requested;
extern u8 front_gui_draw_blocked;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003ADBB0_003B3258;
extern S_003ADBB0_003B3258 gui_manager_003B3510;
extern s32 front_task_current;
extern s32 front_task_step_003B3258;
extern s32 front_task_current;
extern s32 front_task_step_003B3258;
extern void *card_save_buffer;
extern void *card_save_buffer;

typedef struct { u8 pad0[0x18]; u16 h18; u8 pad1a[0x12E]; s32 f148; u8 pad14c[0x18]; s32 f164; s32 f168; u8 pad16c[8]; s32 f174; } S_003ADCB0_003B3258;
extern S_003ADCB0_003B3258 memory_card_state_003B3258;
extern u8 rtc_clock_now_003B3258;
extern u8 rtc_clock_now_b_003ADCB0;
extern s32 boot_sce_cd_read_clock_short();
extern void sce_scf_get_local_time_from_rtc_short();
extern void save_data_build_003B3258();
/* Builds the save image in buffer and queues card job 0x13 to write it to the given slot. */
void card_request_write(void *buffer, s32 slot) {
    S_003ADCB0_003B3258 *card = &memory_card_state_003B3258;
    boot_sce_cd_read_clock_short(&rtc_clock_now_003B3258);
    sce_scf_get_local_time_from_rtc_short(&rtc_clock_now_b_003ADCB0);
    save_data_build_003B3258(buffer);
    card->f174 = (s32)buffer;
    card->h18 = slot;
    card->f148 = 0;
    if (card->f164 < 0) {
        card->f168 = 0;
        card->f164 = 0x13;
    }
}
/* localdecomp:end func_003B3258 */

/* PAL candidate for `card_screen_run_callback` (US draft of rac3-uya-decomp func_003ADD30).

   Retail reaches the callback slot `front_task_leave_callback` (0x001DA100) with absolute
   addressing (lui %hi / lw %lo); the US draft reaches it through $gp.  The
   address is the same either way: what differs is the size the assembler
   is told the global has.  A small (4 byte) symbol goes into the small data
   area and is reached through $gp; with a bigger size hint the same scalar
   is reached with the assembler's lui/%lo macro, which is what retail does
   (docs/wiki/Matching-Patterns.md, "Size hints choose the address form of
   a scalar extern").  The hint has to come before the first use, because
   gcc writes its own size hints at the end of the file. */

/* localdecomp:start func_003B32D8 */
extern void (*front_task_leave_callback)();
__asm__(".extern D_001D888C, 4");
__asm__(".extern D_001DA100, 16");
extern s32 front_task_step;
extern s32 game_mode_pop(s32, s32);
extern void card_screen_close(void);
/* Card screen 6: runs the pending callback `front_task_leave_callback` once and leaves the current game mode,
   then closes the card screen on a later frame. */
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
/* localdecomp:end func_003B32D8 */
