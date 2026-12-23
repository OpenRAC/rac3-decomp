#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L17_003C77C0 */
typedef struct { u8 p0[0x20]; s32 path; u8 p24[0xC]; s32 mode; u8 p34[2]; s16 camera_ahead; u8 p38[4]; u8 alt_hero_path; } E_3C77C0;
typedef struct { u8 p0[0x1C]; E_3C77C0 *params; } R_3C77C0;
typedef struct { s32 count; u8 p4[0xC]; vu0_v4 pts[1]; } P_3C77C0;
typedef struct { u8 p0[0x54]; vu0_v4 *matrix; u8 p58[0x408]; } H_3C77C0;
extern R_3C77C0 *D_L17_001DE884;
__asm__(".extern D_L17_001DE884, 16");
extern H_3C77C0 D_L17_001E1980[];
extern s32 D_001A71AC[];
extern P_3C77C0 *D_L17_0021CD80[];
extern u8 D_001A4C60[];
extern f32 func_0038CF00(void *, void *);
extern s32 func_L01_00476B98(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_L17_003C6910(u8 *);

/* Activates a rail camera: takes over the current view's position and axes, picks which of the
   hero's splines to follow, stores segment lengths in its path, notes in mode 3 whether the
   camera is ahead of the hero along the path, and runs the setup. */
void func_L17_003C77C0(u8 *camera) {
    E_3C77C0 *params = D_L17_001DE884[*(s16 *)(camera + 0x84)].params;
    H_3C77C0 *view = &D_L17_001E1980[*(s32 *)(camera + 0x94)];
    P_3C77C0 *path;
    P_3C77C0 *mode3_path;
    s32 i, next;
    vu0_v4 nearest, direction, to_camera;
    s32 segment;
    f32 offset;

    *(vu0_v4 *)(camera + 0x30) = view->matrix[3];
    *(vu0_v4 *)(camera + 0x00) = view->matrix[0];
    *(vu0_v4 *)(camera + 0x10) = view->matrix[1];
    *(vu0_v4 *)(camera + 0x20) = view->matrix[2];
    *(vu0_v4 *)(camera + 0x40) = *(vu0_v4 *)(camera + 0x00);
    if (D_001A71AC[0] == 0x1A) params->alt_hero_path = 1;
    else params->alt_hero_path = 0;
    if (params->path >= 0) {
        path = D_L17_0021CD80[params->path];
        for (i = 0; i < path->count; i++) {
            path->pts[i].w = func_0038CF00(&path->pts[i], &path->pts[(i + 1) % path->count]);
        }
    }
    params->camera_ahead = 0;
    if (params->mode == 3) {
        mode3_path = D_L17_0021CD80[params->path];
        segment = 0;
        offset = 0.0f;
        if (func_L01_00476B98(mode3_path, D_001A4C60, &nearest, &segment, &offset, 0, 20.0f, 1.0f, 0.0f) != 0) {
            next = segment + 1;
            if (next >= mode3_path->count) next = mode3_path->count - 1;
            vec_sub_ba(&direction, &mode3_path->pts[next], &mode3_path->pts[segment]);
            if (func_0038CEA8(&direction) != 0.0f && next != segment) {
                func_0038CF68(&direction, &direction, 1.0f);
                vec_sub_ab(&to_camera, camera + 0x30, D_001A4C60);
                if (0.0f < func_0038CE68(&to_camera, &direction)) params->camera_ahead = 1;
            }
        }
    }
    func_L17_003C6910(camera);
}
/* localdecomp:end func_L17_003C77C0 */

/* localdecomp:start func_L17_003C7A18 */
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0xC]; } S_7A18_T;
typedef struct { u8 p0[0x1C]; struct S_7A18_E *params; } S_7A18_R;
typedef struct S_7A18_E { u8 p0[0x24]; s32 route; u8 p28[0x14]; u8 alt_hero_path; } S_7A18_E;
typedef struct { u8 p0[0x7E]; s16 h7E; u8 p80[4]; s16 h84; s16 h86; } S_7A18_O;
typedef struct { u8 p0[0x5D0]; s32 f5D0; u8 p5D4[0xC]; s32 f5E0; u8 p5E4[0xAC]; s32 f690; u8 p694[0xC]; s32 f6A0; u8 p6A4[0x2168]; s32 f280C; } S_7A18_G;
extern S_7A18_R *D_L17_001DE884_a;
__asm__(".extern D_L17_001DE884_a, 16");
extern S_7A18_G D_001A4BE0_7A18;
extern S_7A18_T *D_L17_001DED10;
/* Checks whether a rail camera still applies: it stays while the hero's camera id at +0x280C
   matches and, when it has a route, he is on that route's spline with no flag set. Otherwise its
   state at +0x7E is set to 3 (probably to leave it). */
void func_L17_003C7A18(S_7A18_O *camera) {
    S_7A18_E *params = D_L17_001DE884_a[camera->h84].params;
    s32 hero_flag, hero_path;
    if (params->alt_hero_path) {
        hero_path = D_001A4BE0_7A18.f690;
        hero_flag = D_001A4BE0_7A18.f6A0;
    } else {
        hero_path = D_001A4BE0_7A18.f5D0;
        hero_flag = D_001A4BE0_7A18.f5E0;
    }
    if (D_001A4BE0_7A18.f280C == camera->h86) {
        if (params->route < 0) return;
        if (hero_path == D_L17_001DED10[params->route].f10 && hero_flag == 0) return;
    }
    camera->h7E = 3;
}
/* localdecomp:end func_L17_003C7A18 */
