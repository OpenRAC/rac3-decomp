#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/ui/project_to_screen.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 screen_width;
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void vec_scale(f32 *, void *, f32);
extern u128_t camera_eye_position[];
extern void vec4_transform();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00389858 */
#include "vu0.h"

/* Projects a world position to the screen through the camera and stores its horizontal and
   vertical position as fractions of the screen size. */
void world_to_screen_uv(f32 *world_pos, f32 *out_x, f32 *out_y) {
    extern s8 camera_projection_scale[];
    extern s32 screen_height;
    f32 clip[4];
    s8 *camera_pos = (s8 *)camera_eye_position;
    f32 w;
    f32 screen_x;
    f32 screen_y;

    vec_sub_ba(clip, world_pos, camera_pos);
    vec_scale(clip, clip, 1024.0f);
    clip[3] = 1.0f;
    vec4_transform(clip, clip, camera_pos - 0x100);
    w = clip[3];
    vec_scale(clip, clip, *(f32 *)camera_projection_scale / w);
    screen_x = clip[0] + (f32)(screen_width >> 1);
    *out_x = screen_x;
    *out_x = screen_x / (f32)screen_width;
    screen_y = clip[1] + (f32)(screen_height >> 1);
    *out_y = screen_y;
    *out_y = screen_y / (f32)screen_height;
}
/* localdecomp:end func_00389858 */
TEXT_PADDING(2);
