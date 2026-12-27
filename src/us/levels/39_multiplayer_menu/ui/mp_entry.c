#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_0059C740 */
extern MpEntryBootPrefixData mp_entry_boot_prefix_us __attribute__((section(".data")));
extern void *mp_entry_arg_buffer_us;
extern void *D_001E0600_sda;
__asm__(".extern D_001E0600_sda, 4");
extern u8 save_card_exe_path_mp_us[];
extern void mp_encode_launch_settings_us(void *);
extern void mp_startup_us(void *, s32, void *);


/* Builds a small argument buffer (copied bytes plus a string from `mp_encode_launch_settings_us`) and passes it with
 * a name to `mp_startup_us` with mode 2, storing the argv pointer in a global. */
void mp_entry_us(void)
{
    void *argv[4];
    u8 buf[0x20];
    u8 *name = save_card_exe_path_mp_us;

    mp_entry_arg_buffer_us = buf;
    *(s32 *)buf = mp_entry_boot_prefix_us.a;
    ((MpEntryArgBuf *)buf)->unk_04 = mp_entry_boot_prefix_us.b;
    D_001E0600_sda = argv;
    mp_encode_launch_settings_us(buf + 5);
    mp_startup_us(name, 2, &D_001E0600_sda);
}
/* localdecomp:end func_L39_0059C740 */
