#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_003020C0 */
extern void func_003C5278(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern u8 D_001A4CC0[];
/* Returns 1 when nothing blocks the line from just below the moby to the hero point at
   D_001A4CC0. */
s32 func_L01_003020C0(u8 *moby) {
    u128_t from;
    from = *(u128_t *)(moby + 16);
    func_003C5278(moby + 16, &from, &from, -0.5f);
    return func_003D3CB0(&from, D_001A4CC0, 18, 0, 0) == 0;
}
/* localdecomp:end func_L01_003020C0 */
