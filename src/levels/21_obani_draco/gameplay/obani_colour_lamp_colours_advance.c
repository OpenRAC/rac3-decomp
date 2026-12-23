#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"

/* declared by functions of L21_003A3A20.c, which this file was cut from */
void obani_colour_lamp_colours_advance(void *arg0);
extern s32 obani_lamp_colours[];

/* localdecomp:start func_L21_003A3AA8 */
extern s32 timer_tick(void *);
extern s32 colour_lerp(s32, s32, f32);
__asm__(".extern D_L21_001DE0C8, 8");
extern s32 obani_lamp_palette[3] __attribute__((section(".sdata")));
__asm__(".extern D_L21_001DE0D4, 4");
extern s32 obani_lamp_palette_timer;
__asm__(".extern D_L21_001DE0D8, 4");
extern s32 obani_lamp_palette_step;
__asm__(".extern D_L21_001DE0DC, 4");
extern s32 obani_lamp_last_frame;
extern s32 level_frame_counter_obani_draco;
extern s32 obani_lamp_target_colours[];

/* Once per frame, fades the three shared colors toward their targets; every 150 frames the
   targets rotate through the palette. */
void obani_colour_lamp_colours_advance(void *moby) {
    s32 i;

    if (obani_lamp_last_frame != level_frame_counter_obani_draco) {
        obani_lamp_last_frame = level_frame_counter_obani_draco;
        if (timer_tick(&obani_lamp_palette_timer)) {
            obani_lamp_palette_timer = 150;
            obani_lamp_palette_step++;
            for (i = 0; i < 3; i++) {
                obani_lamp_target_colours[i] = obani_lamp_palette[(i + obani_lamp_palette_step) % 3];
            }
        }
        for (i = 0; i < 3; i++) {
            obani_lamp_colours[i] = colour_lerp(obani_lamp_target_colours[i], obani_lamp_colours[i], 0.88f);
        }
    }
}
/* localdecomp:end func_L21_003A3AA8 */
