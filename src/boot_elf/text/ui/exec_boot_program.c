#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/exec_boot_program.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void exec_disc_program(s32, s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00398128 */
__asm__(".extern D_001D9F48, 4");
extern s32 exec_boot_option_prefix[];
extern s32 exec_program_path[];
extern s32 exec_boot_args_second;
extern s32 exec_boot_args;
extern void encode_boot_options();
extern void shutdown_and_exec();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } ExecBootArgBuffer;
/* Builds a two-entry argument list (a buffer, and a copy of the 6 bytes at `exec_boot_option_prefix` that
   `encode_boot_options` extends from offset 5) and hands it with the path `exec_program_path` to `shutdown_and_exec`,
   probably to launch another executable. Both arguments are unused. */
void exec_disc_program(s32 x, s32 y) {
    ExecBootArgBuffer arg_buffer;
    s32 *path;
    s32 *second_arg;
    path = exec_program_path;
    second_arg = &arg_buffer.a;
    exec_boot_args_second = (s32)second_arg;
    arg_buffer.a = exec_boot_option_prefix[0];
    arg_buffer.b = ((u16 *)exec_boot_option_prefix)[2];
    exec_boot_args = (s32)&arg_buffer;
    encode_boot_options((u8 *)second_arg + 5);
    shutdown_and_exec(path, 2, &exec_boot_args);
}
/* localdecomp:end func_00398128 */
