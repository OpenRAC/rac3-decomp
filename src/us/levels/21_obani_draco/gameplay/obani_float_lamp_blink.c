#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"

/* localdecomp:start func_L21_003A2A78 */
extern s32 D_001DE114_sda;
__asm__(".extern D_001DE114_sda, 4");
extern s32 level_frame_counter_obani_draco_us;
extern s32 obani_float_lamp_palette_us[2];
__asm__(".extern D_L21_001DE118, 16");
extern s32 obani_float_lamp_timers_us[2];
__asm__(".extern D_L21_001E1050, 16");
extern s32 obani_float_lamp_target_colours_us[2];
__asm__(".extern D_L21_001E1060, 16");
extern s32 obani_float_lamp_colours_us[2];
__asm__(".extern D_L21_001E1070, 16");
extern s32 timer_tick_us(void *);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern s32 colour_lerp_us(f32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ s32 glow_color;
} ObaniFloatLampBlinkData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 unk_50;
} ObaniFloatLampBlinkDataView;



/* Cycles three colour values toward random targets from a 4-entry table (with random hold times and
 * colour_lerp), once per change of a global, and stores the one picked by the other object's index
 * into the moby's field at 0x78. */
void obani_float_lamp_blink_us(ObaniFloatLampBlinkData *a0, ObaniFloatLampBlinkDataView *a1) {
    s32 i;

    if (D_001DE114_sda != level_frame_counter_obani_draco_us) {
        for (i = 0; i < 3; i++) {
            if (timer_tick_us(&obani_float_lamp_timers_us[i]) != 0) {
                obani_float_lamp_timers_us[i] = rand_int_us(100, 200);
                obani_float_lamp_target_colours_us[i] = obani_float_lamp_palette_us[rand_below_us(4)];
            }
            obani_float_lamp_colours_us[i] = colour_lerp_us(0.01700002f, obani_float_lamp_colours_us[i], obani_float_lamp_target_colours_us[i]);
        }
        D_001DE114_sda = level_frame_counter_obani_draco_us;
    }
    a0->glow_color = obani_float_lamp_colours_us[a1->unk_50];
}
/* localdecomp:end func_L21_003A2A78 */
