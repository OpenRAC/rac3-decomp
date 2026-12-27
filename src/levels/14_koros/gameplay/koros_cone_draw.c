#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/variants/levels/14_koros/gameplay/koros_cone_draw.h"
#include "structs/koros_records.h"
#include "vu0.h"
#include "structs/vector.h"

/* localdecomp:start func_L14_003F7C70 */
typedef struct {
    s32 unk_00;
    s32 vertex_count;
    f32 depth;
    s32 layer_count;
    vu0_v4 verts[60];
    vu0_v4 normals[60];
    vu0_v4 centers[60];
    u8 pad0[0x20];
    f32 uvs[60][2];
    u8 pad1[0x10];
    s32 col[60];
    u8 pad2[0x18];
    f32 radius[2];
} KorosConeMesh;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
/* Builds a star-shaped conical strip: vertices alternate between two radii and two heights
   around the z axis, with per-face normals and centers, one color and fixed texture coordinates. */
void koros_cone_mesh_build(KorosConeMesh *cone, s32 color, s32 points, s32 layers, f32 inner_radius, f32 outer_radius, f32 depth) {
    vu0_v4 a;
    vu0_v4 b;
    s32 i;
    s32 odd;
    f32 angle;
    f32 radius;
    cone->unk_00 = points + 2;
    cone->depth = depth;
    cone->radius[0] = inner_radius;
    cone->radius[1] = outer_radius;
    cone->layer_count = layers;
    cone->vertex_count = points + 6;
    for (i = 0; i < cone->vertex_count; i++) {
        angle = (f32)i * 6.2831855f / (f32)(cone->vertex_count - 2) + -3.1415927f;
        odd = i & 1;
        radius = cone->radius[odd];
        cone->verts[i].x = radius * fast_cos(angle);
        cone->verts[i].y = radius * fast_sin(angle);
        cone->verts[i].z = (f32)(-odd) * cone->depth;
        if (i >= 2) {
            vec_sub_ab(&a, &cone->verts[i - 2], &cone->verts[i - 1]);
            vec_set_length(&a, &a, 1.0f);
            vec_sub_ab(&b, &cone->verts[i - 1], &cone->verts[i]);
            vec_set_length(&b, &b, 1.0f);
            vec3_cross(&cone->normals[i], &a, &b);
            if (odd) {
                vec_scale(&cone->normals[i], &cone->normals[i], -1.0f);
            }
            vec_set_length(&cone->normals[i], &cone->normals[i], 1.0f);
            vec_add_ab(&cone->centers[i], &cone->verts[i - 2], &cone->verts[i - 1]);
            vec_add_ab(&cone->centers[i], &cone->centers[i], &cone->verts[i]);
            vec_scale(&cone->centers[i], &cone->centers[i], 0.33333334f);
        }
        cone->col[i] = color;
        cone->uvs[i][0] = 0.5f;
        cone->uvs[i][1] = 0.5f;
    }
}
/* localdecomp:end func_L14_003F7C70 */

/* localdecomp:start func_L14_003F7EB8 */
extern vu0_v4 camera_position_v;
extern f32 vec3_dot(void *, void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x7B0];
    /* 0x7B0 */ f32 unk_7B0;
    /* 0x7B4 */ f32 unk_7B4;
    /* 0x7B8 */ f32 unk_7B8;
} KorosConeDrawCone;

/* Finds where the cone's faces change between facing towards and away from the camera. Writes
   the first change, the facing after it and the second change; returns 1 if there is no second
   change and 0 otherwise. */
s32 koros_cone_find_facing_changes(KorosConeMesh *cone, vu0_v4 *position, s32 *first_change, s32 *facing, s32 *second_change, f32 scale) {
    vu0_v4 origin;
    vu0_v4 to_face;
    vu0_v4 *pp;
    s32 i;
    s32 found;
    f32 previous;
    f32 current;
    pp = &origin;
    *pp = *position;
    found = 0;
    previous = -2.0f;
    *first_change = 0;
    *second_change = cone->unk_00 + 2;
    for (i = 0; i < cone->unk_00 + 2; i++) {
        to_face.x = scale * ((KorosConeDrawCone *)((u8 *)cone + i * 16))->unk_7B0;
        to_face.y = scale * ((KorosConeDrawCone *)((u8 *)cone + i * 16))->unk_7B4;
        to_face.z = ((KorosConeDrawCone *)((u8 *)cone + i * 16))->unk_7B8;
        vec_sub_ba(&to_face, &to_face, &camera_position_v);
        vec_add_ab(&to_face, &to_face, pp);
        current = vec3_dot(&to_face, &cone->normals[i + 2]) < 0.0f ? 0.0f : 1.0f;
        if (previous == -2.0f) {
            previous = current;
        }
        if (current != previous) {
            if (found) {
                *second_change = i;
                return 0;
            }
            *first_change = i;
            *facing = (s32)current;
            previous = current;
            found = 1;
        }
    }
    return 1;
}
/* localdecomp:end func_L14_003F7EB8 */

/* localdecomp:start func_L14_003F8060 */
extern Vec4f camera_position;
extern f32 camera_position_z[];
extern f32 lerp(f32, f32, f32);
extern f32 vec_distance(void *, void *);
/* Returns an opacity from 0 to 128 that rises with the camera's horizontal distance outside the
   cone's radius at the camera's height. */
