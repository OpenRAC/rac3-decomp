#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_title_fit_text_and_model_viewer_start.h"
#include "structs/pad.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/moby.h"


/* declared by functions of L01_00499C80.c, which this file was cut from */
extern void *pause_menu_exit_screen(void);
extern s32 gui_screen_set_next(int);
extern void *buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);

/* localdecomp:start func_L01_0049A748 */
extern s32 font_string_width(u8 *str, s32 len, f32 scale);
extern f32 lerp(f32, f32, f32);
extern f32 gui_screen_width_l01;

/* Fits a title string: writes its text scale (1.2, reduced if the title would be wider than 0.49
   of the screen) and a value from 6 to 11 that grows with the width, probably the frame angle. */
void gui_title_fit_text(s32 text_id, f32 *scale_out, f32 *angle_out) {
    f32 font_scale = 1.2f;
    f32 min_width = 0.0f;
    f32 max_width = 0.49f;
    f32 fitted_scale;
    f32 width;
    f32 lo;
    f32 hi;

    width = (f32)font_string_width((u8 *)text_get(text_id), -1, font_scale) / gui_screen_width_l01;
    fitted_scale = font_scale;
    lo = 6.0f;
    hi = 11.0f;
    if (max_width < width) {
        fitted_scale = max_width * font_scale / width;
        width = max_width;
    }
    *angle_out = lerp(lo, hi, (width - min_width) / (max_width - min_width));
    if (*angle_out > hi) {
        *angle_out = hi;
    } else if (*angle_out < lo) {
        *angle_out = lo;
    }
    *scale_out = fitted_scale;
}
/* localdecomp:end func_L01_0049A748 */

