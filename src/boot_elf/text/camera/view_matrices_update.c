#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/view_matrices_update.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"
#include "structs/camera_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void view_projection_setup();
void copy_qwords(void *, void *, s32);
s32 func_00381C88(void *, s32, s32, s32);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern void vec_scale(f32 *, void *, f32);
typedef union {
    vu0_q q;
    Vec4f v;
} Q_3804A0;
extern void copy_qwords();
extern s32 screen_center_x, screen_center_y, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern s32 screen_width, screen_height, screen_offset_x_00386108, screen_offset_y_00386108;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern void mat4_multiply();

/* localdecomp:start func_003865D0 */
extern u8 view_matrices[];
extern u8 render_view_state_003865D0[];
extern u8 saved_view_transform[];
extern u8 mirror_mode_active;
extern void vec3_cross();
extern void vec4_scale(void *, void *, f32);

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
} SavedViewTransformData;


/* Rebuilds the renderer's view matrices from the camera position and axes at `view_matrices`: makes
   the view rotation, combines it with the projection matrices, applies the screen offset, and
   saves the rotation and scaled camera position to `saved_view_transform`. If `mirror_mode_active` is set, the second
   camera axis is first recomputed as a cross product of the other two. */
void view_matrices_update(void) {
    Q_3804A0 axes[4];
    struct ViewMatrice *view;
    f32 sx, sy, sz;
    struct RenderViewStateRecord *proj;
    if (mirror_mode_active != 0) {
        vec3_cross(view_matrices + 0x170, view_matrices + 0x180, view_matrices + 0x160);
    }
    axes[0].q = *(vu0_q *)&((ViewMatricesData *)view_matrices)->unk_160;
    axes[1].q = *(vu0_q *)&((ViewMatricesData *)view_matrices)->unk_170;
    axes[2].q = *(vu0_q *)&((ViewMatricesData *)view_matrices)->unk_180;
    view = (struct ViewMatrice *)view_matrices;
    view->unk_00 = -axes[1].v.x;
    view->unk_10 = -axes[1].v.y;
    view->unk_20 = -axes[1].v.z;
    view->unk_04 = -axes[2].v.x;
    view->unk_14 = -axes[2].v.y;
    view->unk_24 = -axes[2].v.z;
    view->unk_08 = axes[0].v.x;
    view->unk_18 = axes[0].v.y;
    view->unk_28 = axes[0].v.z;
    view->unk_3C = 1.0f;
    view->unk_30 = 0;
    view->unk_34 = 0;
    view->unk_38 = 0;
    view->unk_0C = 0;
    view->unk_1C = 0;
    view->unk_2C = 0;
    mat4_multiply(view_matrices + 0x40, render_view_state_003865D0 + 0xC0, view);
    mat4_multiply(view_matrices + 0x80, render_view_state_003865D0 + 0x100, view);
    proj = render_view_state_003865D0;
    sx = proj->unk_1A0;
    sy = proj->unk_1A4;
    sz = proj->unk_1A8;
    view->unk_80 += view->unk_8C * sx;
    view->unk_84 += view->unk_8C * sy;
    view->unk_88 += view->unk_8C * sz;
    view->unk_90 += view->unk_9C * sx;
    view->unk_94 += view->unk_9C * sy;
    view->unk_98 += view->unk_9C * sz;
    view->unk_A0 += view->unk_AC * sx;
    view->unk_A4 += view->unk_AC * sy;
    view->unk_A8 += view->unk_AC * sz;
    view->unk_B0 += view->unk_BC * sx;
    view->unk_B4 += view->unk_BC * sy;
    view->unk_B8 += view->unk_BC * sz;
    mat4_multiply(view_matrices + 0xC0, render_view_state_003865D0 + 0x140, view);
    vec4_scale(view_matrices + 0x100, render_view_state_003865D0 + 0x140, proj->scale_1C0);
    vec4_scale(view_matrices + 0x110, render_view_state_003865D0 + 0x150, proj->scale_1C4);
    view->unk_120 = proj->unk_160;
    view->unk_130 = proj->unk_170;
    mat4_multiply(view_matrices + 0x100, view_matrices + 0x100, view);
    ((SavedViewTransformData *)saved_view_transform)->unk_00 = ((ViewMatricesData *)view_matrices)->unk_00;
    ((SavedViewTransformData *)saved_view_transform)->unk_10 = ((ViewMatricesData *)view_matrices)->unk_10;
    ((SavedViewTransformData *)saved_view_transform)->unk_20 = ((ViewMatricesData *)view_matrices)->unk_20;
    vec_scale((f32 *)(saved_view_transform + 0x30), view_matrices + 0x140, 1024.0f);
    ((struct ViewMatricesSavedViewTransform *)saved_view_transform)->unk_3C = 1024.0f;
}
/* localdecomp:end func_003865D0 */

/* localdecomp:start func_003868A0 */
extern u8 camera_views[];
extern struct RenderViewState render_view_state;
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
/* Copies the fog color, distances and intensities into the renderer, using the underwater set
   when the player's camera is underwater and the current level set otherwise, then rebuilds the
   renderer state. */
void fog_apply(s32 player) {
    s32 c;
    if (((ViewMatricesUpdateView *)(player * 0x460 + camera_views))->unk_450 != 0) {
        render_view_state.unk_250 = underwater_fog_red;
        render_view_state.unk_254 = underwater_fog_green;
        render_view_state.unk_258 = underwater_fog_blue;
        render_view_state.fog_near_dist = underwater_fog_near_distance;
        render_view_state.fog_far_dist = underwater_fog_far_distance;
        render_view_state.fog_near_int = underwater_fog_near_intensity;
        render_view_state.fog_far_int = underwater_fog_far_intensity;
        c = 0x40000;
    } else {
        render_view_state.unk_250 = fog_color_r;
        render_view_state.unk_254 = fog_color_g;
        render_view_state.unk_258 = fog_color_b;
        render_view_state.fog_near_dist = fog_near_distance;
        render_view_state.fog_far_dist = fog_far_distance;
        render_view_state.fog_near_int = fog_near_intensity;
        render_view_state.fog_far_int = fog_far_intensity;
        c = 0x7D0000;
    }
    D_001DA5D0 = c;
    view_projection_setup();
    D_001D9C58 = 0;
}
/* localdecomp:end func_003868A0 */
