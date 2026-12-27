#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_004DC870 */
extern s32 D_L01_001DFBC0_004DC870_001DFB40;
extern s32 D_L01_001DFBC0_004DC870;
__asm__(".extern D_L01_001DFBC0_004DC870, 4");
/* Schedules the hero's blink: when not blinking and the scheduled frame has passed, starts one
   and sets the next 20 frames plus two random delays ahead (30 frames ahead when no delay range
   is set). */
void hero_blink_timer_us(void) {
    extern s32 rand_below_us(s32);
    s32 a, b;
    struct Hero *h=&hero_us;
    if (h->blink_frame==0) {
        s32 range=h->blink_delay_range;
        s32 now=D_L01_001DFBC0_004DC870;
        if (range==0) {
            h->next_blink_frame=D_L01_001DFBC0_004DC870_001DFB40+30;
        } else if (h->next_blink_frame<now) {
            h->blink_frame=1;
            a=rand_below_us(h->blink_delay_range);
            b=rand_below_us(h->blink_delay_range);
            h->next_blink_frame=(s32)((long)D_L01_001DFBC0_004DC870_001DFB40 + (s32)(a+20)) + b;
        }
    }
}
/* localdecomp:end func_L01_004DC870 */
