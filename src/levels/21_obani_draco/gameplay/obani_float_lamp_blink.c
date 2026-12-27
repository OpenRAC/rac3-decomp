#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"

/* declared by functions of L21_003A3BA0.c, which this file was cut from */
extern s32 timer_tick(void *);
extern s32 rand_below(s32 a0);

/* localdecomp:start func_L21_003A43E8 */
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
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern s32 colour_lerp(f32, s32, s32);

/* Once per frame, updates three shared blinking colors, each with its own random timer, and
   gives the moby the one chosen by pvars +0x50. */
void obani_float_lamp_blink(struct Moby *moby, struct ObaniFloatLampVars *pvars) {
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
    moby->glow_color = obani_float_lamp_colours[pvars->unk_50];
}
/* localdecomp:end func_L21_003A43E8 */