/* localdecomp:start func_L01_0049A868 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*isA)(void *, s32);
} ModelViewerPictureVtable;
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ ModelViewerPictureVtable *vt;
    /* 0x0C */ u8 padC[0x44];
    /* 0x50 */ void *unk_50;
} ModelViewerPicture;
extern struct DiscToc disc_toc;
extern CardScreenRecheckGuiManager gui_manager_l01;
extern f32 model_viewer_name_panel_x;
__asm__(".extern D_L01_001D93E0, 4");
extern f32 model_viewer_name_panel_y;
extern f32 model_viewer_name_panel_width;
extern f32 model_viewer_name_panel_height;
extern f32 model_viewer_picture_x;
__asm__(".extern D_L01_001D93F0, 4");
extern f32 model_viewer_picture_y;
extern f32 model_viewer_picture_width;
extern f32 model_viewer_picture_height;
extern s32 model_viewer_mobys[] __attribute__((section(".sdata")));
extern s32 model_viewer_picture_buffer;
__asm__(".extern D_L01_001D937C, 4");
extern s32 model_viewer_previous_entry;
__asm__(".extern D_L01_001D9380, 4");
extern s32 model_viewer_selected_entry;
__asm__(".extern D_L01_001D9384, 4");
extern s32 gui_sprite_type_id_l01;
__asm__(".extern D_L01_001DC1B0, 4");
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void gui_l01_container_create(s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_container_add_four(s32, s32, s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern s32 model_viewer_next_entry(s32);

/* Start callback of the model viewer screen: builds the frame, shoulder-button hints, name panel
   and picture element, gives the picture a pooled buffer, forgets the spawned models and selects
   the first owned entry. */
void model_viewer_start(void)
{
    s32 i;
    CardScreenRecheckGuiManager *manager;
    void *ready_manager;
    ModelViewerPicture *picture;

    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
                  0xD0008, text_get(0x1652), 0xD0006, 0xE62, 0xD0007, 0xE63, 5.0f);
    gui_l01_container_create(0x4D0000);
    gui_text_create(0x4D0001, text_get(0xCD5), 0x8066CCFF, 0.5f, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags(0x4D0001, 0x40, 1);
    gui_container_add(0x4D0000, 0x4D0001);
    gui_text_create(0xD0009, text_get(0x1B99), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD0009, 1);
    gui_text_create(0xD000A, text_get(0x1B9A), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD000A, 1);
    gui_container_add_two(0x4D0000, 0xD0009, 0xD000A);
    gui_outline_create(0x4D0002, 0x332299DE, model_viewer_name_panel_x, model_viewer_name_panel_y, model_viewer_name_panel_width, model_viewer_name_panel_height, 0.0035f, 0.006f);
    gui_text_create(0x4D0003, text_get(0xCD5), 0x8066CCFF, model_viewer_name_panel_x, model_viewer_name_panel_y, 1.0f, 1.0f);
    gui_element_set_flags(0x4D0003, 0x40, 1);
    gui_sprite_create(0x4D0005, 0x80808080, model_viewer_picture_x, model_viewer_picture_y, model_viewer_picture_width - 0.0035f, model_viewer_picture_height - 0.006f, 0);
    gui_outline_create(0x4D0004, 0x332299DE, model_viewer_picture_x, model_viewer_picture_y, model_viewer_picture_width, model_viewer_picture_height, 0.0035f, 0.006f);
    gui_container_add_four(0x4D0000, 0x4D0003, 0x4D0002, 0x4D0005, 0x4D0004);
    gui_slot_assign(0x11, 0x4D0000);
    model_viewer_picture_buffer = ((s32)buffer_pool_take(1) + 0xF) & 0xFFFFFFF0;
    image_loader_configure(image_loader_get(0), model_viewer_picture_buffer, 0, disc_toc.base_694, (s32)disc_toc.unk_1278);
    manager = &gui_manager_l01;
    if (manager->unk_04 != 0) {
        ready_manager = manager;
    } else {
        ready_manager = gui_manager_init(manager);
    }
    picture = (ModelViewerPicture *)gui_page_find_element(gui_manager_current_page(ready_manager), 0x4D0005);
    if (picture == 0 || picture->vt->isA(picture, gui_sprite_type_id_l01) == 0) {
        picture = 0;
    }
    picture->unk_50 = image_loader_get(0);
    gui_element_set_sprite(0x4D0005, 1);
    for (i = 14; i >= 0; i--) {
        model_viewer_mobys[i] = 0;
    }
    model_viewer_previous_entry = -1;
    if (model_viewer_selected_entry == -1) {
        model_viewer_selected_entry = model_viewer_next_entry(-1);
    }
}
/* localdecomp:end func_L01_0049A868 */

/* localdecomp:start func_L01_0049AC88 */
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC_0049AC88, 16");
extern s32 model_viewer_mobys_0049AC88[1];
__asm__(".extern D_L01_001D9340_0049AC88, 4");
extern f32 model_viewer_yaw_speed;
__asm__(".extern D_L01_001D93D4, 4");
extern f32 model_viewer_pitch_speed;
__asm__(".extern D_L01_001D93D8, 4");
extern f32 model_viewer_pitch_limit;
__asm__(".extern D_L01_001D93DC, 4");
extern f32 model_viewer_zoom_speed;
__asm__(".extern D_L01_001D93D0, 4");
extern f32 model_viewer_zoom_min;
__asm__(".extern D_L01_001D93C0, 4");
extern f32 model_viewer_zoom_max;
__asm__(".extern D_L01_001D93C4, 4");
extern f32 model_viewer_alt_scale_factor;
__asm__(".extern D_L01_001D93CC, 4");
extern struct ModelViewerEntryRows model_viewer_entry_rows[];
extern void gui_screen_set_stopped(void *);
extern s32 model_viewer_prev_entry(s32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 class_scale;
} ModelViewerMobyModel;


/* Per-frame update of the model viewer: L1/R1 step through the owned entries, the stick axes
   turn and scale the shown model within limits, and the name text follows the selection;
   triangle, select or start leaves. */
void model_viewer_update(void *screen) {
    struct Moby *model;
    f32 pitch;
    f32 max_pitch;
    f32 class_scale;
    f32 zoom;
    f32 base_scale;
    f32 zoom2;

    if (hero_pad->menu_pressed & 0x910) {
        gui_screen_set_next(pause_menu_exit_screen());
        gui_screen_set_stopped(screen);
    }
    if (hero_pad->menu_pressed & 4) {
        model_viewer_previous_entry = model_viewer_selected_entry;
        model_viewer_selected_entry = model_viewer_prev_entry(model_viewer_selected_entry);
    } else if (hero_pad->menu_pressed & 8) {
        model_viewer_previous_entry = model_viewer_selected_entry;
        model_viewer_selected_entry = model_viewer_next_entry(model_viewer_selected_entry);
    }
    if (model_viewer_selected_entry != -1) {
        model = (struct Moby *)model_viewer_mobys_0049AC88[model_viewer_selected_entry];
        if (model) {
            if (model_viewer_entry_rows[model_viewer_selected_entry].unk_08 == 0) {
                model->rotation.x = angle_add(model->rotation.x, hero_pad->lx_unblocked * (-(model_viewer_yaw_speed * 0.017453292f * 0.020000001f)));
                pitch = angle_sub(model->rotation.y, 1.57079637f);
                pitch = angle_add(pitch, hero_pad->ly_unblocked * (-model_viewer_pitch_speed * 0.017453292f * 0.020000001f));
                if (pitch > model_viewer_pitch_limit * 0.017453292f) pitch = model_viewer_pitch_limit * 0.017453292f; else if (pitch < -(model_viewer_pitch_limit * 0.017453292f)) pitch = -(model_viewer_pitch_limit * 0.017453292f);
                model->rotation.y = angle_add(1.57079637f, pitch);
                class_scale = ((ModelViewerMobyModel *)model->pclass)->class_scale;
                zoom = model->scale / class_scale;
                zoom += hero_pad->ry_unblocked * (-model_viewer_zoom_speed * 1.2f);
                if (zoom > model_viewer_zoom_max) zoom = model_viewer_zoom_max;
                if (zoom < model_viewer_zoom_min) zoom = model_viewer_zoom_min;
                model->scale = class_scale * zoom;
            } else {
                model->rotation.z = angle_add(model->rotation.z, hero_pad->lx_unblocked * (model_viewer_yaw_speed * 0.017453292f * 0.020000001f));
                model->rotation.y = angle_add(model->rotation.y, hero_pad->ly_unblocked * (-model_viewer_pitch_speed * 0.017453292f * 0.020000001f));
                max_pitch = model_viewer_pitch_limit * 0.017453292f;
                if (model->rotation.y > max_pitch) model->rotation.y = max_pitch; else if (model->rotation.y < -max_pitch) model->rotation.y = -max_pitch;
                base_scale = ((ModelViewerMobyModel *)model->pclass)->class_scale * model_viewer_alt_scale_factor;
                zoom2 = model->scale / base_scale;
                zoom2 += hero_pad->ry_unblocked * (-model_viewer_zoom_speed * 1.2f);
                if (zoom2 > model_viewer_zoom_max) zoom2 = model_viewer_zoom_max;
                if (zoom2 < model_viewer_zoom_min) zoom2 = model_viewer_zoom_min;
                model->scale = base_scale * zoom2;
            }
        }
        gui_element_set_text(0x4D0003, text_get(model_viewer_entry_rows[model_viewer_selected_entry].text_id));
        gui_element_set_visible(0x4D0003, 1);
    } else {
        gui_element_set_visible(0x4D0003, 0);
    }
}
/* localdecomp:end func_L01_0049AC88 */
