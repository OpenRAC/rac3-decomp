#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/shutdown_and_exec.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"
#include "structs/text_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void shutdown_and_exec();
extern void quick_select_request_start_front(void);
extern s32 quick_select_request_is_done_front(void);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
s32 hud_anim_find(s32);

/* localdecomp:start func_00398070 */
extern s32 D_001D5EE0;
/* Moves the state D_001D5EE0 from 0 to 1, probably starting a request; does nothing if it is
   already under way. */
void quick_select_request_start_front(void) {
    if (D_001D5EE0 == 0) D_001D5EE0 = 1;
}
/* localdecomp:end func_00398070 */

/* localdecomp:start func_00398088 */
/* Returns 1 when the state D_001D5EE0 is 3, probably meaning the request has finished. */
s32 quick_select_request_is_done_front(void) {
    return D_001D5EE0 == 3;
}
/* localdecomp:end func_00398088 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00398098);

/* localdecomp:start func_003980A0 */
extern void fade_to_black(s32);
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void sound_reset(void);
extern void disc_read_cancel(void);
extern void stream_stop_all(void);
extern s32 sce_pad_shutdown_module(void);
extern void sceSifExitCmd(void);
extern void load_exec_ps2(s32, s32, s32);
/* Shuts down sound and other subsystems and then calls `load_exec_ps2` with the three arguments,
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
/* localdecomp:end func_003980A0 */
