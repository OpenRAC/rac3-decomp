#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"

/* declared by functions of L21_003A3BA0.c, which this file was cut from */
extern s32 timer_tick(void *);
extern s32 rand_below(s32 a0);

/* localdecomp:start func_L21_003A43E8 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_003A2A78.c */
extern s32 obani_float_lamp_last_frame;
__asm__(".extern D_L21_001DE0E4, 4");
extern s32 level_frame_counter_obani_draco;
extern s32 obani_float_lamp_palette[2];
__asm__(".extern D_L21_001DE0E8, 16");
extern s32 obani_float_lamp_timers[2];
__asm__(".extern D_L21_001E0FD0, 16");
extern s32 obani_float_lamp_target_colours[2];
__asm__(".extern D_L21_001E0FE0, 16");
extern s32 obani_float_lamp_colours[2];
__asm__(".extern D_L21_001E0FF0, 16");
extern s32 timer_tick(void *);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern s32 colour_lerp(f32, s32, s32);

/* Once per frame, updates three shared blinking colors, each with its own random timer, and
   gives the moby the one chosen by pvars +0x50. */
void obani_float_lamp_blink(u8 *moby, u8 *pvars) {
    s32 i;

    if (obani_float_lamp_last_frame != level_frame_counter_obani_draco) {
        for (i = 0; i < 3; i++) {
            if (timer_tick(&obani_float_lamp_timers[i]) != 0) {
                obani_float_lamp_timers[i] = rand_int(83, 167);
                obani_float_lamp_target_colours[i] = obani_float_lamp_palette[rand_below(4)];
            }
            obani_float_lamp_colours[i] = colour_lerp(0.020400047f, obani_float_lamp_colours[i], obani_float_lamp_target_colours[i]);
        }
        obani_float_lamp_last_frame = level_frame_counter_obani_draco;
    }
    *(s32 *)(moby + 0x78) = obani_float_lamp_colours[*(s32 *)(pvars + 0x50)];
}
/* localdecomp:end func_L21_003A43E8 */
