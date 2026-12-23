#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004E0580 (src/levels/shared/L01_004DF428.c). */
#include "common.h"
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
#include "vu0.h"
extern HeroBlock hero_us;
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_004DC870 */
typedef struct { u8 pad[0x1160]; s32 blink, next, range; } HeroBlinkTimer;
extern s32 D_L01_001DFBC0_004DC870_001DFB40;
extern s32 D_L01_001DFBC0_004DC870;
__asm__(".extern D_L01_001DFBC0_004DC870, 4");
void hero_blink_timer_us(void) {
    extern s32 func_0037E1D8(s32);
    s32 a, b;
    HeroBlinkTimer *h=(HeroBlinkTimer *)&hero_us;
    if (h->blink==0) {
        s32 range=h->range;
        s32 now=D_L01_001DFBC0_004DC870;
        if (range==0) {
            h->next=D_L01_001DFBC0_004DC870_001DFB40+30;
        } else if (h->next<now) {
            h->blink=1;
            a=func_0037E1D8(h->range);
            b=func_0037E1D8(h->range);
            h->next=(s32)((long)D_L01_001DFBC0_004DC870_001DFB40 + (s32)((u32)a+20)) + b;
        }
    }
}
/* localdecomp:end func_L01_004DC870 */
