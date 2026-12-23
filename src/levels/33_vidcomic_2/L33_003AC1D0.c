#include "common.h"

/* localdecomp:start func_L33_003AC1D0 */
/* adapted from func_L36_003B4518 (same function, matched) */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3AC1D0;
typedef struct {
    u8 pad_00[4];
    f32 distance;
    f32 x_value;
    f32 z_value;
    s32 x_mode;
    s32 z_mode;
    s32 cuboid;
} C_3AC1D0;

__asm__(".extern D_L33_001DFC00, 4");
__asm__(".extern D_L33_001DEDEC, 4");
__asm__(".extern D_L33_001DEDF0, 4");
extern s32 D_L33_001DF6C0;
extern u8 D_001A4BE0[];
extern V_3AC1D0 D_001A4C60;
extern u8 D_L33_001E7400[];
extern u8 *D_L33_001DFC00;
extern f32 D_L33_001DEDEC;
extern f32 D_L33_001DEDF0;
extern void func_L30_0034CDC0(f32 *, f32 *, f32 *, f32 *, f32);
extern void func_L30_0034CCD0(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 func_L30_003A9B00(f32, f32, f32);
extern f32 func_L30_003A98C8(V_3AC1D0 *, f32);
/* Computes the side-view camera position for a vid-comic level: x and z are fixed, follow the
   hero or hold according to the settings' modes, the distance in y widens with the cuboid, and
   the result is eased from the previous position with a dead zone. */
void func_L33_003AC1D0(C_3AC1D0 *settings, V_3AC1D0 *target, V_3AC1D0 *current) {
    V_3AC1D0 view;
    V_3AC1D0 bounds;
    u8 *cuboid;
    u8 *cam;
    u8 *hstate;
    u8 *hpos;
    f32 distance;
    f32 wanted_distance;
    f32 base_distance;
    s32 hero_state;

    func_L30_0034CDC0(&view.x, &view.y, &view.z, &view.w, 1.0f);
    distance = 0.0f;
    if (D_L33_001DF6C0 < 5) {
        distance = 15.0f;
    }
    wanted_distance = settings->distance * 15.0f;
    base_distance = (wanted_distance < distance) ? distance : wanted_distance;
    distance = base_distance;
    if (settings->x_mode == 0) {
        target->x = settings->x_value;
    } else if (settings->x_mode == 1) {
        u8 *hero = D_001A4BE0;
        target->x = func_L30_003A9B00(*(f32 *)(hero + 0x80), settings->x_value, view.y - view.x);
    } else {
        target->x = current->x;
    }
    hstate = D_001A4BE0;
    hero_state = *(s32 *)(hstate + 0x25C4);
    if (hero_state == 0x9F || (settings->z_mode != 3 && ((hero_state == 0x9C && *(s16 *)(hstate + 0x1B3E) == 0) || hero_state == 0xA2 || hero_state == 0xAA))) {
        target->z = current->z;
    } else if (settings->z_mode == 0) {
        target->z = settings->z_value;
    } else if (settings->z_mode == 1 || settings->z_mode == 3) {
        u8 *hero = D_001A4BE0;
        target->z = func_L30_003A9B00(*(f32 *)(hero + 0x88), settings->z_value, view.w - view.z);
    } else if (settings->z_mode == 2) {
        target->z = func_L30_003A9B00(func_L30_003A98C8(&D_001A4C60, D_001A4C60.z - view.z), settings->z_value, view.w - view.z);
    } else {
        target->z = current->z;
    }
    if (settings->cuboid != -1) {
        cuboid = D_L33_001DFC00 + settings->cuboid * 128;
        func_L30_0034CCD0(cuboid, &bounds.x, &bounds.y, &bounds.z, &bounds.w);
        if (settings->x_mode == 0) {
            target->x = *(f32 *)(cuboid + 0x30);
        }
        cam = D_L33_001E7400;
        if (*(f32 *)(cam + 0xB0) != 0.0f && settings->z_mode != 4) {
            f32 d;
            d = (bounds.y - bounds.x) / (*(f32 *)(cam + 0xB0) + *(f32 *)(cam + 0xB0));
            if (d < base_distance) {
                d = base_distance;
            }
            distance = d;
        }
        if (settings->z_mode == 0) {
            target->z = *(f32 *)(cuboid + 0x38);
        }
        if (settings->z_mode == 4) {
            u8 *hero = D_001A4BE0;
            target->z = bounds.z + settings->z_value * fabs_asm((*(f32 *)(hero + 0x80) - bounds.x) / (bounds.y - bounds.x));
        }
        cam = D_L33_001E7400;
        if (*(f32 *)(cam + 0xB4) != 0.0f) {
            f32 d;
            d = (bounds.w - bounds.z) / (*(f32 *)(cam + 0xB4) + *(f32 *)(cam + 0xB4));
            if (d < distance) {
                d = distance;
            }
            distance = d;
        }
    }
    hpos = D_001A4BE0;
    target->y = *(f32 *)(hpos + 0x84) - distance;
    if (fabs_asm(target->x - current->x) < D_L33_001DEDEC) {
        target->x = current->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(current->x - target->x) - D_L33_001DEDEC;
        dx = target->x - current->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        target->x = current->x + dx;
    }
    if (fabs_asm(target->z - current->z) < D_L33_001DEDF0) {
        target->z = current->z;
    }
    *current = *target;
}
/* localdecomp:end func_L33_003AC1D0 */
