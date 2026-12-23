#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3AB0F0;
typedef struct {
    u8 pad_00[4];
    f32 f_04;
    f32 f_08;
    f32 f_0C;
    s32 f_10;
    s32 f_14;
    s32 f_18;
} VidcomicCameraZoneUs;

/* localdecomp:start func_L35_003AB0F0 */
__asm__(".extern D_L35_001DF4C0, 16");
__asm__(".extern D_001DFA00_sda, 4");
__asm__(".extern D_001DEC0C_sda, 4");
__asm__(".extern D_001DEC10_sda, 4");
extern s32 frame_counter_vidcomic_l35_us;
extern u8 hero_us[];
extern V_3AB0F0 hero_position_us;
extern u8 vidcomic_view_frustum_l35_us[];
extern u8 *D_001DFA00_sda;
extern f32 D_001DEC0C_sda;
extern f32 D_001DEC10_sda;
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 vidcomic_camera_frame_axis(f32, f32, f32);
extern f32 ground_l30_height_below(V_3AB0F0 *, f32);

/* Computes a camera target (a1) from a camera zone record (a0): picks x, y and z either as fixed
 * values, from the hero's position or from the previous target a2, within the zone's limits. */
void vidcomic_camera_follow_us(VidcomicCameraZoneUs *a0, V_3AB0F0 *a1, V_3AB0F0 *a2) {
    V_3AB0F0 b;
    V_3AB0F0 c;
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
    if (frame_counter_vidcomic_l35_us < 5) {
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
        e = D_001DFA00_sda + a0->f_18 * 128;
        cuboid_xz_bounds(e, &c.x, &c.y, &c.z, &c.w);
        if (a0->f_10 == 0) {
            a1->x = *(f32 *)(e + 0x30);
        }
        cam = vidcomic_view_frustum_l35_us;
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
        cam = vidcomic_view_frustum_l35_us;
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
    if (fabs_asm(a1->x - a2->x) < D_001DEC0C_sda) {
        a1->x = a2->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(a2->x - a1->x) - D_001DEC0C_sda;
        dx = a1->x - a2->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        a1->x = a2->x + dx;
    }
    if (fabs_asm(a1->z - a2->z) < D_001DEC10_sda) {
        a1->z = a2->z;
    }
    *a2 = *a1;
}
/* localdecomp:end func_L35_003AB0F0 */
