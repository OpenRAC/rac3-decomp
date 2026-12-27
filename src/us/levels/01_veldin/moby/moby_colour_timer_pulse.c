#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003AC950 */
extern s32 D_L01_001DE4E0;
__asm__(".extern D_L01_001DE4E0, 4");
extern s32 D_L01_001DE4F0;
__asm__(".extern D_L01_001DE4F0, 4");
extern s32 D_L01_001DE4F4;
__asm__(".extern D_L01_001DE4F4, 4");
extern s32 timer_tick_us(void *);
extern void class_sound_play(s32, s32, void *, s32);
extern s32 colour_lerp_us(s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} MobyColourTimerPulseData;


/* Counts down the moby's timer; when it runs out, reloads the timer and plays a class sound. Then
 * sets the moby's colour (offset 0x78) by blending two colours with the timer's fraction. */
void moby_colour_timer_pulse_us(struct Moby *a0) {
    u8 *p = a0->pvar;
    if (timer_tick_us(p + 0x10)) {
        ((MobyColourTimerPulseData *)p)->unk_10 = D_L01_001DE4E0;
        class_sound_play(0, 0, a0, 0x1960);
    }
    a0->glow_color = colour_lerp_us(D_L01_001DE4F0, D_L01_001DE4F4,
                                        (f32)((MobyColourTimerPulseData *)p)->unk_10 / (f32)D_L01_001DE4E0);
}
/* localdecomp:end func_L01_003AC950 */
