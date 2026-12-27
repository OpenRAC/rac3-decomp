#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00124FB8 */
/* libkernl: patch IOP memory from the address/value table when the IOP is not yet up; 2.9-ee-991111 */

extern void alarm_set_syscall(u32, u32);
extern void alarm_kernel_copy(u32, void *, s32);
extern u32 alarm_get_entry_address(u32);
extern void flush_cache_syscall(s32);
extern struct AlarmSyscallPatches alarm_syscall_patches[];
extern u8 alarm_kernel_code[];
extern u8 alarm_low_memory_code[];

/* Installs the alarm system calls: copies their code into kernel memory and registers the
   handlers listed in `alarm_syscall_patches`. Does nothing if bit 8 of timer 3's mode register is already
   set. */
void InitAlarm(void) {
    u32 i;

    if (*(volatile u32 *)0x10001810 & 0x100) {
        return;
    }
    alarm_set_syscall(alarm_syscall_patches[0].number, alarm_syscall_patches[0].handler);
    alarm_kernel_copy(0x80076000, alarm_kernel_code, 0x740);
    alarm_kernel_copy(0x82000, alarm_low_memory_code, 0x28);
    flush_cache_syscall(0);
    flush_cache_syscall(2);
    alarm_set_syscall(alarm_syscall_patches[1].number, alarm_syscall_patches[1].handler);
    for (i = 2; i < 8; i++) {
        alarm_set_syscall(alarm_syscall_patches[i].number, alarm_get_entry_address(alarm_syscall_patches[i].number));
    }
}
/* localdecomp:end func_00124FB8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012508C);

ASM_FUNC("asm/boot_elf/handwritten", func_00125090);
