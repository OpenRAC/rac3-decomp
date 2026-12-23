#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/level_35.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L35_003ACA10 */
/* adapted from `vidcomic_l36_camera_update` (same function, matched) */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3ACA10;
typedef struct {
    u8 pad_00[4];
    f32 f_04;
    f32 f_08;
    f32 f_0C;
    s32 f_10;
    s32 f_14;
    s32 f_18;
} VidcomicCameraZoneL35;

__asm__(".extern D_L35_001DF980, 4");
__asm__(".extern D_L35_001DEBCC, 4");
__asm__(".extern D_L35_001DEBD0, 4");
extern s32 frame_counter;
extern u8 hero[];
extern V_3ACA10 hero_position;
extern u8 vidcomic_view_frustum[];
extern u8 *cuboid_table;
extern f32 vidcomic_camera_dead_zone_x;
extern f32 vidcomic_camera_dead_zone_z;
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 vidcomic_camera_frame_axis(f32, f32, f32);
extern f32 ground_l30_height_below(V_3ACA10 *, f32);
/* Computes the vid-comic camera position for this frame: x and z are fixed, follow the hero or
   follow the ground depending on the settings' modes, the pull-back distance grows to fit the
   linked cuboid, and small movements are ignored. */
void vidcomic_camera_follow(VidcomicCameraZoneL35 *settings, V_3ACA10 *out_pos, V_3ACA10 *last_pos) {
    V_3ACA10 view;
    V_3ACA10 area;
    u8 *cuboid;
    u8 *cam;
    u8 *hstate;
    u8 *hpos;
    f32 distance;
    f32 x;
    f32 min_distance;
    s32 ratchet_state;

    vidcomic_view_bounds(&view.x, &view.y, &view.z, &view.w, 1.0f);
    distance = 0.0f;
    if (frame_counter < 5) {
        distance = 15.0f;
    }
    x = settings->f_04 * 15.0f;
    min_distance = (x < distance) ? distance : x;
    distance = min_distance;
    if (settings->f_10 == 0) {
        out_pos->x = settings->f_08;
    } else if (settings->f_10 == 1) {
        u8 *ratchet = hero;
        out_pos->x = vidcomic_camera_frame_axis(*(f32 *)(ratchet + 0x80), settings->f_08, view.y - view.x);
    } else {
        out_pos->x = last_pos->x;
    }
    hstate = hero;
    ratchet_state = *(s32 *)(hstate + 0x25C4);
    if (ratchet_state == 0x9F || (settings->f_14 != 3 && ((ratchet_state == 0x9C && *(s16 *)(hstate + 0x1B3E) == 0) || ratchet_state == 0xA2 || ratchet_state == 0xAA))) {
        out_pos->z = last_pos->z;
    } else if (settings->f_14 == 0) {
        out_pos->z = settings->f_0C;
    } else if (settings->f_14 == 1 || settings->f_14 == 3) {
        u8 *ratchet = hero;
        out_pos->z = vidcomic_camera_frame_axis(*(f32 *)(ratchet + 0x88), settings->f_0C, view.w - view.z);
    } else if (settings->f_14 == 2) {
        out_pos->z = vidcomic_camera_frame_axis(ground_l30_height_below(&hero_position, hero_position.z - view.z), settings->f_0C, view.w - view.z);
    } else {
        out_pos->z = last_pos->z;
    }
    if (settings->f_18 != -1) {
        cuboid = cuboid_table + settings->f_18 * 128;
        cuboid_xz_bounds(cuboid, &area.x, &area.y, &area.z, &area.w);
        if (settings->f_10 == 0) {
            out_pos->x = *(f32 *)(cuboid + 0x30);
        }
        cam = vidcomic_view_frustum;
        if (*(f32 *)(cam + 0xB0) != 0.0f && settings->f_14 != 4) {
            f32 d;
            d = (area.y - area.x) / (*(f32 *)(cam + 0xB0) + *(f32 *)(cam + 0xB0));
            if (d < min_distance) {
                d = min_distance;
            }
            distance = d;
        }
        if (settings->f_14 == 0) {
            out_pos->z = *(f32 *)(cuboid + 0x38);
        }
        if (settings->f_14 == 4) {
            u8 *ratchet = hero;
            out_pos->z = area.z + settings->f_0C * fabs_asm((*(f32 *)(ratchet + 0x80) - area.x) / (area.y - area.x));
        }
        cam = vidcomic_view_frustum;
        if (*(f32 *)(cam + 0xB4) != 0.0f) {
            f32 d;
            d = (area.w - area.z) / (*(f32 *)(cam + 0xB4) + *(f32 *)(cam + 0xB4));
            if (d < distance) {
                d = distance;
            }
            distance = d;
        }
    }
    hpos = hero;
    out_pos->y = *(f32 *)(hpos + 0x84) - distance;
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
