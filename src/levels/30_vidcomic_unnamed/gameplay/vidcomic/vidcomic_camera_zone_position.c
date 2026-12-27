#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/level_30.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_camera_records.h"
#include "structs/vidcomic_unnamed_records.h"

/* localdecomp:start func_L30_003A9508 */
/* from `vidcomic_l36_camera_update` (same code in level 36) */
#include "vu0.h"
typedef struct {
    u8 pad_00[4];
    f32 distance_scale;
    f32 x_value;
    f32 z_value;
    s32 x_mode;
    s32 z_mode;
    s32 cuboid;
} VidcomicCameraZoneL30;
__asm__(".extern D_L30_001DF800, 4");
__asm__(".extern D_L30_001DEAD0, 4");
__asm__(".extern D_L30_001DEAD4, 4");
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 frame_counter;
extern struct Hero hero;
extern vu0_v4 hero_position;
extern u8 vidcomic_view_frustum[];
extern u8 *cuboid_table;
extern f32 vidcomic_camera_dead_zone_x;
extern f32 vidcomic_camera_dead_zone_z;
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 vidcomic_camera_frame_axis(f32, f32, f32);
extern f32 ground_l30_height_below(vu0_v4 *, f32);
/* Computes the camera position one vid-comic camera zone asks for. x and z are fixed, frame the
   hero or the ground under him, or follow his progress across a cuboid, by the zone's modes; the
   distance from the hero's plane is raised to fit the zone's cuboid. Small changes from the
   previous position are ignored, and previous is updated. */
void vidcomic_camera_zone_position(VidcomicCameraZoneL30 *zone, vu0_v4 *out, vu0_v4 *previous) {
    vu0_v4 view;
    vu0_v4 box;
    struct CameraBoomCollideCam *cuboid;
    struct VidcomicCameraZonePositionCam *cam;
    struct Hero *hero_data;
    struct Hero *hero_pos;
    f32 distance;
    f32 x;
    f32 min_distance;
    s32 state;

    vidcomic_view_bounds(&view.x, &view.y, &view.z, &view.w, 1.0f);
    distance = 0.0f;
    if (frame_counter < 5) {
        distance = 15.0f;
    }
    x = zone->distance_scale * 15.0f;
    min_distance = (x < distance) ? distance : x;
    distance = min_distance;
    if (zone->x_mode == 0) {
        out->x = zone->x_value;
    } else if (zone->x_mode == 1) {
        struct Hero *ratchet = &hero;
        out->x = vidcomic_camera_frame_axis(ratchet->pos.x, zone->x_value, view.y - view.x);
    } else {
        out->x = previous->x;
    }
    hero_data = &hero;
    state = hero_data->state;
    if (state == 0x9F || (zone->z_mode != 3 && ((state == 0x9C && hero_data->unk_1B3E == 0) || state == 0xA2 || state == 0xAA))) {
        out->z = previous->z;
    } else if (zone->z_mode == 0) {
        out->z = zone->z_value;
    } else if (zone->z_mode == 1 || zone->z_mode == 3) {
        struct Hero *ratchet = &hero;
        out->z = vidcomic_camera_frame_axis(ratchet->pos.z, zone->z_value, view.w - view.z);
    } else if (zone->z_mode == 2) {
        out->z = vidcomic_camera_frame_axis(ground_l30_height_below(&hero_position, hero_position.z - view.z), zone->z_value, view.w - view.z);
    } else {
        out->z = previous->z;
    }
    if (zone->cuboid != -1) {
        cuboid = cuboid_table + zone->cuboid * 128;
        cuboid_xz_bounds(cuboid, &box.x, &box.y, &box.z, &box.w);
        if (zone->x_mode == 0) {
            out->x = cuboid->unk_30.x;
        }
        cam = vidcomic_view_frustum;
        if (cam->unk_B0 != 0.0f && zone->z_mode != 4) {
            f32 d;
            d = (box.y - box.x) / (cam->unk_B0 + cam->unk_B0);
            if (d < min_distance) {
                d = min_distance;
            }
            distance = d;
        }
        if (zone->z_mode == 0) {
            out->z = cuboid->unk_30.z;
        }
        if (zone->z_mode == 4) {
            struct Hero *ratchet = &hero;
            out->z = box.z + zone->z_value * fabs_asm((ratchet->pos.x - box.x) / (box.y - box.x));
        }
        cam = vidcomic_view_frustum;
        if (cam->unk_B4 != 0.0f) {
            f32 d;
            d = (box.w - box.z) / (cam->unk_B4 + cam->unk_B4);
            if (d < distance) {
                d = distance;
            }
            distance = d;
        }
    }
    hero_pos = &hero;
    out->y = hero_pos->pos.y - distance;
    if (fabs_asm(out->x - previous->x) < vidcomic_camera_dead_zone_x) {
        out->x = previous->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(previous->x - out->x) - vidcomic_camera_dead_zone_x;
        dx = out->x - previous->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        out->x = previous->x + dx;
    }
    if (fabs_asm(out->z - previous->z) < vidcomic_camera_dead_zone_z) {
        out->z = previous->z;
    }
    *previous = *out;
}
/* localdecomp:end func_L30_003A9508 */
