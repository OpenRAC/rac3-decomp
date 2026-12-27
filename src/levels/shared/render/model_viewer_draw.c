#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_render_records.h"
#include "structs/moby.h"
#include "structs/ui_types.h"
#include "structs/globals_camera.h"
#include "structs/globals_ui.h"


/* declared by functions of L01_00499C80.c, which this file was cut from */

/* localdecomp:start func_L01_0049B088 */
#include "vu0.h"

extern f32 model_viewer_picture_height;
extern f32 model_viewer_picture_y;
extern f32 gui_screen_width_l01;
extern f32 gui_screen_height_l01;
extern u8 fog_flash_view_settings[];
extern s32 model_viewer_selected_entry;
__asm__(".extern D_L01_001D9384, 4");
extern s32 model_viewer_previous_entry;
__asm__(".extern D_L01_001D9380, 4");
extern u8 *model_viewer_mobys[2];
__asm__(".extern D_L01_001D9340, 8");
extern u8 model_viewer_moby_position[8];
__asm__(".extern D_L01_001D93B0, 8");
extern u8 model_viewer_camera_position[8];
__asm__(".extern D_L01_001D93A0, 8");
extern u8 model_viewer_camera_angles[8];
__asm__(".extern D_L01_001D9390, 8");
extern f32 model_viewer_scale_factor;
__asm__(".extern D_L01_001D93C8, 4");
extern f32 model_viewer_alt_scale_factor;
__asm__(".extern D_L01_001D93CC, 4");
extern s32 level_occlusion_mode;
extern struct ModelViewerEntryRows model_viewer_entry_rows[];
extern u8 story_flags[];
extern u8 camera_position[];
extern u8 camera_transform[];
extern void pause_menu_screen_post_draw(void);
extern void gfx_draw_center_mask_rect(int, int);
extern u8 *moby_spawn(s32, s32);
extern void moby_init(u8 *, s32);
extern unsigned long moby_pack_render_fields(u8 *, u32, u32, u32, u32);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void occlusion_update(void);
extern void copy_memory_aligned(void *, void *, s32);
extern void view_matrices_update(void);
extern void view_projection_setup(void);
extern void moby_draw_setup(void);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void anim_pose_slots_update(void);
extern void queue_frame_setup(void);
extern void packet_set_scissor(s32, s32, s32, s32);
extern void moby_anim_advance(u8 *);
extern void moby_update_bounds(void *);
extern void moby_draw_list(u8 *, s32);
extern void moby_restore_scratch_table(void);
extern void moby_draw_finish(void);
extern void packet_add_irq_tag(u32);
extern void packet_wait_flags(s32);
extern void patch_moby_gifs(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} ModelViewerMobyUnk24;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} CameraPositionData;



/* Post-draw callback of the model viewer: spawns the selected entry's moby on first use, resets
   its pose when the selection changes and draws it with its own view and a scissor around the
   picture area. */
void model_viewer_draw(void) {
    struct FogFlashViewSetting *view;
    struct FogFlashViewSetting *view2;
    f32 old_tan;
    f32 half_height;
    f32 center_y;
    s32 top_row;
    s32 bottom_row;
    struct Moby *spawned;
    struct Moby *model;
    f32 scale;

    pause_menu_screen_post_draw();
    half_height = model_viewer_picture_height * 0.5f;
    center_y = model_viewer_picture_y;
    view = fog_flash_view_settings;
    old_tan = view->old_tan;
    top_row = (s32)(gui_screen_height_l01 * (center_y - half_height) + 2.0f);
    bottom_row = (s32)(gui_screen_height_l01 * (center_y + half_height) - 3.0f);
    if (model_viewer_selected_entry < 0) {
        return;
    }
    if (story_flags[model_viewer_entry_rows[model_viewer_selected_entry].item] == 0) {
        return;
    }
    gfx_draw_center_mask_rect((s32)gui_screen_width_l01, (s32)gui_screen_height_l01);
    if (model_viewer_mobys[model_viewer_selected_entry] == 0) {
        spawned = moby_spawn(model_viewer_entry_rows[model_viewer_selected_entry].moby_class, 0);
        if (spawned != 0) {
            moby_init(spawned, model_viewer_entry_rows[model_viewer_selected_entry].moby_class);
            spawned->draw_dist = 0xC0;
            moby_pack_render_fields(spawned, 0x5669E, 0, 0, 0);
            *(vu0_q *)&spawned->position = *(vu0_q *)model_viewer_moby_position;
        }
        model_viewer_mobys[model_viewer_selected_entry] = spawned;
    }
    if (model_viewer_previous_entry != model_viewer_selected_entry) {
        model = model_viewer_mobys[model_viewer_selected_entry];
        if (model != 0) {
            if (model_viewer_entry_rows[model_viewer_selected_entry].unk_08 == 0) {
                qzero(&model->rotation);
                model->rotation.x = 3.1415927f;
                model->rotation.y = 1.5707964f;
                scale = ((ModelViewerMobyUnk24 *)model->pclass)->unk_24 * model_viewer_scale_factor;
            } else {
                qzero(&model->rotation);
                scale = ((ModelViewerMobyUnk24 *)model->pclass)->unk_24 * model_viewer_alt_scale_factor * model_viewer_scale_factor;
            }
            model->scale = scale;
            moby_update_bounds(model);
            model_viewer_previous_entry = model_viewer_selected_entry;
        }
    }
    view2 = fog_flash_view_settings;
    mat3_from_euler_vu0(camera_position + 0x20, model_viewer_camera_angles);
    level_occlusion_mode = 0;
    occlusion_update();
    *(vu0_q *)camera_transform = *(vu0_q *)(camera_position);
    *(vu0_q *)&((struct CameraTransform *)camera_transform)->unk_10 = ((CameraPositionData *)camera_position)->unk_10;
    copy_memory_aligned(camera_transform + 0x380, camera_position + 0x20, 0x30);
    view_matrices_update();
    view2->old_tan = 0.62f;
    view_projection_setup();
    moby_draw_setup();
    moby_clear_scratch_table();
    moby_save_scratch_table();
    *(vu0_q *)(camera_position) = *(vu0_q *)model_viewer_camera_position;
    view_matrices_update();
    anim_pose_slots_update();
    queue_frame_setup();
    packet_set_scissor(0, (s32)gui_screen_width_l01, top_row, bottom_row);
    moby_anim_advance(model_viewer_mobys[model_viewer_selected_entry]);
    moby_update_bounds(model_viewer_mobys[model_viewer_selected_entry]);
    moby_draw_list(model_viewer_mobys[model_viewer_selected_entry], 1);
    moby_restore_scratch_table();
    moby_draw_finish();
    packet_add_irq_tag(0x2080000);
    packet_set_scissor(0, (s32)gui_screen_width_l01 - 1, 0, (s32)gui_screen_height_l01 - 1);
    packet_wait_flags(16);
    patch_moby_gifs();
    view2->old_tan = old_tan;
    view_projection_setup();
}
/* localdecomp:end func_L01_0049B088 */
