#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/level_32.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_camera_records.h"
#include "structs/vidcomic_4_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L32_003AF418 */
/* from `vidcomic_l36_camera_update` (same code in level 36) */
#include "vu0.h"
__asm__(".extern D_L32_001DFF00, 4");
__asm__(".extern D_L32_001DEC74, 4");
__asm__(".extern D_L32_001DEC78, 4");
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 ring_boss_frame_counter;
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
/* Computes the vid-comic camera position for this frame. The settings pick how x and z follow
   (fixed value, hero-relative, or kept from the previous frame) and can name a cuboid whose
   bounds frame the shot; y is the hero's y minus a follow distance. The move from the previous
   position is limited, and the result is copied into the previous position. */
void vidcomic_l32_camera_update(VidcomicCameraZoneL36 *settings, vu0_v4 *camera_pos, vu0_v4 *previous_pos) {
    vu0_v4 view_bounds;
    vu0_v4 cuboid_bounds;
    struct CameraBoomCollideCam *cuboid;
    struct VidcomicL32CameraCam *cam;
    struct Hero *hero_data;
    struct Hero *hero_ref;
    f32 distance;
    f32 x;
    f32 min_distance;
    s32 state;

    vidcomic_view_bounds(&view_bounds.x, &view_bounds.y, &view_bounds.z, &view_bounds.w, 1.0f);
    distance = 0.0f;
    if (ring_boss_frame_counter < 5) {
        distance = 15.0f;
    }
    x = settings->unk_04 * 15.0f;
    min_distance = (x < distance) ? distance : x;
    distance = min_distance;
    if (settings->unk_10 == 0) {
        camera_pos->x = settings->fraction;
    } else if (settings->unk_10 == 1) {
        struct Hero *ratchet = &hero;
        camera_pos->x = vidcomic_camera_frame_axis(ratchet->pos.x, settings->fraction, view_bounds.y - view_bounds.x);
    } else {
        camera_pos->x = previous_pos->x;
    }
    hero_data = &hero;
    state = hero_data->state;
    if (state == 0x9F || (settings->unk_14 != 3 && ((state == 0x9C && hero_data->unk_1B3E == 0) || state == 0xA2 || state == 0xAA))) {
        camera_pos->z = previous_pos->z;
    } else if (settings->unk_14 == 0) {
        camera_pos->z = settings->fraction2;
    } else if (settings->unk_14 == 1 || settings->unk_14 == 3) {
        struct Hero *ratchet = &hero;
        camera_pos->z = vidcomic_camera_frame_axis(ratchet->pos.z, settings->fraction2, view_bounds.w - view_bounds.z);
    } else if (settings->unk_14 == 2) {
        camera_pos->z = vidcomic_camera_frame_axis(ground_l30_height_below(&hero_position, hero_position.z - view_bounds.z), settings->fraction2, view_bounds.w - view_bounds.z);
    } else {
        camera_pos->z = previous_pos->z;
    }
    if (settings->unk_18 != -1) {
        cuboid = cuboid_table + settings->unk_18 * 128;
        cuboid_xz_bounds(cuboid, &cuboid_bounds.x, &cuboid_bounds.y, &cuboid_bounds.z, &cuboid_bounds.w);
        if (settings->unk_10 == 0) {
            camera_pos->x = cuboid->unk_30.x;
        }
        cam = vidcomic_view_frustum;
        if (cam->unk_B0 != 0.0f && settings->unk_14 != 4) {
            f32 d;
            d = (cuboid_bounds.y - cuboid_bounds.x) / (cam->unk_B0 + cam->unk_B0);
            if (d < min_distance) {
                d = min_distance;
            }
            distance = d;
        }
        if (settings->unk_14 == 0) {
            camera_pos->z = cuboid->unk_30.z;
        }
        if (settings->unk_14 == 4) {
            struct Hero *ratchet = &hero;
            camera_pos->z = cuboid_bounds.z + settings->fraction2 * fabs_asm((ratchet->pos.x - cuboid_bounds.x) / (cuboid_bounds.y - cuboid_bounds.x));
        }
        cam = vidcomic_view_frustum;
        if (cam->unk_B4 != 0.0f) {
            f32 d;
            d = (cuboid_bounds.w - cuboid_bounds.z) / (cam->unk_B4 + cam->unk_B4);
            if (d < distance) {
                d = distance;
            }
            distance = d;
        }
    }
    hero_ref = &hero;
    camera_pos->y = hero_ref->pos.y - distance;
    if (fabs_asm(camera_pos->x - previous_pos->x) < vidcomic_camera_dead_zone_x) {
        camera_pos->x = previous_pos->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(previous_pos->x - camera_pos->x) - vidcomic_camera_dead_zone_x;
        dx = camera_pos->x - previous_pos->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        camera_pos->x = previous_pos->x + dx;
    }
    if (fabs_asm(camera_pos->z - previous_pos->z) < vidcomic_camera_dead_zone_z) {
        camera_pos->z = previous_pos->z;
    }
    *previous_pos = *camera_pos;
}
/* localdecomp:end func_L32_003AF418 */
