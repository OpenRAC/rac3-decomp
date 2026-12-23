#include "common.h"

/* localdecomp:start func_L32_003AF418 */
/* from func_L36_003B4518 (same code in level 36) */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3AF418;
typedef struct {
    u8 pad_00[4];
    f32 f_04;
    f32 f_08;
    f32 f_0C;
    s32 f_10;
    s32 f_14;
    s32 f_18;
} C_3AF418;
__asm__(".extern D_L32_001DFF00, 4");
__asm__(".extern D_L32_001DEC74, 4");
__asm__(".extern D_L32_001DEC78, 4");
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 D_L32_001DF9C0;
extern u8 D_001A4BE0[];
extern V_3AF418 D_001A4C60;
extern u8 D_L32_001E7780[];
extern u8 *D_L32_001DFF00;
extern f32 D_L32_001DEC74;
extern f32 D_L32_001DEC78;
extern void func_L30_0034CDC0(f32 *, f32 *, f32 *, f32 *, f32);
extern void func_L30_0034CCD0(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 func_L30_003A9B00(f32, f32, f32);
extern f32 func_L30_003A98C8(V_3AF418 *, f32);
/* Computes the vid-comic camera position for this frame. The settings pick how x and z follow
   (fixed value, hero-relative, or kept from the previous frame) and can name a cuboid whose
   bounds frame the shot; y is the hero's y minus a follow distance. The move from the previous
   position is limited, and the result is copied into the previous position. */
void func_L32_003AF418(C_3AF418 *settings, V_3AF418 *camera_pos, V_3AF418 *previous_pos) {
    V_3AF418 view_bounds;
    V_3AF418 cuboid_bounds;
    u8 *cuboid;
    u8 *cam;
    u8 *hero_data;
    u8 *hero_ref;
    f32 distance;
    f32 x;
    f32 min_distance;
    s32 state;

    func_L30_0034CDC0(&view_bounds.x, &view_bounds.y, &view_bounds.z, &view_bounds.w, 1.0f);
    distance = 0.0f;
    if (D_L32_001DF9C0 < 5) {
        distance = 15.0f;
    }
    x = settings->f_04 * 15.0f;
    min_distance = (x < distance) ? distance : x;
    distance = min_distance;
    if (settings->f_10 == 0) {
        camera_pos->x = settings->f_08;
    } else if (settings->f_10 == 1) {
        u8 *hero = D_001A4BE0;
        camera_pos->x = func_L30_003A9B00(*(f32 *)(hero + 0x80), settings->f_08, view_bounds.y - view_bounds.x);
    } else {
        camera_pos->x = previous_pos->x;
    }
    hero_data = D_001A4BE0;
    state = *(s32 *)(hero_data + 0x25C4);
    if (state == 0x9F || (settings->f_14 != 3 && ((state == 0x9C && *(s16 *)(hero_data + 0x1B3E) == 0) || state == 0xA2 || state == 0xAA))) {
        camera_pos->z = previous_pos->z;
    } else if (settings->f_14 == 0) {
        camera_pos->z = settings->f_0C;
    } else if (settings->f_14 == 1 || settings->f_14 == 3) {
        u8 *hero = D_001A4BE0;
        camera_pos->z = func_L30_003A9B00(*(f32 *)(hero + 0x88), settings->f_0C, view_bounds.w - view_bounds.z);
    } else if (settings->f_14 == 2) {
        camera_pos->z = func_L30_003A9B00(func_L30_003A98C8(&D_001A4C60, D_001A4C60.z - view_bounds.z), settings->f_0C, view_bounds.w - view_bounds.z);
    } else {
        camera_pos->z = previous_pos->z;
    }
    if (settings->f_18 != -1) {
        cuboid = D_L32_001DFF00 + settings->f_18 * 128;
        func_L30_0034CCD0(cuboid, &cuboid_bounds.x, &cuboid_bounds.y, &cuboid_bounds.z, &cuboid_bounds.w);
        if (settings->f_10 == 0) {
            camera_pos->x = *(f32 *)(cuboid + 0x30);
        }
        cam = D_L32_001E7780;
        if (*(f32 *)(cam + 0xB0) != 0.0f && settings->f_14 != 4) {
            f32 d;
            d = (cuboid_bounds.y - cuboid_bounds.x) / (*(f32 *)(cam + 0xB0) + *(f32 *)(cam + 0xB0));
            if (d < min_distance) {
                d = min_distance;
            }
            distance = d;
        }
        if (settings->f_14 == 0) {
            camera_pos->z = *(f32 *)(cuboid + 0x38);
        }
        if (settings->f_14 == 4) {
            u8 *hero = D_001A4BE0;
            camera_pos->z = cuboid_bounds.z + settings->f_0C * fabs_asm((*(f32 *)(hero + 0x80) - cuboid_bounds.x) / (cuboid_bounds.y - cuboid_bounds.x));
        }
        cam = D_L32_001E7780;
        if (*(f32 *)(cam + 0xB4) != 0.0f) {
            f32 d;
            d = (cuboid_bounds.w - cuboid_bounds.z) / (*(f32 *)(cam + 0xB4) + *(f32 *)(cam + 0xB4));
            if (d < distance) {
                d = distance;
            }
            distance = d;
        }
    }
    hero_ref = D_001A4BE0;
    camera_pos->y = *(f32 *)(hero_ref + 0x84) - distance;
    if (fabs_asm(camera_pos->x - previous_pos->x) < D_L32_001DEC74) {
        camera_pos->x = previous_pos->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(previous_pos->x - camera_pos->x) - D_L32_001DEC74;
        dx = camera_pos->x - previous_pos->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        camera_pos->x = previous_pos->x + dx;
    }
    if (fabs_asm(camera_pos->z - previous_pos->z) < D_L32_001DEC78) {
        camera_pos->z = previous_pos->z;
    }
    *previous_pos = *camera_pos;
}
/* localdecomp:end func_L32_003AF418 */
