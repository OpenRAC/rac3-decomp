#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void exit_program(s32);
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
extern char *tlb_syscall3_entry;

/* localdecomp:start func_00124ED8 */
extern void load_exec_system_call_syscall(char *p, s32 argc, char *s);
extern void reset_tlb();

/* Loads and runs another program with the given arguments: copies them into kernel memory,
   resets the TLB and makes the load-and-execute system call. */
void load_exec_ps2(char *name, s32 argc, char **argv) {
    char *name_copy;
    name_copy = copy_exec_args_to_kernel(name, argc, argv);
    reset_tlb();
    load_exec_system_call_syscall(name_copy, argc, tlb_syscall3_entry + 4);
}
/* localdecomp:end func_00124ED8 */

/* localdecomp:start func_00124F20 */
extern void reset_tlb(s32);
extern void exit_system_call_syscall(s32);

/* Resets the TLB and exits the program with the given code. */
void exit_program(s32 exit_code) {
    reset_tlb(exit_code);
    exit_system_call_syscall(exit_code);
}
/* localdecomp:end func_00124F20 */
