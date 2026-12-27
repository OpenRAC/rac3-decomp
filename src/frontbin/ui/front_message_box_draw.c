#include "common.h"
#include "names/frontbin.h"
#include "structs/boot_elf_records.h"
#include "structs/ui_types.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AD270 */
/* Does nothing (the draw routine for message boxes of kind 2). */
s32 message_box_draw_kind2(void) {
}
/* localdecomp:end func_003AD270 */

void view_projection_setup();
void message_box_draw_text_box(void *);
extern struct FrontRenderView front_render_view[];
/* localdecomp:start func_003AD278 */
/* from boot_elf's `front_message_box_draw` */
extern s32 message_box_draw_kind2();
/* Draws a visible message box according to its kind, with the view's field of view set to 0.62
   while drawing. */
void front_message_box_draw(struct FrontMessageBox *box) {
    f32 saved_fov;
    s32 kind;

    if (*(*(f32 **)&box->unk_04) != 0.0f) {
        saved_fov = front_render_view->saved_fov;
        front_render_view->saved_fov = 0.62f;
        view_projection_setup();
        kind = (box->kind);
        switch (kind) {                          /* irregular */
        case 0:
            message_box_draw_text_box(box);
            break;
        case 2:
            ((void (*)(void *))message_box_draw_kind2)(box);
            break;
        }
        front_render_view->saved_fov = saved_fov;
        view_projection_setup();
    }
}
/* localdecomp:end func_003AD278 */