s32 koros_cone_camera_opacity(struct KorosConeCameraRecord *cone, vu0_v4 *position, f32 scale) {
    vu0_v4 origin;
    Vec4f axis_point;
    f32 radius;
    f32 distance;
    s32 opacity;
    origin = *position;
    axis_point.x = origin.x;
    axis_point.y = origin.y;
    axis_point.z = camera_position_z[2];
    radius = lerp(cone->unk_E68, cone->unk_E6C, (origin.z - camera_position_z[2]) / cone->radius);
    if (radius > cone->radius) {
        radius = cone->radius;
    } else if (radius < 0.0f) {
        radius = 0.0f;
    }
    distance = vec_distance(&axis_point, &camera_position);
    opacity = (s32)lerp(0.0f, 127.0f, scale * (distance - (radius + 0.5f)));
    if (opacity > 0x80) {
        opacity = 0x80;
    } else if (opacity < 0) {
        opacity = 0;
    }
    return opacity;
}
/* localdecomp:end func_L14_003F8060 */

/* localdecomp:start func_L14_003F8170 */
extern void fx_strip(s32, s32, s32, s32, s32);
/* Draws the part of the cone strip from vertex `first` to two past `last`. */
void koros_cone_draw_faces(s32 first, s32 last, s32 verts, s32 colors, s32 uvs) {
    s32 start = first;
    s32 k = start - 3;
    fx_strip(last - k, start * 12 + verts, colors + start * 4, uvs + start * 8, 1);
}
/* localdecomp:end func_L14_003F8170 */

/* localdecomp:start func_L14_003F81B8 */
extern f32 koros_cone_draw_vertices[];
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern s32 koros_cone_find_facing_changes(KorosConeMesh *, vu0_v4 *, s32 *, s32 *, s32 *, f32);
extern s32 koros_cone_camera_opacity(struct KorosConeCameraRecord *, vu0_v4 *, f32);
extern void koros_cone_draw_faces(s32, s32, s32, s32, s32);
/* Draws the cone at a position in layers, each pulled 3% closer to the axis, drawing the faces
   turned away before the ones turned to the camera and fading when the camera is near. */
void koros_cone_draw(KorosConeMesh *cone, vu0_v4 *position) {
    vu0_v4 origin;
    s32 first_change;
    s32 facing;
    s32 second_change;
    f32 *out;
    s32 i;
    s32 layer;
    s32 next;
    s32 opacity;
    s32 single_change;
    f32 scale;
    origin = *position;
    position = &origin;
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    packet_set_gs_register(6, fx_tex0(1));
    fx_strip_vu1_setup();
    out = koros_cone_draw_vertices - 1;
    for (i = 0; i < cone->vertex_count; i++) {
        *++out = cone->verts[i].x + position->x;
        *++out = cone->verts[i].y + position->y;
        *++out = cone->verts[i].z + position->z;
    }
    scale = 1.0f;
    single_change = koros_cone_find_facing_changes(cone, position, &first_change, &facing, &second_change, scale);
    opacity = *((u8 *)cone + 0xD63);
    opacity = (opacity * koros_cone_camera_opacity(cone, position, 1.5f)) >> 7;
    if (opacity <= 0) {
        return;
    }
    for (layer = 0; layer < cone->layer_count; layer = next) {
        if (facing != 0) {
            packet_set_gs_register(0x42, ((unsigned long)(opacity + 2) << 32) | 0x68);
            koros_cone_draw_faces(first_change, second_change - 1, (s32)koros_cone_draw_vertices, (s32)cone->col, (s32)cone->uvs);
            packet_set_gs_register(0x42, ((unsigned long)opacity << 32) | 0x62);
            koros_cone_draw_faces(0, first_change - 1, (s32)koros_cone_draw_vertices, (s32)cone->col, (s32)cone->uvs);
            if (single_change == 0) {
                koros_cone_draw_faces(second_change, cone->unk_00 + 1, (s32)koros_cone_draw_vertices, (s32)cone->col, (s32)cone->uvs);
            }
        } else {
            packet_set_gs_register(0x42, ((unsigned long)(opacity + 2) << 32) | 0x68);
            koros_cone_draw_faces(0, first_change - 1, (s32)koros_cone_draw_vertices, (s32)cone->col, (s32)cone->uvs);
            if (single_change == 0) {
                koros_cone_draw_faces(second_change, cone->unk_00 + 1, (s32)koros_cone_draw_vertices, (s32)cone->col, (s32)cone->uvs);
            }
            packet_set_gs_register(0x42, ((unsigned long)opacity << 32) | 0x62);
            koros_cone_draw_faces(first_change, second_change - 1, (s32)koros_cone_draw_vertices, (s32)cone->col, (s32)cone->uvs);
        }
        for (i = 0; i < cone->vertex_count * 3; i += 3) {
            koros_cone_draw_vertices[i] = (koros_cone_draw_vertices[i] - position->x) * 0.97f + position->x;
            koros_cone_draw_vertices[i + 1] = (koros_cone_draw_vertices[i + 1] - position->y) * 0.97f + position->y;
        }
        next = layer + 1;
        if (layer != 0) {
            scale *= 0.97f;
            single_change = koros_cone_find_facing_changes(cone, position, &first_change, &facing, &second_change, scale);
        }
    }
}
/* localdecomp:end func_L14_003F81B8 */

ASM_FUNC("asm/levels", func_L14_003F8550);
