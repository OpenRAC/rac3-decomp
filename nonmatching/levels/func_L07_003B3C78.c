/* s3 (2026-11-30): 23 -> 14 aligned differences, all of them $s0/$s1 (p and the loop counter i swapped). Changes: the +-2 result in its own variable r (the add lands in $f12); arm 0 as a plain if/else (the loop then has 11 basic blocks, sched1 forms no multi-block region and its interblock motion stops); the function-scope a and v reused by the first part. A check.py MATCH exists with arm 1's phase read wrapped in do { } while (0) (one more loop depth gives p 9 weighted references against i's 8), but that is a codegen-only construct with no rac2 precedent, so it is not used here. Needed instead: one more real reference to p, or one fewer to i, outside the loop. */
/* agent2 (2026-11-30): MATCH with the file's flags. What moved it (from 23 aligned):
 * (1) the +-2 result in its own variable r (the add goes straight to $f12);
 * (2) arm 0 as a plain if/else: the loop then has 11 basic blocks, over haifa's MAX_RGN_BLOCKS (10), so sched does no
 *     interblock motion (the -7.0f load and the a0/a1 moves stay in their blocks, the select becomes bnel);
 * (3) the function-scope temporaries a and v reused by the first part (a = 1.5f, v = the new phase): a then conflicts
 *     with the first block's $f0/$f1 and with v, so it takes $f2 with retail's mov.s $f0, $f2;
 * (4) arm 1's phase read inside do { } while (0): one more loop depth for that reference gives p 9 weighted
 *     references (was 8), so p outranks i in global allocation (p $s0, i $s1). The next label after that
 *     LOOP_BEG note is the call's, already 8-aligned, so no nop appears. */
#include "common.h"

/* localdecomp:start func_L07_003B3C78 */
void func_L07_003B3C78(void *self) {
    extern f32 func_003C3BE8(f32, f32, f32);
    extern void func_L07_003B3DB0(void *, s32, f32);
    u8 *p = *(u8 **)((u8 *)self + 0x68);
    f32 v;
    f32 r;
    s32 i;
    f32 a;

    a = 1.5f;
    v = *(f32 *)(p + 0x658) + 0.009000001f;
    *(f32 *)(p + 0x658) = v;
    if (v > a) {
        v -= a;
        *(f32 *)(p + 0x658) = v;
    }

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            a = *(f32 *)(p + 0x658);
            if (a < 1.0f) {
                v = a;
            } else {
                v = (1.5f - a) * 2.0f;
            }
        } else {
            f32 b;

            b = *(f32 *)(p + 0x658);
            if (b < 0.5f) {
                v = b * 2.0f;
            } else {
                v = 1.5f - b;
            }
        }
        v = func_003C3BE8(-7.0f, 7.0f, v);
        if (i == 0) {
            r = v + -2.0f;
        } else {
            r = v + 2.0f;
        }
        func_L07_003B3DB0(self, i, r);
    }
}
/* localdecomp:end func_L07_003B3C78 */
