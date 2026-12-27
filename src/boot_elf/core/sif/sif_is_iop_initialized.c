#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u32 sif_get_reg_syscall();
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(FsCallSemaWaitView *p);
s32 sif_rpc_get_fpacket_by_index(SceReadView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ SifRpcQueue *unk_28;
} S_1224D0;
extern s32 sif_rpc_get_fpacket(FsCallSemaWaitView *);
typedef struct {
    void *src;
    u32 dest;
    s32 size;
    s32 attr;
} M_124138;
extern void run_callbacks(s32, s32);
extern u32 sif_get_reg_syscall(s32);

/* localdecomp:start func_00124290 */
/* Returns 1 if bit 0x10000 of SIF register 4 is set, otherwise 0. Register 4 is probably the
   flag word the IOP posts, and this bit says its SIF is initialized. */
s32 sif_is_iop_initialized(void) {
    u32 flag = sif_get_reg_syscall(4) & 0x10000;
    return flag != 0;
}
/* localdecomp:end func_00124290 */

/* localdecomp:start func_001242B8 */
extern void libc_glue_tty_reset(void);
/* Checks bit 0x40000 of SIF register 4, probably the IOP's boot-finished flag. If it is set,
   marks the debug console as uninitialized, runs both tables of callbacks with event 1 and
   returns 1; otherwise returns 0. */
s32 sif_iop_sync(void) {
    if (sif_get_reg_syscall(4) & 0x40000) {
        libc_glue_tty_reset();
        run_callbacks(1, 1);
        run_callbacks(0, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_001242B8 */

/* localdecomp:start func_00124308 */
extern char iop_reboot_command_prefix[];
extern char iop_reboot_too_long_message[];
/* Reboots the IOP with the image named by path: joins the command prefix in `iop_reboot_command_prefix` and path
   into one command line and passes it to the IOP reset. Returns 0 without resetting if the
   result would not fit in 80 bytes. */
s32 sce_sif_reboot_iop(char *path) {
    extern void kprintf(char *, ...);
    extern void sif_init_rpc(s32);
    extern void sif_exit_rpc_boot(void);
    extern s32 sif_iop_reset(const char *, s32);
    char command[0x50];
    char *prefix = iop_reboot_command_prefix;
    char *end = path;
    char *out;
    while (*end) {
        end++;
    }
    if ((unsigned int)(end + 11 - path) > 80) {
        kprintf(iop_reboot_too_long_message, path);
        return 0;
    }
    sif_init_rpc(0);
    sif_exit_rpc_boot();
    out = command;
    while (*prefix) {
        *out++ = *prefix++;
    }
    while (*path) {
        *out++ = *path++;
    }
    *out = 0;
    return sif_iop_reset(command, 0);
}
/* localdecomp:end func_00124308 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00124418);

ASM_FUNC("asm/boot_elf/handwritten", func_00124420);
