#include "common.h"

/* localdecomp:start func_L39_00644878 */
#include "vu0.h"
typedef int u128_00644878 __attribute__((mode(TI)));

extern u8 D_L39_004997E0[];
extern void func_0038D590(void *, void *);
extern void func_L01_00448E10(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C48A8(void *, void *);
extern f32 func_L39_00644820(void *a0, f32 *a, f32 *b);

typedef struct {
    u128_00644878 row[3];
} M_00644878;

typedef struct {
    u8 pad0[0x2040];
    M_00644878 ring[16];
} G_00644878;

/* Smooths a held item's orientation: pushes attach_matrix into a 16-entry history at +0x2040
   and, when apply is set, writes to the moby's angles the average of the last few entries,
   leaving out outliers. The number of entries eases towards 5 or 11. */
void func_L39_00644878(u8 *hero, u8 *item, void *attach_matrix, s32 apply)
{
    u128_00644878 sum_rows[4];
    u32 buf[2];
    f32 difference[16];
    u8 *p;
    s32 x;
    s32 window;
    s32 i, j;
    s32 outlier_count;
    s32 used_count;
    f32 max_difference;
    long t;

    func_0038D590(hero + 0x2040 + *(s32 *)(hero + 0x2350) * 0x30, attach_matrix);
    func_L01_00448E10(hero + 0x2040 + *(s32 *)(hero + 0x2350) * 0x30);
    *(s32 *)(hero + 0x2350) = (*(s32 *)(hero + 0x2350) + 1) % 16;
    *(s32 *)(hero + 0x2354) += 1;
    if (*(s32 *)(hero + 0x2354) > 16) {
        *(s32 *)(hero + 0x2354) = 16;
    }
    if (apply == 0) {
        return;
    }
    for (j = 0; j < 3; j++) {
        qzero(&sum_rows[j]);
    }
    p = hero + 0x19E4;
    x = 0;
    t = *p;
    if (t != 0) {
        s32 m;
        s32 kk;
        s32 nn = *p;
        u8 *b;
        s32 q;
        m = nn + 1;
        kk = ((s32)p - nn) & 7;
        b = (u8 *)buf;
        for (q = 0; q < 40; q += 5) {
            *b++ = D_L39_004997E0[m + ((kk + q) & 7) * 255];
        }
        buf[0] ^= (u32)p;
        buf[1] ^= buf[0];
        x = buf[1];
    }
    if ((x ^ 2) == 0) {
        *(s32 *)(hero + 0x24B4) = 5;
    } else {
        *(s32 *)(hero + 0x24B4) = 11;
    }
    if (*(s32 *)(hero + 0x24B4) > *(s32 *)(hero + 0x24B0)) {
        *(s32 *)(hero + 0x24B0) = *(s32 *)(hero + 0x24B0) + 1;
    } else if (*(s32 *)(hero + 0x24B4) < *(s32 *)(hero + 0x24B0)) {
        *(s32 *)(hero + 0x24B0) = *(s32 *)(hero + 0x24B0) - 1;
    }
    window = *(s32 *)(hero + 0x24B0);
    if (window < 2) {
        window = 2;
    }
    if (hero[0x1A07] != 0 && *(s32 *)(hero + 0x30C) < 8) {
        if (window > 3) {
            window = 3;
        }
    }
    if (*(s32 *)(hero + 0x2354) < window) {
        return;
    }
    outlier_count = 0;
    for (i = 0; i < window; i++) {
        s32 r = (*(s32 *)(hero + 0x2350) + 15 - i) % 16;
        for (j = 0; j < window; j++) {
            if (i != j) {
                s32 r2 = (*(s32 *)(hero + 0x2350) + 15 - j) % 16;
                difference[i] += func_L39_00644820(hero, (f32 *)&((G_00644878 *)hero)->ring[r], (f32 *)&((G_00644878 *)hero)->ring[r2]);
            }
        }
    }
    max_difference = 0.0f;
    for (i = 0; i < window; i++) {
        if (max_difference < difference[i]) {
            max_difference = difference[i];
        }
    }
    for (i = 0; i < window; i++) {
        if (max_difference * 0.2f < difference[i]) {
            outlier_count++;
        }
    }
    used_count = 0;
    for (i = 0; i < window; i++) {
        if (!(max_difference * 0.2f < difference[i]) || outlier_count <= 0 || outlier_count >= 3) {
            s32 r = (*(s32 *)(hero + 0x2350) + 15 - i) % 16;
            used_count++;
            for (j = 0; j < 3; j++) {
                vec_add_ab(&sum_rows[j], &sum_rows[j], &((G_00644878 *)hero)->ring[r].row[j]);
            }
        }
    }
    for (j = 0; j < 3; j++) {
        func_0038CE20(&sum_rows[j], &sum_rows[j], 1.0f / (f32)used_count);
    }
    func_003C48A8(sum_rows, item + 0xF0);
}
/* localdecomp:end func_L39_00644878 */
