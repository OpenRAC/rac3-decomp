#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/front_message_box_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AD270 */
/* Does nothing (the draw routine for message boxes of kind 2). */
s32 message_box_draw_kind2(void) {
}
/* localdecomp:end func_003AD270 */

void view_projection_setup();
void message_box_draw_text_box(void *);
typedef struct { u8 pad0[0xB0]; f32 fB0; } GuiViewParams;
extern GuiViewParams front_render_view[];
/* localdecomp:start func_003AD278 */
/* from boot_elf's func_003AD630 */
extern s32 message_box_draw_kind2();
/* Draws a visible message box according to its kind, with the view's field of view set to 0.62
   while drawing. */
void front_message_box_draw(void *box) {
    f32 saved_fov;
    s32 kind;

    if (*(*(f32 **)((u8 *)(box) + 4)) != 0.0f) {
        saved_fov = front_render_view->fB0;
        front_render_view->fB0 = 0.62f;
        view_projection_setup();
        kind = (*(s32 *)((u8 *)(box) + 0x1A8));
        switch (kind) {                          /* irregular */
        case 0:
            message_box_draw_text_box(box);
            break;
        case 2:
            ((void (*)(void *))message_box_draw_kind2)(box);
            break;
        }
        front_render_view->fB0 = saved_fov;
        view_projection_setup();
    }
}
/* localdecomp:end func_003AD278 */
