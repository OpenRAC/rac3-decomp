#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004EB978 (src/levels/shared/L01_004E8EE0.c). */
#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
#include "vu0.h"
#include "vu0.h"
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
#include "vu0.h"
extern u8 hero_us[];
extern u8 hero_us[];
#include "vu0.h"
extern u8 hero_us[];
extern u8 hero_us[];

/* localdecomp:start func_L01_004E7BA8 */
#include "vu0.h"
typedef struct { Vec4 row[3]; } HeroHandMatrix;
typedef struct {
    u8 pad0[0x1D8];
    s32 state_timer;
    u8 pad1DC[0x16E0 - 0x1DC];
    HeroHandMatrix history[16];
    u8 pad19E0[0x25C4 - 0x19E0];
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[0x26FC - 0x25EA];
    s32 history_next;
    s32 history_count;
    s32 smoothing;
} HeroHandSmoothing;
extern u8 hero_us[];
/* level data read through $gp: 0x1DBD34 in level 01, elsewhere in some levels (0x1DBC74 in 19) */
__asm__(".extern D_L01_001DBD74, 4");
extern s32 D_L01_001DBD74;
extern void func_00388E58(void *, void *);
extern void mat3_normalize_columns(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 mat3_abs_difference(f32 a[][4], f32 b[][4]);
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

    func_00388E58(&((HeroHandSmoothing *)hero_us)->history[((HeroHandSmoothing *)hero_us)->history_next], matrix);
    mat3_normalize_columns(&((HeroHandSmoothing *)hero_us)->history[((HeroHandSmoothing *)hero_us)->history_next]);
    ((HeroHandSmoothing *)hero_us)->history_next = (((HeroHandSmoothing *)hero_us)->history_next + 1) % 16;
    ((HeroHandSmoothing *)hero_us)->history_count++;
    if (((HeroHandSmoothing *)hero_us)->history_count > 16) {
        ((HeroHandSmoothing *)hero_us)->history_count = 16;
    }
    if (!enabled) return;
    for (k = 2; k >= 0; k--) qzero(&sum[k]);
    if (((HeroHandSmoothing *)hero_us)->state == 2) D_L01_001DBD74 = 5;
    else D_L01_001DBD74 = 7;
    if (((HeroHandSmoothing *)hero_us)->smoothing < D_L01_001DBD74) ((HeroHandSmoothing *)hero_us)->smoothing++;
    else if (((HeroHandSmoothing *)hero_us)->smoothing > D_L01_001DBD74) ((HeroHandSmoothing *)hero_us)->smoothing--;
    n = ((HeroHandSmoothing *)hero_us)->smoothing;
    if (n < 2) n = 2;
    if (((HeroHandSmoothing *)hero_us)->firing && ((HeroHandSmoothing *)hero_us)->state_timer < 10 && n > 3) n = 3;
    if (((HeroHandSmoothing *)hero_us)->history_count < n) return;
    good = 0;
    for (i = 0; i < n; i++) {
        s32 back = i - 15;
        s32 row = (((HeroHandSmoothing *)hero_us)->history_next - back) % 16;
        for (j = 0; j < n; j++) {
            if (i != j) {
                s32 back2 = j - 15;
                s32 other = (((HeroHandSmoothing *)hero_us)->history_next - back2) % 16;
                scores[i] += mat3_abs_difference((f32 (*)[4])&((HeroHandSmoothing *)hero_us)->history[row], (f32 (*)[4])&((HeroHandSmoothing *)hero_us)->history[other]);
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
            s32 row = (((HeroHandSmoothing *)hero_us)->history_next - back) % 16;
            used++;
            for (k = 0; k < 3; k++) {
                vec_add_ab(&sum[k], &sum[k], &((HeroHandSmoothing *)hero_us)->history[row].row[k]);
            }
        }
    }
    for (k = 0; k < 3; k++) func_003886E8(&sum[k], &sum[k], 1.0f / (f32)used);
    func_003BF360(sum, (Vec4 *)(self + 0xF0));
}
/* localdecomp:end func_L01_004E7BA8 */
