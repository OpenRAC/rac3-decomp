#include "common.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L31_003AB690 */
extern f32 D_001DEB8C_sda;
__asm__(".extern D_001DEB8C_sda, 4");
extern f32 D_001DEB90_sda;
__asm__(".extern D_001DEB90_sda, 4");
extern u8 *D_001DF900_sda;
__asm__(".extern D_001DF900_sda, 4");
extern s32 vidcomic_spawner_frame_counter_us;
__asm__(".extern D_L31_001DF3C0, 16");
extern struct Hero hero_us;
extern vu0_v4 hero_position_us;
extern u8 vidcomic_view_frustum_l31_us[];
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 vidcomic_camera_frame_axis(f32, f32, f32);
extern f32 ground_l30_height_below(vu0_v4 *, f32);

/* Computes camera target values into a1 from a config record a0 (x and z by mode, with a minimum
 * distance and hero state checks), falling back to the values in a2. */
void vidcomic_l31_camera_update_us(VidcomicCameraZoneL36 *a0, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 b;
    vu0_v4 c;
    struct CameraBoomCollideCam *e;
    struct VidcomicL31CameraCam *cam;
    struct Hero *hstate;
    struct Hero *hpos;
    f32 h;
    f32 x;
    f32 m;
    s32 state;

    vidcomic_view_bounds(&b.x, &b.y, &b.z, &b.w, 1.0f);
    h = 0.0f;
    if (vidcomic_spawner_frame_counter_us < 5) {
        h = 15.0f;
    }
    x = a0->distance * 15.0f;
    m = (x < h) ? h : x;
    h = m;
    if (a0->x_mode == 0) {
        a1->x = a0->fraction;
    } else if (a0->x_mode == 1) {
        struct Hero *hero = &hero_us;
        a1->x = vidcomic_camera_frame_axis(hero->pos.x, a0->fraction, b.y - b.x);
    } else {
        a1->x = a2->x;
    }
    hstate = &hero_us;
    state = hstate->state;
    if (state == 0x9F || (a0->z_mode != 3 && ((state == 0x9C && hstate->unk_1B3E == 0) || state == 0xA2 || state == 0xAA))) {
        a1->z = a2->z;
    } else if (a0->z_mode == 0) {
        a1->z = a0->fraction2;
    } else if (a0->z_mode == 1 || a0->z_mode == 3) {
        struct Hero *hero = &hero_us;
        a1->z = vidcomic_camera_frame_axis(hero->pos.z, a0->fraction2, b.w - b.z);
    } else if (a0->z_mode == 2) {
        a1->z = vidcomic_camera_frame_axis(ground_l30_height_below(&hero_position_us, hero_position_us.z - b.z), a0->fraction2, b.w - b.z);
    } else {
        a1->z = a2->z;
    }
    if (a0->cuboid != -1) {
        e = D_001DF900_sda + a0->cuboid * 128;
        cuboid_xz_bounds(e, &c.x, &c.y, &c.z, &c.w);
        if (a0->x_mode == 0) {
            a1->x = e->pos.x;
        }
        cam = vidcomic_view_frustum_l31_us;
        if (cam->unk_B0 != 0.0f && a0->z_mode != 4) {
            f32 d;
            d = (c.y - c.x) / (cam->unk_B0 + cam->unk_B0);
#ifdef VERSION_KR
            {
                f32 low;
                if (m <= d) low = d;
                else low = m;
                h = low;
            }
#else
            if (d < m) {
                d = m;
            }
            h = d;
#endif
        }
        if (a0->z_mode == 0) {
            a1->z = e->pos.z;
        }
        if (a0->z_mode == 4) {
            struct Hero *hero = &hero_us;
            a1->z = c.z + a0->fraction2 * fabs_asm((hero->pos.x - c.x) / (c.y - c.x));
        }
        cam = vidcomic_view_frustum_l31_us;
        if (cam->unk_B4 != 0.0f) {
            f32 d;
            d = (c.w - c.z) / (cam->unk_B4 + cam->unk_B4);
#ifdef VERSION_KR
            {
                f32 low;
                if (h <= d) low = d;
                else low = h;
                h = low;
            }
#else
            if (d < h) {
                d = h;
            }
            h = d;
#endif
        }
    }
    hpos = &hero_us;
    a1->y = hpos->pos.y - h;
    if (fabs_asm(a1->x - a2->x) < D_001DEB8C_sda) {
        a1->x = a2->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(a2->x - a1->x) - D_001DEB8C_sda;
        dx = a1->x - a2->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        a1->x = a2->x + dx;
    }
    if (fabs_asm(a1->z - a2->z) < D_001DEB90_sda) {
        a1->z = a2->z;
    }
    *a2 = *a1;
}
/* localdecomp:end func_L31_003AB690 */
