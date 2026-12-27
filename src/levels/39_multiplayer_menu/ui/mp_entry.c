#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_entry.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_0059DAD0 */
extern MpEntryBootPrefixData mp_entry_boot_prefix __attribute__((section(".data")));
extern void *mp_entry_arg_buffer;
extern void *mp_entry_argv_pointer;
__asm__(".extern D_001E0680_sda, 4");
extern u8 save_card_exe_path_mp[];
extern void mp_encode_launch_settings(void *);
extern void mp_startup(void *, s32, void *);


/*
 * Starts the program again with the launch settings as its arguments. The multiplayer program's
 * entry point. Builds a small argument block (a 6 byte string copied from `mp_entry_boot_prefix`,
 * with the program name `save_card_exe_path_mp` as argv[0]), stores its addresses in
 * `mp_entry_arg_buffer` and `mp_entry_argv_pointer`, calls `mp_encode_launch_settings` on the
 * buffer after the string, and runs mp_startup (`mp_startup`) with argc 2.
 */
void mp_entry(void)
{
    void *argv[4];
    u8 arg_buf[0x20];
    u8 *prog_name = save_card_exe_path_mp;

    mp_entry_arg_buffer = arg_buf;
    *(s32 *)arg_buf = mp_entry_boot_prefix.a;
    ((MpEntryArgBuf *)arg_buf)->unk_04 = mp_entry_boot_prefix.b;
    mp_entry_argv_pointer = argv;
    mp_encode_launch_settings(arg_buf + 5);
    mp_startup(prog_name, 2, &mp_entry_argv_pointer);
}
/* localdecomp:end func_L39_0059DAD0 */
