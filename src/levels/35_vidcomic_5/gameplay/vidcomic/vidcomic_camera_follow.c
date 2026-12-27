#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/level_35.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_camera_records.h"
#include "structs/vidcomic_5_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L35_003ACA10 */
/* adapted from `vidcomic_l36_camera_update` (same function, matched) */
#include "vu0.h"

__asm__(".extern D_L35_001DF980, 4");
__asm__(".extern D_L35_001DEBCC, 4");
__asm__(".extern D_L35_001DEBD0, 4");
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
/* Computes the vid-comic camera position for this frame: x and z are fixed, follow the hero or
   follow the ground depending on the settings' modes, the pull-back distance grows to fit the
   linked cuboid, and small movements are ignored. */
void vidcomic_camera_follow(VidcomicCameraZoneL35 *settings, vu0_v4 *out_pos, vu0_v4 *last_pos) {
    vu0_v4 view;
    vu0_v4 area;
    struct CameraBoomCollideCam *cuboid;
    struct VidcomicCameraFollowCam *cam;
    struct Hero *hstate;
    struct Hero *hpos;
    f32 distance;
    f32 x;
    f32 min_distance;
    s32 ratchet_state;

    vidcomic_view_bounds(&view.x, &view.y, &view.z, &view.w, 1.0f);
    distance = 0.0f;
    if (frame_counter < 5) {
        distance = 15.0f;
    }
    x = settings->unk_04 * 15.0f;
    min_distance = (x < distance) ? distance : x;
    distance = min_distance;
    if (settings->unk_10 == 0) {
        out_pos->x = settings->fraction;
    } else if (settings->unk_10 == 1) {
        struct Hero *ratchet = &hero;
        out_pos->x = vidcomic_camera_frame_axis(ratchet->pos.x, settings->fraction, view.y - view.x);
    } else {
        out_pos->x = last_pos->x;
    }
    hstate = &hero;
    ratchet_state = hstate->state;
    if (ratchet_state == 0x9F || (settings->unk_14 != 3 && ((ratchet_state == 0x9C && hstate->unk_1B3E == 0) || ratchet_state == 0xA2 || ratchet_state == 0xAA))) {
        out_pos->z = last_pos->z;
    } else if (settings->unk_14 == 0) {
        out_pos->z = settings->fraction2;
    } else if (settings->unk_14 == 1 || settings->unk_14 == 3) {
        struct Hero *ratchet = &hero;
        out_pos->z = vidcomic_camera_frame_axis(ratchet->pos.z, settings->fraction2, view.w - view.z);
    } else if (settings->unk_14 == 2) {
        out_pos->z = vidcomic_camera_frame_axis(ground_l30_height_below(&hero_position, hero_position.z - view.z), settings->fraction2, view.w - view.z);
    } else {
        out_pos->z = last_pos->z;
    }
    if (settings->cuboid_index != -1) {
        cuboid = cuboid_table + settings->cuboid_index * 128;
        cuboid_xz_bounds(cuboid, &area.x, &area.y, &area.z, &area.w);
        if (settings->unk_10 == 0) {
            out_pos->x = cuboid->pos.x;
        }
        cam = vidcomic_view_frustum;
        if (cam->unk_B0 != 0.0f && settings->unk_14 != 4) {
            f32 d;
            d = (area.y - area.x) / (cam->unk_B0 + cam->unk_B0);
            if (d < min_distance) {
                d = min_distance;
            }
            distance = d;
        }
        if (settings->unk_14 == 0) {
            out_pos->z = cuboid->pos.z;
        }
        if (settings->unk_14 == 4) {
            struct Hero *ratchet = &hero;
            out_pos->z = area.z + settings->fraction2 * fabs_asm((ratchet->pos.x - area.x) / (area.y - area.x));
        }
        cam = vidcomic_view_frustum;
        if (cam->unk_B4 != 0.0f) {
            f32 d;
            d = (area.w - area.z) / (cam->unk_B4 + cam->unk_B4);
            if (d < distance) {
                d = distance;
            }
            distance = d;
        }
    }
    hpos = &hero;
    out_pos->y = hpos->pos.y - distance;
    if (fabs_asm(out_pos->x - last_pos->x) < vidcomic_camera_dead_zone_x) {
        out_pos->x = last_pos->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(last_pos->x - out_pos->x) - vidcomic_camera_dead_zone_x;
        dx = out_pos->x - last_pos->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        out_pos->x = last_pos->x + dx;
    }
    if (fabs_asm(out_pos->z - last_pos->z) < vidcomic_camera_dead_zone_z) {
        out_pos->z = last_pos->z;
    }
    *last_pos = *out_pos;
}
/* localdecomp:end func_L35_003ACA10 */
