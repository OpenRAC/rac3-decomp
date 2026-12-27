#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
extern void syscall_table_set_syscall(u32, u32);

ASM_FUNC("asm/boot_elf/handwritten", func_00124B80);

/* localdecomp:start func_00124B90 */
extern void InitExecPS2(void);
extern int init_timer_system(int);
extern s32 start_timer_system(void);
extern void init_callback_tables(void);
/* Initializes the kernel-side libraries in order: semaphores, system call table address, alarms,
   the timer system, threads, the ExecPS2 patch, the TLB calls and the callback table. */
void init_system_libraries(void) {
    create_system_semaphores();
    InitSystemCallTableAddress();
    InitAlarm();
    init_timer_system(2);
    start_timer_system();
    init_thread();
    InitExecPS2();
    InitTLBFunctions();
    init_callback_tables();
}
/* localdecomp:end func_00124B90 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00124BE4);

ASM_FUNC("asm/boot_elf/handwritten", func_00124BE8);

ASM_FUNC("asm/boot_elf/handwritten", func_00124BF8);
