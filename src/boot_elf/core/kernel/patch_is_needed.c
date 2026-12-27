#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00124C50 */
extern void get_osd_config_param_syscall(s32 *);
extern void set_osd_config_param_syscall(s32 *);
/* Returns whether the kernel needs patching: writes 1 into bits 13 to 15 of the system
   configuration word, reads it back and restores the original. A true result means the field did
   not keep the value. */
s32 PatchIsNeeded(void) {
    s32 original_config;
    u32 test_config;
    get_osd_config_param_syscall(&original_config);
    test_config = (original_config & 0xFFFF1FFF) | 0x2000;
    set_osd_config_param_syscall(&test_config);
    get_osd_config_param_syscall(&test_config);
    set_osd_config_param_syscall(&original_config);
    return ((test_config >> 13) & 7) == 0;
}
/* localdecomp:end func_00124C50 */
