#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */
extern void libc_raise(s32);
extern void program_terminate(s32);

typedef struct AssertReent {
    u8 pad0[0xC];
    void *err;
} AssertReent;
extern void *libc_impure_ptr[];
extern char libc_assert_format[];
extern s32 libc_fprintf(void *, char *, ...);
extern void libc_abort(void);

typedef struct AtexitBlock {
    struct AtexitBlock *next;
    s32 ind;
    void (*fns[32])(void);
} AtexitBlock;
typedef struct {
    u8 pad148[0x148];
    AtexitBlock *atexit;
    AtexitBlock atexit0;
} AtexitReent;
extern void *libc_impure_ptr[];
extern void *libc_malloc(u32);

extern long libc_strtol(s32, s32, s32);

extern s32 func_0011A160();

typedef struct Bigint {
    struct Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint;
extern s32 libc_bigint_compare(Bigint *, Bigint *);

/* declarations of 118660.c's earlier functions */
/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */

extern void *libc_impure_ptr[];

/* localdecomp:start func_00118670 */
typedef struct ExitReent {
    u8 pad0[0x3C];
    void (*cleanup)(struct ExitReent *);
    u8 pad40[0x148 - 0x40];
    AtexitBlock *atexit;
} ExitReent;

/* exit */
void libc_exit(s32 code)
{
    register AtexitBlock *p;
    register s32 n;

    for (p = ((ExitReent *)libc_impure_ptr[0])->atexit; p; p = p->next)
        for (n = p->ind; --n >= 0;)
            (*p->fns[n])();
    if (((ExitReent *)libc_impure_ptr[0])->cleanup)
        (*((ExitReent *)libc_impure_ptr[0])->cleanup)((ExitReent *)libc_impure_ptr[0]);
    program_terminate(code);
}
/* localdecomp:end func_00118670 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011871C);
