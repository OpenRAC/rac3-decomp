#include "common.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/shared_camera_records.h"
#include "structs/vidcomic_2_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L33_003AA940 */

__asm__(".extern D_L33_001DFC80, 4");
__asm__(".extern D_L33_001DEE2C, 4");
__asm__(".extern D_L33_001DEE30, 4");
__asm__(".extern D_L33_001DF740, 16");
extern s32 frame_counter_vidcomic_l33_us;
extern struct Hero hero_us;
extern vu0_v4 hero_position_us;
extern u8 vidcomic_view_frustum_l33_us[];
extern u8 *cuboid_table_base_us;
extern f32 vidcomic_camera_dead_zone_x_l33_us;
extern f32 vidcomic_camera_dead_zone_z_l33_us;
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 vidcomic_camera_frame_axis(f32, f32, f32);
extern f32 ground_l30_height_below(vu0_v4 *, f32);

/* Computes the camera's target values (a1) from a camera-rule record and the hero position, picking
 * x, y and z by the rule's modes and hero state, limiting movement against the previous values in
 * a2, then copies a1 to a2. */
void vidcomic_camera_update_l33_us(VidcomicCameraZoneL36 *a0, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 b;
    vu0_v4 c;
    struct CameraBoomCollideCam *e;
    struct VidcomicCameraUpdateL33Cam *cam;
    struct Hero *hstate;
    struct Hero *hpos;
    f32 h;
    f32 x;
    f32 m;
    s32 state;

    vidcomic_view_bounds(&b.x, &b.y, &b.z, &b.w, 1.0f);
    h = 0.0f;
    if (frame_counter_vidcomic_l33_us < 5) {
        h = 15.0f;
    }
    x = a0->unk_04 * 15.0f;
    m = (x < h) ? h : x;
    h = m;
    if (a0->unk_10 == 0) {
        a1->x = a0->fraction;
    } else if (a0->unk_10 == 1) {
        struct Hero *hero = &hero_us;
        a1->x = vidcomic_camera_frame_axis(hero->pos.x, a0->fraction, b.y - b.x);
    } else {
        a1->x = a2->x;
    }
    hstate = &hero_us;
    state = hstate->state;
    if (state == 0x9F || (a0->unk_14 != 3 && ((state == 0x9C && hstate->unk_1B3E == 0) || state == 0xA2 || state == 0xAA))) {
        a1->z = a2->z;
    } else if (a0->unk_14 == 0) {
        a1->z = a0->fraction2;
    } else if (a0->unk_14 == 1 || a0->unk_14 == 3) {
        struct Hero *hero = &hero_us;
        a1->z = vidcomic_camera_frame_axis(hero->pos.z, a0->fraction2, b.w - b.z);
    } else if (a0->unk_14 == 2) {
        a1->z = vidcomic_camera_frame_axis(ground_l30_height_below(&hero_position_us, hero_position_us.z - b.z), a0->fraction2, b.w - b.z);
    } else {
        a1->z = a2->z;
    }
    if (a0->unk_18 != -1) {
        e = cuboid_table_base_us + a0->unk_18 * 128;
        cuboid_xz_bounds(e, &c.x, &c.y, &c.z, &c.w);
        if (a0->unk_10 == 0) {
            a1->x = e->unk_30.x;
        }
        cam = vidcomic_view_frustum_l33_us;
        if (cam->unk_B0 != 0.0f && a0->unk_14 != 4) {
            f32 d;
            d = (c.y - c.x) / (cam->unk_B0 + cam->unk_B0);
            if (d < m) {
                d = m;
            }
            h = d;
        }
        if (a0->unk_14 == 0) {
            a1->z = e->unk_30.z;
        }
        if (a0->unk_14 == 4) {
            struct Hero *hero = &hero_us;
            a1->z = c.z + a0->fraction2 * fabs_asm((hero->pos.x - c.x) / (c.y - c.x));
        }
        cam = vidcomic_view_frustum_l33_us;
        if (cam->unk_B4 != 0.0f) {
            f32 d;
            d = (c.w - c.z) / (cam->unk_B4 + cam->unk_B4);
            if (d < h) {
                d = h;
            }
            h = d;
        }
    }
    hpos = &hero_us;
    a1->y = hpos->pos.y - h;
    if (fabs_asm(a1->x - a2->x) < vidcomic_camera_dead_zone_x_l33_us) {
        a1->x = a2->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(a2->x - a1->x) - vidcomic_camera_dead_zone_x_l33_us;
        dx = a1->x - a2->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        a1->x = a2->x + dx;
    }
    if (fabs_asm(a1->z - a2->z) < vidcomic_camera_dead_zone_z_l33_us) {
        a1->z = a2->z;
    }
    *a2 = *a1;
}
/* localdecomp:end func_L33_003AA940 */
