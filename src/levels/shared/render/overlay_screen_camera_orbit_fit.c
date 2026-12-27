#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/variants/levels/shared/render/overlay_screen_camera_orbit_fit.h"
#include "vu0.h"

/* localdecomp:start func_L01_00418618 */
typedef struct {
    vu0_v4 unk_00;
    vu0_v4 unk_10;
    u8 pad20[0x10];
    vu0_v4 axis;
    f32 depth;
    f32 unk_44;
    s32 unk_48;
    u8 pad4C[4];
    s32 unk_50;
    f32 unk_54;
} CameraOrbitProbe;

extern s32 quick_select_pause_active(void);
extern u8 cheat_big_clank[8];
__asm__(".extern D_001D5470, 16");
extern CameraOrbitProbe D_L01_001EA760_00418618;
extern u8 zero_vector[8];
__asm__(".extern D_L01_001D66B0, 16");
extern vu0_v4 hero_position;
extern vu0_v4 camera_position[];
extern void gravity_up(void *, void *);
extern s32 hero_camera_allowed(void);
extern void vec_set_length(void *, void *, f32);
extern void hero_update_item_visibility(void);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 angle_wrap_front(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2540];
    /* 0x2540 */ u8 *unk_2540;
} OverlayScreenCameraOrbitFitHeroPosition;


/* Looks for a collision-free circle around the point the camera looks at, level with the hero:
   tries four shrinking radii, casting 15 segments round each, and records in the probe whether
   it hit. Probably sets up an orbiting camera. */
void overlay_screen_camera_orbit_fit(void) {
    CameraOrbitProbe *probe;
    vu0_v4 offset;
    vu0_v4 segment_start;
    vu0_v4 segment_end;
    vu0_v4 radius_vector;
    f32 depth;
    f32 f;
    s32 attempt;
    s32 segment;

    if (quick_select_pause_active() == 0) {
        return;
    }
    if (cheat_big_clank[4] == 0) {
        return;
    }
    probe = &D_L01_001EA760_00418618;
    *(vu0_q *)probe = *(vu0_q *)zero_vector;
    f = -probe->unk_44;
    probe->unk_48 = 0;
    probe->unk_44 = f;
    if (f == *(f32 *)&probe->unk_48) {
        probe->unk_44 = 1.0f;
    }
    probe->unk_50 = 0;
    gravity_up(&hero_position, &probe->axis);
    if (hero_camera_allowed() == 2) {
        vec_set_length(&offset, ((OverlayScreenCameraOrbitFitHeroPosition *)(&hero_position))->unk_2540 + 0xC0, -4.0f);
        vec_add_ab(&camera_position[0], &camera_position[0], &offset);
        hero_update_item_visibility();
    }
    vec_sub_ba(&offset, &hero_position, &camera_position[0]);
    depth = vec3_dot(&camera_position[2], &offset);
    vec_set_length(probe, &camera_position[2], depth);
    depth = vec_length(probe);
    vec_add_ba(&D_L01_001EA760_00418618.unk_00, &D_L01_001EA760_00418618.unk_00, &camera_position[0]);
    D_L01_001EA760_00418618.depth = depth;
    D_L01_001EA760_00418618.unk_10 = D_L01_001EA760_00418618.unk_00;
    for (attempt = 0; attempt < 4; attempt++) {
        D_L01_001EA760_00418618.unk_54 = depth * (1.0f - (f32)attempt / 7.0f);
        vec_sub_ab(&radius_vector, &camera_position[0], &D_L01_001EA760_00418618.unk_10);
        vec_set_length(&radius_vector, &radius_vector, D_L01_001EA760_00418618.unk_54);
        D_L01_001EA760_00418618.unk_50 = 0;
        for (segment = 0; segment < 15; segment++) {
            vec_rotate_axis(&segment_start, &radius_vector, &D_L01_001EA760_00418618.axis, angle_wrap_front((f32)segment * 6.2831855f / 15.0f));
            vec_add_ba(&segment_start, &segment_start, &D_L01_001EA760_00418618.unk_10);
            vec_rotate_axis(&segment_end, &radius_vector, &D_L01_001EA760_00418618.axis, angle_wrap_front((f32)(segment + 1) * 6.2831855f / 15.0f));
            vec_add_ba(&segment_end, &segment_end, &D_L01_001EA760_00418618.unk_10);
            if (coll_line(&segment_start, &segment_end, 0x80, 0, 0) != 0) {
                D_L01_001EA760_00418618.unk_50 = 1;
                break;
            }
        }
        if (D_L01_001EA760_00418618.unk_50 == 0) {
            break;
        }
    }
}
/* localdecomp:end func_L01_00418618 */
