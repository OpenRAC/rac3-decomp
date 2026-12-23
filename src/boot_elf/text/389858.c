#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 D_001D4BC0;
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void func_0038D200(f32 *, void *, f32);
extern u128_t D_00222400[];
extern void func_0038D408();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00389858 */
#include "vu0.h"

/* Projects a world position to the screen through the camera and stores its horizontal and
   vertical position as fractions of the screen size. */
void func_00389858(f32 *world_pos, f32 *out_x, f32 *out_y) {
    extern s8 D_225B20[];
    extern s32 D_001D4BC4;
    f32 clip[4];
    s8 *camera_pos = (s8 *)D_00222400;
    f32 w;
    f32 screen_x;
    f32 screen_y;

    vec_sub_ba(clip, world_pos, camera_pos);
    func_0038D200(clip, clip, 1024.0f);
    clip[3] = 1.0f;
    func_0038D408(clip, clip, camera_pos - 0x100);
    w = clip[3];
    func_0038D200(clip, clip, *(f32 *)D_225B20 / w);
    screen_x = clip[0] + (f32)(D_001D4BC0 >> 1);
    *out_x = screen_x;
    *out_x = screen_x / (f32)D_001D4BC0;
    screen_y = clip[1] + (f32)(D_001D4BC4 >> 1);
    *out_y = screen_y;
    *out_y = screen_y / (f32)D_001D4BC4;
}
/* localdecomp:end func_00389858 */
TEXT_PADDING(2);
