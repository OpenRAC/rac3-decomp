#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_timer_start.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerMoby;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} MobyWalker;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_0045C1D0 */
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40_0045C1D0, 16");
extern f32 walker_timer_total_0045C1D0;
extern s32 D_L01_001D7DD8_0045C1D0;
extern s32 walker_timer_count_0045C1D0;
extern f32 D_L01_001D7DE0_0045C1D0;
/* Starts timing a walker update on EE timer 0; on a new game frame it first stores the previous
   frame's average time. */
void walker_timer_start(void) {
    if (D_L01_001D7DD8_0045C1D0 != frame_counter) {
        if (walker_timer_count_0045C1D0 != 0) {
            D_L01_001D7DE0_0045C1D0 = walker_timer_total_0045C1D0 / walker_timer_count_0045C1D0;
        } else {
            D_L01_001D7DE0_0045C1D0 = 0;
        }
        walker_timer_count_0045C1D0 = 0;
        D_L01_001D7DD8_0045C1D0 = frame_counter;
        walker_timer_total_0045C1D0 = 0;
    }
    *(volatile u32 *)0x10000010 = 0x81;
    *(volatile u32 *)0x10000000 = 0;
}
/* localdecomp:end func_L01_0045C1D0 */

/* localdecomp:start func_L01_0045C240 */
extern s32 walker_timer_count;
extern f32 walker_timer_total;
/* Adds the time on EE timer 0 to this frame's walker total and counts the update. */
void walker_timer_stop(void) {
    walker_timer_count++;
    walker_timer_total += (f32)*(volatile u32 *)0x10000000;
}
/* localdecomp:end func_L01_0045C240 */

LINKER_REMNANT("asm/levels", func_L01_0045C298);
