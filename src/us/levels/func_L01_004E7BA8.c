/* NTSC-U counterpart of func_L01_004EB978 (src/levels/shared/L01_004E8EE0.c). */
#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
#include "vu0.h"
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];

/* localdecomp:start func_L01_004E7BA8 */
#include "vu0.h"
typedef struct { Vec4 row[3]; } HandMtx_004EB978;
typedef struct {
    u8 pad0[0x1D8];
    s32 state_timer;
    u8 pad1DC[0x16E0 - 0x1DC];
    HandMtx_004EB978 history[16];
    u8 pad19E0[0x25C4 - 0x19E0];
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[0x26FC - 0x25EA];
    s32 history_next;
    s32 history_count;
    s32 smoothing;
} H_004EB978;
extern u8 D_001A4BE0[];
/* level data read through $gp: 0x1DBD34 in level 01, elsewhere in some levels (0x1DBC74 in 19) */
__asm__(".extern D_L01_001DBD74, 4");
extern s32 D_L01_001DBD74;
extern void func_00388E58(void *, void *);
extern void func_L01_00445CD8(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_L01_004E7B48(f32 a[][4], f32 b[][4]);
extern void func_003BF360(Vec4 *, Vec4 *);
/* hero_hand_smooth: keeps the last 16 hand matrices (history_next, history_count) and, when enabled,
 * sets the held object's matrix (self + 0xF0) to the average of the last n (2 to 7, 3 while firing
 * early): each scored by its summed difference from the others, the outliers left out when only one
 * or two stand out. */
void func_L01_004E7BA8(u8 *self, void *matrix, s32 enabled) {
    Vec4 sum[4];
    f32 scores[16]; /* never cleared, as in retail */
    s32 i, j, k, n;
    s32 good, used;
    f32 best;

    func_00388E58(&((H_004EB978 *)D_001A4BE0)->history[((H_004EB978 *)D_001A4BE0)->history_next], matrix);
    func_L01_00445CD8(&((H_004EB978 *)D_001A4BE0)->history[((H_004EB978 *)D_001A4BE0)->history_next]);
    ((H_004EB978 *)D_001A4BE0)->history_next = (((H_004EB978 *)D_001A4BE0)->history_next + 1) % 16;
    ((H_004EB978 *)D_001A4BE0)->history_count++;
    if (((H_004EB978 *)D_001A4BE0)->history_count > 16) {
        ((H_004EB978 *)D_001A4BE0)->history_count = 16;
    }
    if (!enabled) return;
    for (k = 2; k >= 0; k--) qzero(&sum[k]);
    if (((H_004EB978 *)D_001A4BE0)->state == 2) D_L01_001DBD74 = 5;
    else D_L01_001DBD74 = 7;
    if (((H_004EB978 *)D_001A4BE0)->smoothing < D_L01_001DBD74) ((H_004EB978 *)D_001A4BE0)->smoothing++;
    else if (((H_004EB978 *)D_001A4BE0)->smoothing > D_L01_001DBD74) ((H_004EB978 *)D_001A4BE0)->smoothing--;
    n = ((H_004EB978 *)D_001A4BE0)->smoothing;
    if (n < 2) n = 2;
    if (((H_004EB978 *)D_001A4BE0)->firing && ((H_004EB978 *)D_001A4BE0)->state_timer < 10 && n > 3) n = 3;
    if (((H_004EB978 *)D_001A4BE0)->history_count < n) return;
    good = 0;
    for (i = 0; i < n; i++) {
        s32 back = i - 15;
        s32 row = (((H_004EB978 *)D_001A4BE0)->history_next - back) % 16;
        for (j = 0; j < n; j++) {
            if (i != j) {
                s32 back2 = j - 15;
                s32 other = (((H_004EB978 *)D_001A4BE0)->history_next - back2) % 16;
                scores[i] += func_L01_004E7B48((f32 (*)[4])&((H_004EB978 *)D_001A4BE0)->history[row], (f32 (*)[4])&((H_004EB978 *)D_001A4BE0)->history[other]);
            }
        }
    }
    best = 0.0f;
    for (i = 0; i < n; i++) if (scores[i] > best) best = scores[i];
    for (i = 0; i < n; i++) if (scores[i] > best * 0.2f) good++;
    used = 0;
    for (i = 0; i < n; i++) {
        if (!(scores[i] > best * 0.2f && good > 0 && good < 3)) {
            s32 back = i - 15;
            s32 row = (((H_004EB978 *)D_001A4BE0)->history_next - back) % 16;
            used++;
            for (k = 0; k < 3; k++) {
                vec_add_ab(&sum[k], &sum[k], &((H_004EB978 *)D_001A4BE0)->history[row].row[k]);
            }
        }
    }
    for (k = 0; k < 3; k++) func_003886E8(&sum[k], &sum[k], 1.0f / (f32)used);
    func_003BF360(sum, (Vec4 *)(self + 0xF0));
}
/* localdecomp:end func_L01_004E7BA8 */
