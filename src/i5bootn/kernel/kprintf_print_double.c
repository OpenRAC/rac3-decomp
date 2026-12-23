#include "common.h"
#include "names/i5bootn.h"
#include "names/variants/i5bootn/kernel/kprintf_print_double.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 8010A8.c's earlier functions (tools/port_from_us.py) */
extern int get_memory_size_i5bootn(void);
extern void init_tlb_i5bootn(void);
extern void func_00801138(void);
extern int func_008014A0(int);

/* localdecomp:start func_008015A0 */
typedef int (*putc_fn_8015A0)(void *, int *, int);
extern int kprintf_bounded_i5bootn(void *, void *, int *, const char *, ...);
extern int func_00801510_008015A0(unsigned long);
int kprintf_print_double(putc_fn_8015A0 out, void *ctx, int *n, double x) {
    int count = 0;
    int e = 0;
    int m;
    if (*n == 0) return 0;
    if (x < 0.0) {
        x = -x;
        count = 1;
        out(ctx, n, '-');
        (*n)--;
    }
    if (x < 0.1) {
        while (x < 0.1) {
            x = x * 10.0;
            e--;
        }
    } else if (x >= 1.0) {
        while (x >= 1.0) {
            x = x / 10.0;
            e++;
        }
    }
    m = func_00801510_008015A0((unsigned long)(x * 1000000.0));
    count += kprintf_bounded_i5bootn(out, ctx, n, "0.%d", m);
    if (e >= 0)
        count += kprintf_bounded_i5bootn(out, ctx, n, "e+%d", e);
    else
        count += kprintf_bounded_i5bootn(out, ctx, n, "e%d", e);
    return count;
}
/* localdecomp:end func_008015A0 */
