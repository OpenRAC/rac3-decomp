#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/shutdown_and_exec.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void quick_select_request_start_front(void);
extern s32 quick_select_request_is_done_front(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void shutdown_and_exec();
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);

/* localdecomp:start func_00397C90 */
extern s32 D_001D5EE0;
/* Moves the state D_001D5EE0 from 0 to 1, probably starting a request; does nothing if it is
   already under way. */
void quick_select_request_start_front(void) {
    if (D_001D5EE0 == 0) D_001D5EE0 = 1;
}
/* localdecomp:end func_00397C90 */

/* localdecomp:start func_00397CA8 */
extern s32 D_001D5EE0;
/* Returns 1 when the state D_001D5EE0 is 3, probably meaning the request has finished. */
s32 quick_select_request_is_done_front(void) {
    return D_001D5EE0 == 3;
}
/* localdecomp:end func_00397CA8 */

LINKER_REMNANT("asm/remnants", func_00397CB8);

/* localdecomp:start func_00397CC0 */
extern void fade_to_black(s32);
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void sound_reset(void);
extern void disc_read_cancel(void);
extern void stream_stop_all(void);
extern s32 sce_pad_shutdown_module(void);
extern void sceSifExitCmd(void);
extern void load_exec_ps2(s32, s32, s32);
/* Shuts down sound and other subsystems, then calls `load_exec_ps2` with the three arguments,
   which are probably the path, argument count and argument list of another executable to run. */
void shutdown_and_exec(s32 path, s32 argc, s32 argv) {
    fade_to_black(5);
    func_13CA28();
    snd_Pump();
    sound_reset();
    disc_read_cancel();
    stream_stop_all();
    sce_pad_shutdown_module();
    sceSifExitCmd();
    load_exec_ps2(path, argc, argv);
}
/* localdecomp:end func_00397CC0 */
