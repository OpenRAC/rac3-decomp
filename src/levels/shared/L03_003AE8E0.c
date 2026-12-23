#include "common.h"

/* localdecomp:start func_L03_003AE8E0 */
extern s32 func_00381FF0(s32);
typedef struct { char b[28]; } B28_3AE8E0;
extern B28_3AE8E0 D_L03_001DE7B0;
extern void func_003AF408(void *buf, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern void func_003A9440(s32, unsigned long);
extern void func_0038E138(void);

/* Draw callback that draws text 0x16C3 in the box described by D_L03_001DE7B0. */
void func_L03_003AE8E0(void) {
    B28_3AE8E0 box = D_L03_001DE7B0;
    s32 text = func_00381FF0(0x16C3);
    func_003AF408(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
    func_003A9440(0x47, 0x5360B);
    func_0038E138();
}
/* localdecomp:end func_L03_003AE8E0 */
