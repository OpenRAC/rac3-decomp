#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_l31_camera_update.h"
#include "structs/hero.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L31_003ACF40 */
#include "vu0.h"


extern f32 vidcomic_camera_dead_zone_x;
__asm__(".extern D_L31_001DEB4C, 4");
extern f32 vidcomic_camera_dead_zone_z;
__asm__(".extern D_L31_001DEB50, 4");
extern u8 *vidcomic_cuboid_array;
__asm__(".extern D_L31_001DF880, 4");
extern s32 vidcomic_spawner_frame_counter;
__asm__(".extern D_L31_001DF340, 16");
extern struct Hero hero;
extern vu0_v4 hero_position;
extern u8 vidcomic_view_frustum[];
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 vidcomic_camera_frame_axis(f32, f32, f32);
extern f32 ground_l30_height_below(vu0_v4 *, f32);
/* Computes the side-view camera position for a vid-comic level: x and z are fixed, follow the
   hero or hold according to the settings' modes, the distance in y widens with the cuboid, and
   the result is eased from the previous position with a dead zone. */
void vidcomic_l31_camera_update(VidcomicCameraZoneL31 *settings, vu0_v4 *target, vu0_v4 *current) {
    vu0_v4 view;
    vu0_v4 bounds;
    struct CameraBoomCollideCam *cuboid;
    struct VidcomicL31CameraCam *cam;
    struct Hero *hstate;
    struct Hero *hpos;
    f32 distance;
    f32 wanted_distance;
    f32 base_distance;
    s32 ratchet_state;

    vidcomic_view_bounds(&view.x, &view.y, &view.z, &view.w, 1.0f);
    distance = 0.0f;
    if (vidcomic_spawner_frame_counter < 5) {
        distance = 15.0f;
    }
    wanted_distance = settings->distance * 15.0f;
    base_distance = (wanted_distance < distance) ? distance : wanted_distance;
    distance = base_distance;
    if (settings->x_mode == 0) {
        target->x = settings->x_value;
    } else if (settings->x_mode == 1) {
        struct Hero *ratchet = &hero;
        target->x = vidcomic_camera_frame_axis(ratchet->pos.x, settings->x_value, view.y - view.x);
    } else {
        target->x = current->x;
    }
    hstate = &hero;
    ratchet_state = hstate->state;
    if (ratchet_state == 0x9F || (settings->z_mode != 3 && ((ratchet_state == 0x9C && hstate->unk_1B3E == 0) || ratchet_state == 0xA2 || ratchet_state == 0xAA))) {
        target->z = current->z;
    } else if (settings->z_mode == 0) {
        target->z = settings->z_value;
    } else if (settings->z_mode == 1 || settings->z_mode == 3) {
        struct Hero *ratchet = &hero;
        target->z = vidcomic_camera_frame_axis(ratchet->pos.z, settings->z_value, view.w - view.z);
    } else if (settings->z_mode == 2) {
        target->z = vidcomic_camera_frame_axis(ground_l30_height_below(&hero_position, hero_position.z - view.z), settings->z_value, view.w - view.z);
    } else {
        target->z = current->z;
    }
    if (settings->cuboid != -1) {
        cuboid = vidcomic_cuboid_array + settings->cuboid * 128;
        cuboid_xz_bounds(cuboid, &bounds.x, &bounds.y, &bounds.z, &bounds.w);
        if (settings->x_mode == 0) {
            target->x = cuboid->unk_30.x;
        }
        cam = vidcomic_view_frustum;
        if (cam->unk_B0 != 0.0f && settings->z_mode != 4) {
            f32 d;
            d = (bounds.y - bounds.x) / (cam->unk_B0 + cam->unk_B0);
            if (d < base_distance) {
                d = base_distance;
            }
            distance = d;
        }
        if (settings->z_mode == 0) {
            target->z = cuboid->unk_30.z;
        }
        if (settings->z_mode == 4) {
            struct Hero *ratchet = &hero;
            target->z = bounds.z + settings->z_value * fabs_asm((ratchet->pos.x - bounds.x) / (bounds.y - bounds.x));
        }
        cam = vidcomic_view_frustum;
        if (cam->unk_B4 != 0.0f) {
            f32 d;
            d = (bounds.w - bounds.z) / (cam->unk_B4 + cam->unk_B4);
            if (d < distance) {
                d = distance;
            }
            distance = d;
        }
    }
    hpos = &hero;
    target->y = hpos->pos.y - distance;
    if (fabs_asm(target->x - current->x) < vidcomic_camera_dead_zone_x) {
        target->x = current->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(current->x - target->x) - vidcomic_camera_dead_zone_x;
        dx = target->x - current->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        target->x = current->x + dx;
    }
    if (fabs_asm(target->z - current->z) < vidcomic_camera_dead_zone_z) {
        target->z = current->z;
    }
    *current = *target;
}
/* localdecomp:end func_L31_003ACF40 */
