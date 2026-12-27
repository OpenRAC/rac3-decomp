#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/libc/init_signal_r.h"
#include "structs/globals_system.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */
extern void libc_raise(s32);

extern void *libc_impure_ptr[];


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


extern s32 libc_errno[];


extern void *libc_malloc_r();

extern void *libc_malloc_r(void *, u32);


typedef char *va_list_11AF48;


/* localdecomp:start func_0011B0A0 */
extern s32 libc_glue_sbrk();
/* Moves the end of the heap by incr bytes and returns the previous end, or -1. On failure copies
   any error number into reent. */
s32 libc_sbrk_r(s32 *reent, s32 incr) {
    s32 result;
    libc_errno[0] = 0;
    result = libc_glue_sbrk(incr);
    if (result == -1 && libc_errno[0] != 0) {
        *reent = libc_errno[0];
    }
    return result;
}
/* localdecomp:end func_0011B0A0 */

/* localdecomp:start func_0011B0F8 */

/* Allocates reent's table of 32 signal handlers, all cleared, if it has none. Returns 0, or -1
   if the allocation fails. */
s32 init_signal_r(SignalTableReent *reent)
{
    s32 i;
    u32 *slot;

    if (reent->freelist == 0) {
        reent->freelist = libc_malloc_r(reent, 0x80);
        if (reent->freelist == 0) {
            return -1;
        }
        slot = reent->freelist + 31;
        for (i = 31; i >= 0; i--) {
            *slot-- = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_0011B0F8 */

/* localdecomp:start func_0011B168 */
typedef void (*SigFn_11B168)(s32);
typedef struct {
    s32 err;
    u8 pad4[0x1D0];
    SigFn_11B168 *sig_func;
} RaiseReent;
extern s32 init_signal_r();
extern s32 libc_getpid_r(void *);
extern s32 libc_kill_r(s32 *, s32, s32);
/* Delivers signal sig. A handler of 0 sends the signal to the process, 1 ignores it, -1 is an
   error, and any other handler is reset and then called. Returns non-zero on error. */
s32 libc_raise_r(void *reent_ptr, s32 sig) {
    RaiseReent *reent = reent_ptr;
    SigFn_11B168 handler;
    if (sig < 0 || sig >= 32) {
        reent->err = 22;
        return -1;
    }
    if (reent->sig_func == 0) {
        if (init_signal_r(reent)) {
            return -1;
        }
    }
    handler = reent->sig_func[sig];
    if (handler == (SigFn_11B168)0) {
        return libc_kill_r((s32 *)reent, libc_getpid_r(reent), sig);
    } else if (handler == (SigFn_11B168)1) {
        return 0;
    } else if (handler == (SigFn_11B168)-1) {
        reent->err = 22;
        return 1;
    } else {
        reent->sig_func[sig] = (SigFn_11B168)0;
        handler(sig);
        return 0;
    }
}
/* localdecomp:end func_0011B168 */

/* localdecomp:start func_0011B240 */
extern s32 libc_raise_r(void *, s32);
/* Raises signal sig in the current reentrancy structure. */
void libc_raise(s32 sig) {
    libc_raise_r(libc_impure_ptr[0], sig);
}
/* localdecomp:end func_0011B240 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011B260);

/* localdecomp:start func_0011B270 */
extern s32 libc_glue_kill(s32, s32);
/* Sends signal sig to process pid. If the call fails and sets an error number, copies it into
   reent. */
s32 libc_kill_r(s32 *reent, s32 pid, s32 sig) {
    s32 result;
    libc_errno[0] = 0;
    result = libc_glue_kill(pid, sig);
    if (result == -1 && libc_errno[0] != 0) {
        *reent = libc_errno[0];
    }
    return result;
}
/* localdecomp:end func_0011B270 */

/* localdecomp:start func_0011B2D0 */
extern s32 libc_glue_getpid(void);
/* Returns the current process id. The argument is unused. */
s32 libc_getpid_r(void *reent)
{
    return libc_glue_getpid();
}
/* localdecomp:end func_0011B2D0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011B2E4);
