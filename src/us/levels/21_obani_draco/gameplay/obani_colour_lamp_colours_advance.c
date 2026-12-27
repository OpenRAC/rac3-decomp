#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"

void obani_colour_lamp_colours_advance_us(void *arg0);
extern s32 obani_lamp_colours_us[];

/* localdecomp:start func_L21_003A2150 */
extern s32 timer_tick_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);
__asm__(".extern D_L21_001DE0F8, 8");
extern s32 obani_lamp_palette_us[3] __attribute__((section(".sdata")));
__asm__(".extern D_L21_001DE104, 4");
extern s32 obani_lamp_palette_timer_us;
__asm__(".extern D_L21_001DE108, 4");
extern s32 obani_lamp_palette_step_us;
__asm__(".extern D_L21_001DE10C, 4");
extern s32 obani_lamp_last_frame_us;
extern s32 level_frame_counter_obani_draco_us;
extern s32 D_L21_001E1030_003A2150[];

/*
 * Once per frame, fades the three shared colors toward their targets; every 180 frames the targets
 * rotate through the palette.
 */
void obani_colour_lamp_colours_advance_us(void *moby) {
    s32 i;

    if (obani_lamp_last_frame_us != level_frame_counter_obani_draco_us) {
        obani_lamp_last_frame_us = level_frame_counter_obani_draco_us;
        if (timer_tick_us(&obani_lamp_palette_timer_us)) {
            obani_lamp_palette_timer_us = 180;
            obani_lamp_palette_step_us++;
            for (i = 0; i < 3; i++) {
                D_L21_001E1030_003A2150[i] = obani_lamp_palette_us[(i + obani_lamp_palette_step_us) % 3];
            }
        }
        for (i = 0; i < 3; i++) {
            obani_lamp_colours_us[i] = colour_lerp_us(D_L21_001E1030_003A2150[i], obani_lamp_colours_us[i], 0.9f);
        }
    }
}
/* localdecomp:end func_L21_003A2150 */
