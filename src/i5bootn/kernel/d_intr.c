#include "common.h"
#include "names/i5bootn.h"
#include "names/variants/i5bootn/kernel/d_intr.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 8010A8.c's earlier functions (tools/port_from_us.py) */
extern int get_memory_size_i5bootn(void);
extern void init_tlb_i5bootn(void);
extern void func_00801138(void);
extern int func_008014A0(int);
typedef int (*putc_fn_8015A0)(void *, int *, int);
extern int kprintf_bounded_i5bootn_008015A0(void *, void *, int *, const char *, ...);
extern int func_00801510_008015A0(unsigned long);
typedef int (*putc_fn_801778)(void *, int *, int);
typedef char *va_list_801778;
extern int kprintf_print_double(putc_fn_801778, void *, int *, double);
#define VA_ARG_801778(ap, T) (*(T *)((ap += 8) - 8))
#define ISDIGIT_801778(c) ((unsigned)((unsigned char)(c) - '0') < 10)

/* localdecomp:start func_00802490 */
extern void func_008014D8(int);
int kprintf_serial_putc_i5bootn(void *ctx, int unused, int c) {
    if (c) func_008014D8(c);
    return 1;
}
/* localdecomp:end func_00802490 */

/* localdecomp:start func_008024B8 */
/* Sony 2.9-ee library code: varargs wrapper around the printf core (`kprintf_core_i5bootn`) that
   takes the space left from *p and subtracts what was written. va_start is written out the
   way GCC 2.95's va-mips.h does it for EABI single-float with 64-bit registers. */
typedef int (*putc_fn_8024B8)(void *, unsigned int *, int);
typedef char *va_list_8024B8;
extern int kprintf_core_i5bootn_008024B8(putc_fn_8024B8, void *, unsigned int, const char *, va_list_8024B8);
int kprintf_bounded_i5bootn(putc_fn_8024B8 out, void *ctx, unsigned int *p, const char *fmt, ...) {
    va_list_8024B8 ap;
    int n;
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    n = kprintf_core_i5bootn_008024B8(out, ctx, *p, fmt, ap);
    *p -= n;
    return n;
}
/* localdecomp:end func_008024B8 */

/* localdecomp:start func_00802508 */
/* Sony 2.9-ee library code: printf to the SIO console, through the printf core with
   `kprintf_serial_putc_i5bootn` as the output callback and no size limit. va_start as in `kprintf_bounded_i5bootn`. */
typedef int (*putc_fn_802508)(void *, unsigned int *, int);
typedef char *va_list_802508;
extern int func_00802588(void);
extern void enable_interrupts_i5bootn(void);
extern int kprintf_core_i5bootn_00802508(putc_fn_802508, void *, unsigned int, const char *, va_list_802508);
void kprintf_i5bootn(const char *fmt, ...) {
    int ctx = 0;
    int r;
    va_list_802508 ap;
    r = func_00802588();
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    kprintf_core_i5bootn_00802508((putc_fn_802508)kprintf_serial_putc_i5bootn, &ctx, (unsigned int)-1, fmt, ap);
    if (r)
        enable_interrupts_i5bootn();
}
/* localdecomp:end func_00802508 */

ASM_FUNC("asm/i5bootn/handwritten", func_00802588);

ASM_FUNC("asm/i5bootn/handwritten", func_008025D8);

LINKER_REMNANT("asm/i5bootn/remnants", func_008025F0);
