#include "common.h"
#include "names/us/levels/level_21.h"

/* NTSC-U counterpart of func_L21_003A43E8 (src/levels/21_obani_draco/L21_003A3BA0.c) */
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
extern s32 func_00388398(void *);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_003894A0(f32, s32, s32);

/* Cycles three colour values toward random targets from a 4-entry table (with random hold times and
 * colour_lerp), once per change of a global, and stores the one picked by the other object's index
 * into the moby's field at 0x78. */
void obani_float_lamp_blink_us(u8 *a0, u8 *a1) {
    s32 i;

    if (D_001DE114_sda != level_frame_counter_obani_draco_us) {
        for (i = 0; i < 3; i++) {
            if (func_00388398(&obani_float_lamp_timers_us[i]) != 0) {
                obani_float_lamp_timers_us[i] = func_0037E208(100, 200);
                obani_float_lamp_target_colours_us[i] = obani_float_lamp_palette_us[func_0037E1D8(4)];
            }
            obani_float_lamp_colours_us[i] = func_003894A0(0.01700002f, obani_float_lamp_colours_us[i], obani_float_lamp_target_colours_us[i]);
        }
        D_001DE114_sda = level_frame_counter_obani_draco_us;
    }
    *(s32 *)(a0 + 0x78) = obani_float_lamp_colours_us[*(s32 *)(a1 + 0x50)];
}
/* localdecomp:end func_L21_003A2A78 */
