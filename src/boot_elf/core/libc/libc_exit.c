#include "common.h"
#include "names/boot_elf.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */
extern void program_terminate(s32);

extern void *libc_impure_ptr[];


/* declarations of 118660.c's earlier functions */
/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


/* localdecomp:start func_00118670 */
typedef struct ExitReent {
    u8 pad0[0x3C];
    void (*cleanup)(struct ExitReent *);
    u8 pad40[0x148 - 0x40];
    LibcExitAtexitBlock *atexit;
} ExitReent;

/* exit */
void libc_exit(s32 code)
{
    register LibcExitAtexitBlock *p;
    register s32 n;

    for (p = ((ExitReent *)libc_impure_ptr[0])->atexit; p; p = p->next)
        for (n = p->ind; --n >= 0;)
            (*p->fns[n])();
    if (((ExitReent *)libc_impure_ptr[0])->cleanup)
        (*((ExitReent *)libc_impure_ptr[0])->cleanup)(libc_impure_ptr[0]);
    program_terminate(code);
}
/* localdecomp:end func_00118670 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011871C);
