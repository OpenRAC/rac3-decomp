#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "version.h"

/* localdecomp:start func_L39_005895E0 */
extern s32 D_L39_002405E8_005895E0;
extern s32 cutscene_scene_time_mp_us[];
extern s32 font_index_mp_us;
#ifdef VERSION_ASIA
extern u32 *draw_chain_next_mp_us;
extern u8 D_001A42E0[];
#endif
extern u8 D_001A5A3D[];
extern f32 func_0038D098_005895E0(f32);
extern s32 func_0038DBD8_005895E0(f32, s32, s32);
extern void func_0038E150_005895E0(s32);
extern s32 func_00381FF0_005895E0(s32);
extern void func_0038E7E8_0058A750(long, f32, s32, f32, s32, f32, f32, s32, s32, unsigned long, f32, f32);

/* When a global mode flag is 1, draws a pulsing text/graphic element: its color eases between two
 * values on a sine of a frame counter, with a different size when a flag byte is set. */
void cutscene_prompt_draw_mp_us(void) {
    s32 col;
    f32 colf;
    f32 t;
    s32 save;

    if (D_L39_002405E8_005895E0 == 1) {
        col = 0x5A;
        t = (f32)(cutscene_scene_time_mp_us[0] % 100) / 50.0f - 1.0f;
        if (D_001A5A3D[0] != 0) {
            col = 0x30;
        }
        if (t < -1.0f) t = -1.0f;
        if (t > 1.0f) t = 1.0f;
        colf = (f32)col;
        col = func_0038DBD8_005895E0((func_0038D098_005895E0(t * 3.1415927f) + 1.0f) * 0.5f, 0x7FE0E0E0, 0x5F66CCFF);
#ifdef VERSION_ASIA
        /* Sends the prepared frame setup packet by reference first. */
        draw_chain_next_mp_us[0] = 0x30000013;
        draw_chain_next_mp_us[1] = (u32)D_001A42E0;
        draw_chain_next_mp_us[2] = 0;
        draw_chain_next_mp_us[3] = 0x50000013;
        draw_chain_next_mp_us += 4;
#endif
        save = font_index_mp_us;
        func_0038E150_005895E0(0);
        func_0038E7E8_0058A750(col, 480.0f, func_00381FF0_005895E0(0x244), colf, -1, 1.0f, 1.0f, 2, 1, 0x80000000, 1.0f, 1.0f);
        func_0038E150_005895E0(save);
    }
}
/* localdecomp:end func_L39_005895E0 */
