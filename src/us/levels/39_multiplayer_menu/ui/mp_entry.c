#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_0059DAD0 (src/levels/39_multiplayer_menu/L39_0059DAD0.c) */
/* localdecomp:start func_L39_0059C740 */
typedef struct { s32 a; u16 b; } MpEntryBootPrefix;
extern MpEntryBootPrefix mp_entry_boot_prefix_us __attribute__((section(".data")));
extern void *mp_entry_arg_buffer_us;
extern void *D_001E0600_sda;
__asm__(".extern D_001E0600_sda, 4");
extern u8 save_card_exe_path_mp_us[];
extern void func_00193128(void *);
extern void mp_startup(void *, s32, void *);

/* Builds a small argument buffer (copied bytes plus a string from func_00193128) and passes it with
 * a name to `mp_startup` with mode 2, storing the argv pointer in a global. */
void mp_entry(void)
{
    void *argv[4];
    u8 buf[0x20];
    u8 *name = save_card_exe_path_mp_us;

    mp_entry_arg_buffer_us = buf;
    *(s32 *)buf = mp_entry_boot_prefix_us.a;
    *(u16 *)(buf + 4) = mp_entry_boot_prefix_us.b;
    D_001E0600_sda = argv;
    func_00193128(buf + 5);
    mp_startup(name, 2, &D_001E0600_sda);
}
/* localdecomp:end func_L39_0059C740 */
