#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"

/* declared by functions of L30_0034D1E8.c, which this file was cut from */
extern void vec_scale(void *d, void *s, f32 k);

/* localdecomp:start func_L30_0034D8D8 */
#include "vu0.h"
extern s32 frame_counter;
extern u8 vidcomic_camera[];
typedef struct {
    /* 0x00 */ u8 pad0[0xA0];
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ u8 pad1[8];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
} VidcomicViewFrustum;
extern VidcomicViewFrustum vidcomic_view_frustum;
extern void vec4_transform(f32 *out, void *a, void *b);

/* Returns 1 when a point is inside the vid-comic camera's view, allowing the given margin (1 is
   the screen edge). Always 1 in the first 5 frames or before the camera is set up. */
s32 vidcomic_point_in_view(struct VidcomicElectricArcVars *point, f32 margin) {
    vu0_v4 to_point;
    vu0_v4 view_point;
    f32 ratio_x = 17.23f;
    f32 ratio_y = 17.23f;
    f32 depth;

    if (frame_counter < 5) {
        return 1;
    }
    if (*(f32 *)vidcomic_camera < 0.5f) {
        return 1;
    }
    vec_sub_ab(&to_point, point, vidcomic_camera + 0x140);
    vec_scale(&to_point, &to_point, 1024.0f);
    vec4_transform(&view_point.x, &to_point, vidcomic_camera);
    depth = view_point.z;
    if (depth < vidcomic_view_frustum.unk_A0) {
        return 0;
    }
    if (vidcomic_view_frustum.unk_A4 < depth) {
        return 0;
    }
    view_point.x = fabs_asm(view_point.x);
    view_point.y = fabs_asm(view_point.y);
    if (depth != 0.0f) {
        if (vidcomic_view_frustum.unk_B0 != 0.0f) {
            ratio_x = view_point.x / (depth * vidcomic_view_frustum.unk_B0);
        }
    }
    if (view_point.z != 0.0f) {
        if (vidcomic_view_frustum.unk_B4 != 0.0f) {
            ratio_y = view_point.y / (view_point.z * vidcomic_view_frustum.unk_B4);
        }
    }
    if (margin < ratio_x) {
        return 0;
    }
    if (margin < ratio_y) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L30_0034D8D8 */
