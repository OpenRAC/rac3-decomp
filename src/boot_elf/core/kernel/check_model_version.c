#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/check_model_version.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);

/* localdecomp:start func_0012C088 */
extern s32 sceOpen(void *, s32);
extern s32 sceRead(s32, void *, s32);
extern s32 sceClose(s32);
extern s32 libc_atoi(void *);
extern u8 rom_version_path[];

/* Reads the version string from a file (probably the console's ROM version) and returns 1 if the
   date near its end is later than 20010608, 0 if not, or -1 if the file cannot be opened. */
s32 checkModelVersion(void) {
    s8 buf[0x100];
    s8 *cursor;
    s32 file;
    u32 length;
    s8 ch;

    file = sceOpen(rom_version_path, 1);
    if (file < 0) {
        return -1;
    }
    length = 0;
    cursor = buf;
    while (length < 0x100) {
        sceRead(file, cursor, 1);
        ch = *cursor;
        cursor++;
        if (ch == 0) {
            break;
        }
        length++;
    }
    sceClose(file);
    return 0x1315670 < libc_atoi(buf + (length - 9));
}
/* localdecomp:end func_0012C088 */
