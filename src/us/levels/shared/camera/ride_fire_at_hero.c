/* NTSC-U counterpart of func_L01_003D2A18 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"


/* localdecomp:start func_L01_003D1068 */
extern s32 D_001A71A0 __attribute__((section(".data")));
typedef struct {
    u8 pad0[0x30];
    f32 t;              /* 0x30 */
    u8 pad1[4];         /* 0x34 */
    s32 sel;            /* 0x38 */
    u8 pad2[0xB4];      /* 0x3C */
    f32 times[4];       /* 0xF0 */
    s32 values[4];      /* 0x100 */
} S_003D2A18;

void func_L01_003D1068(void *obj, void *sv) {
    S_003D2A18 *s = sv;
    extern s32 func_00388398(s32 *);
    s32 i;

    if (s->sel == 0) {
        if (s->t < s->times[0]) return;
        if (s->times[3] < s->t) return;
    } else if (!func_00388398(&s->sel)) {
        return;
    }
    func_L01_003D0C28(obj, (u8 *)s, (void *)D_001A71A0);
    for (i = 1; i < 4; i++) {
        if (s->t < s->times[i]) {
            f32 lower = s->times[i - 1];
            s32 base = s->values[i - 1];
            s32 delta = s->values[i] - base;
            s32 value = (s32)((f32)delta * ((s->t - lower) / (s->times[i] - lower))) + base;
            s->sel = (value);
            break;
        }
    }
}
/* localdecomp:end func_L01_003D1068 */
