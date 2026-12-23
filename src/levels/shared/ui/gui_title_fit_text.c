#include "common.h"

/* localdecomp:start func_L01_00486A38 */
extern s32 func_00381FF0();
extern s32 func_0038E548(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 D_L05_001DC028;
__asm__(".extern D_L05_001DC028, 16");

/* Sizes a menu title from the width of its string (the text number, at scale 1.2): returns the
   text scale, reduced if the title is too wide, and a value from 6 to 11 that grows with the
   width, probably the size of the title frame. */
void func_L01_00486A38(s32 text_number, f32 *out_scale, f32 *out_frame_width) {
    s32 title;
    f32 max_frame_width;
    f32 min_frame_width;
    f32 max_width;
    f32 width;
    f32 scale;
    f32 frame_width;

    title = func_00381FF0();
    max_width = 0.49f;
    min_frame_width = 6.0f;
    width = (f32)func_0038E548(title, -1, 1.2f) / D_L05_001DC028;
    scale = 1.2f;
    max_frame_width = 11.0f;
    if (max_width < width) {
        scale = 0.58800006f / width;
        width = max_width;
    }
    frame_width = func_003C4088(min_frame_width, max_frame_width, (width - 0.0f) / max_width);
    do {
        *out_frame_width = frame_width;
        if (max_frame_width < frame_width) {
            *out_frame_width = max_frame_width;
        } else if (frame_width < min_frame_width) {
            *out_frame_width = min_frame_width;
        }
    } while (0);
    *out_scale = scale;
}
/* localdecomp:end func_L01_00486A38 */
