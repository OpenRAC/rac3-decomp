#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} CameraHelpDiscToc;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} CameraHelpEntry;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } ModelViewerEntry;

/* declared by functions of L01_00499C80.c, which this file was cut from */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 gui_slot_release(s32);
extern void disc_read_update(s32);
extern void *image_loader_get(s32);
extern void buffer_pool_release(s32);

/* localdecomp:start func_L01_0049B088 */
#include "vu0.h"

typedef int u128_0049B088 __attribute__((mode(TI)));
typedef struct {
    s32 moby_class;
    s32 item;
    s32 mode;
    s32 pad;
} ModelViewerShownEntry;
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
extern ModelViewerShownEntry model_viewer_entry_rows[];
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
extern void moby_update_bounds(u8 *);
extern void moby_draw_list(u8 *, s32);
extern void moby_restore_scratch_table(void);
extern void moby_draw_finish(void);
extern void packet_add_irq_tag(u32);
extern void packet_wait_flags(s32);
extern void patch_moby_gifs(void);

/* Post-draw callback of the model viewer: spawns the selected entry's moby on first use, resets
   its pose when the selection changes and draws it with its own view and a scissor around the
   picture area. */
void model_viewer_draw(void) {
    u8 *view;
    u8 *view2;
    f32 old_tan;
    f32 half_height;
    f32 center_y;
    s32 top_row;
    s32 bottom_row;
    u8 *spawned;
    u8 *model;
    f32 scale;

    pause_menu_screen_post_draw();
    half_height = model_viewer_picture_height * 0.5f;
    center_y = model_viewer_picture_y;
    view = fog_flash_view_settings;
    old_tan = *(f32 *)(view + 0xB0);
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
            *(s16 *)(spawned + 0x32) = 0xC0;
            moby_pack_render_fields(spawned, 0x5669E, 0, 0, 0);
            *(u128_0049B088 *)(spawned + 0x10) = *(u128_0049B088 *)model_viewer_moby_position;
        }
        model_viewer_mobys[model_viewer_selected_entry] = spawned;
    }
    if (model_viewer_previous_entry != model_viewer_selected_entry) {
        model = model_viewer_mobys[model_viewer_selected_entry];
        if (model != 0) {
            if (model_viewer_entry_rows[model_viewer_selected_entry].mode == 0) {
                qzero(model + 0xF0);
                *(f32 *)(model + 0xF0) = 3.1415927f;
                *(f32 *)(model + 0xF4) = 1.5707964f;
                scale = *(f32 *)(*(u8 **)(model + 0x24) + 0x24) * model_viewer_scale_factor;
            } else {
                qzero(model + 0xF0);
                scale = *(f32 *)(*(u8 **)(model + 0x24) + 0x24) * model_viewer_alt_scale_factor * model_viewer_scale_factor;
            }
            *(f32 *)(model + 0x2C) = scale;
            moby_update_bounds(model);
            model_viewer_previous_entry = model_viewer_selected_entry;
        }
    }
    view2 = fog_flash_view_settings;
    mat3_from_euler_vu0(camera_position + 0x20, model_viewer_camera_angles);
    level_occlusion_mode = 0;
    occlusion_update();
    *(u128_0049B088 *)camera_transform = *(u128_0049B088 *)(camera_position);
    *(u128_0049B088 *)(camera_transform + 0x10) = *(u128_0049B088 *)(camera_position + 0x10);
    copy_memory_aligned(camera_transform + 0x380, camera_position + 0x20, 0x30);
    view_matrices_update();
    *(f32 *)(view2 + 0xB0) = 0.62f;
    view_projection_setup();
    moby_draw_setup();
    moby_clear_scratch_table();
    moby_save_scratch_table();
    *(u128_0049B088 *)(camera_position) = *(u128_0049B088 *)model_viewer_camera_position;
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
    *(f32 *)(view2 + 0xB0) = old_tan;
    view_projection_setup();
}
/* localdecomp:end func_L01_0049B088 */
