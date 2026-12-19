#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011E788 */
typedef s32 cmp_t_11E788(const void *, const void *);

static __inline__ void swapfunc_11E788(char *a, char *b, s32 n, s32 swaptype)
{
    if (swaptype <= 1) {
        long i = n / sizeof(long);
        long *pi = (long *)a;
        long *pj = (long *)b;
        do {
            long t = *pi;
            *pi++ = *pj;
            *pj++ = t;
        } while (--i > 0);
    } else {
        long i = n / sizeof(char);
        char *pi = (char *)a;
        char *pj = (char *)b;
        do {
            char t = *pi;
            *pi++ = *pj;
            *pj++ = t;
        } while (--i > 0);
    }
}

static __inline__ char *med3_11E788(char *a, char *b, char *c, cmp_t_11E788 *cmp)
{
    return cmp(a, b) < 0 ?
           (cmp(b, c) < 0 ? b : (cmp(a, c) < 0 ? c : a))
          : (cmp(b, c) > 0 ? b : (cmp(a, c) < 0 ? a : c));
}

void func_0011E788(void *a, u32 n, u32 es, cmp_t_11E788 *cmp)
{
    char *pa, *pb, *pc, *pd, *pl, *pm, *pn;
    s32 d, r, swaptype, swap_cnt;

loop:
    swaptype = ((char *)a - (char *)0) % sizeof(long) || es % sizeof(long) ? 2 : es == sizeof(long) ? 0 : 1;
    swap_cnt = 0;
    if (n < 7) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es)
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es)
                if (swaptype == 0) {
                    long t = *(long *)(pl);
                    *(long *)(pl) = *(long *)(pl - es);
                    *(long *)(pl - es) = t;
                } else
                    swapfunc_11E788(pl, pl - es, es, swaptype);
        return;
    }
    pm = (char *)a + (n / 2) * es;
    if (n > 7) {
        pl = a;
        pn = (char *)a + (n - 1) * es;
        if (n > 40) {
            d = (n / 8) * es;
            pl = med3_11E788(pl, pl + d, pl + 2 * d, cmp);
            pm = med3_11E788(pm - d, pm, pm + d, cmp);
            pn = med3_11E788(pn - 2 * d, pn - d, pn, cmp);
        }
        pm = med3_11E788(pl, pm, pn, cmp);
    }
    if (swaptype == 0) {
        long t = *(long *)(a);
        *(long *)(a) = *(long *)(pm);
        *(long *)(pm) = t;
    } else
        swapfunc_11E788(a, pm, es, swaptype);
    pa = pb = (char *)a + es;

    pc = pd = (char *)a + (n - 1) * es;
    for (;;) {
        while (pb <= pc && (r = cmp(pb, a)) <= 0) {
            if (r == 0) {
                swap_cnt = 1;
                if (swaptype == 0) {
                    long t = *(long *)(pa);
                    *(long *)(pa) = *(long *)(pb);
                    *(long *)(pb) = t;
                } else
                    swapfunc_11E788(pa, pb, es, swaptype);
                pa += es;
            }
            pb += es;
        }
        while (pb <= pc && (r = cmp(pc, a)) >= 0) {
            if (r == 0) {
                swap_cnt = 1;
                if (swaptype == 0) {
                    long t = *(long *)(pc);
                    *(long *)(pc) = *(long *)(pd);
                    *(long *)(pd) = t;
                } else
                    swapfunc_11E788(pc, pd, es, swaptype);
                pd -= es;
            }
            pc -= es;
        }
        if (pb > pc)
            break;
        if (swaptype == 0) {
            long t = *(long *)(pb);
            *(long *)(pb) = *(long *)(pc);
            *(long *)(pc) = t;
        } else
            swapfunc_11E788(pb, pc, es, swaptype);
        swap_cnt = 1;
        pb += es;
        pc -= es;
    }
    if (swap_cnt == 0) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es)
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es)
                if (swaptype == 0) {
                    long t = *(long *)(pl);
                    *(long *)(pl) = *(long *)(pl - es);
                    *(long *)(pl - es) = t;
                } else
                    swapfunc_11E788(pl, pl - es, es, swaptype);
        return;
    }

    pn = (char *)a + n * es;
    r = (pa - (char *)a) < (pb - pa) ? pa - (char *)a : pb - pa;
    if (r > 0)
        swapfunc_11E788(a, pb - r, r, swaptype);
    r = (pd - pc) < (pn - pd - es) ? pd - pc : pn - pd - es;
    if (r > 0)
        swapfunc_11E788(pb, pn - r, r, swaptype);
    if ((r = pb - pa) > es)
        func_0011E788(a, r / es, es, cmp);
    if ((r = pd - pc) > es) {
        a = pn - r;
        n = r / es;
        goto loop;
    }
}
/* localdecomp:end func_0011E788 */
TEXT_FILL(1);
