#include "common.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_AB690;
typedef struct {
    u8 pad_00[4];
    f32 f_04;
    f32 f_08;
    f32 f_0C;
    s32 f_10;
    s32 f_14;
    s32 f_18;
} VidcomicCameraZoneL31;

/* localdecomp:start func_L31_003AB690 */
extern f32 D_001DEB8C_sda;
__asm__(".extern D_001DEB8C_sda, 4");
extern f32 D_001DEB90_sda;
__asm__(".extern D_001DEB90_sda, 4");
extern u8 *D_001DF900_sda;
__asm__(".extern D_001DF900_sda, 4");
extern s32 vidcomic_spawner_frame_counter_us;
__asm__(".extern D_L31_001DF3C0, 16");
extern u8 hero_us[];
extern V_AB690 hero_position_us;
extern u8 vidcomic_view_frustum_l31_us[];
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 vidcomic_camera_frame_axis(f32, f32, f32);
extern f32 ground_l30_height_below(V_AB690 *, f32);

/* Computes camera target values into a1 from a config record a0 (x and z by mode, with a minimum
 * distance and hero state checks), falling back to the values in a2. */
void vidcomic_l31_camera_update(VidcomicCameraZoneL31 *a0, V_AB690 *a1, V_AB690 *a2) {
    V_AB690 b;
    V_AB690 c;
    u8 *e;
    u8 *cam;
    u8 *hstate;
    u8 *hpos;
    f32 h;
    f32 x;
    f32 m;
    s32 state;

    vidcomic_view_bounds(&b.x, &b.y, &b.z, &b.w, 1.0f);
    h = 0.0f;
    if (vidcomic_spawner_frame_counter_us < 5) {
        h = 15.0f;
    }
    x = a0->f_04 * 15.0f;
    m = (x < h) ? h : x;
    h = m;
    if (a0->f_10 == 0) {
        a1->x = a0->f_08;
    } else if (a0->f_10 == 1) {
        u8 *hero = hero_us;
        a1->x = vidcomic_camera_frame_axis(*(f32 *)(hero + 0x80), a0->f_08, b.y - b.x);
    } else {
        a1->x = a2->x;
    }
    hstate = hero_us;
    state = *(s32 *)(hstate + 0x25C4);
    if (state == 0x9F || (a0->f_14 != 3 && ((state == 0x9C && *(s16 *)(hstate + 0x1B3E) == 0) || state == 0xA2 || state == 0xAA))) {
        a1->z = a2->z;
    } else if (a0->f_14 == 0) {
        a1->z = a0->f_0C;
    } else if (a0->f_14 == 1 || a0->f_14 == 3) {
        u8 *hero = hero_us;
        a1->z = vidcomic_camera_frame_axis(*(f32 *)(hero + 0x88), a0->f_0C, b.w - b.z);
    } else if (a0->f_14 == 2) {
        a1->z = vidcomic_camera_frame_axis(ground_l30_height_below(&hero_position_us, hero_position_us.z - b.z), a0->f_0C, b.w - b.z);
    } else {
        a1->z = a2->z;
    }
    if (a0->f_18 != -1) {
        e = D_001DF900_sda + a0->f_18 * 128;
        cuboid_xz_bounds(e, &c.x, &c.y, &c.z, &c.w);
        if (a0->f_10 == 0) {
            a1->x = *(f32 *)(e + 0x30);
        }
        cam = vidcomic_view_frustum_l31_us;
        if (*(f32 *)(cam + 0xB0) != 0.0f && a0->f_14 != 4) {
            f32 d;
            d = (c.y - c.x) / (*(f32 *)(cam + 0xB0) + *(f32 *)(cam + 0xB0));
            if (d < m) {
                d = m;
            }
            h = d;
        }
        if (a0->f_14 == 0) {
            a1->z = *(f32 *)(e + 0x38);
        }
        if (a0->f_14 == 4) {
            u8 *hero = hero_us;
            a1->z = c.z + a0->f_0C * fabs_asm((*(f32 *)(hero + 0x80) - c.x) / (c.y - c.x));
        }
        cam = vidcomic_view_frustum_l31_us;
        if (*(f32 *)(cam + 0xB4) != 0.0f) {
            f32 d;
            d = (c.w - c.z) / (*(f32 *)(cam + 0xB4) + *(f32 *)(cam + 0xB4));
            if (d < h) {
                d = h;
            }
            h = d;
        }
    }
    hpos = hero_us;
    a1->y = *(f32 *)(hpos + 0x84) - h;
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
