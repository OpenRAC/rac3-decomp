#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E1E8 */
typedef struct { u32 w0; u32 w4; } E_3899B8;
extern E_3899B8 *D_001D55C4_0038E1E8;
extern s32 func_0038E1C8(void);
/* Gets a reference glyph's height and vertical offset from the current font: glyph 'A' when mode
   is nonzero, otherwise the tallest glyph. Returns 1 if they were written, else 0 with both
   zeroed. */
s32 func_0038E1E8(f32 *height, f32 *y_offset, s32 mode) {
    s32 found;
    *height = 0.0f;
    *y_offset = 0.0f;
    found = 0;
    if (D_001D55C4_0038E1E8 != 0) {
        if (mode != 0) {
            *height = (f32)((D_001D55C4_0038E1E8[0x41].w4 >> 17) & 0x3F);
            *y_offset = (f32)((D_001D55C4_0038E1E8[0x41].w4 >> 9) & 0xFF) * 0.25f;
            found = 1;
        } else {
            s32 count = func_0038E1C8();
            if (count > 0) {
                s32 i;
                u32 max_height = 0;
                for (i = 0; i < count; i++) {
                    u32 glyph_height = (D_001D55C4_0038E1E8[i].w4 >> 17) & 0x3F;
                    if (max_height < glyph_height) {
                        max_height = glyph_height;
                        *y_offset = (f32)((D_001D55C4_0038E1E8[i].w4 >> 9) & 0xFF) * 0.25f;
                    }
                }
                *height = (f32)max_height;
                found = 1;
            }
        }
    }
    return found;
}
/* localdecomp:end func_0038E1E8 */
