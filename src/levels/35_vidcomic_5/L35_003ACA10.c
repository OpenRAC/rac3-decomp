#include "common.h"

/* localdecomp:start func_L35_003ACA10 */
/* adapted from func_L36_003B4518 (same function, matched) */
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
} C_3ACA10;

__asm__(".extern D_L35_001DF980, 4");
__asm__(".extern D_L35_001DEBCC, 4");
__asm__(".extern D_L35_001DEBD0, 4");
extern s32 D_L35_001DF440;
extern u8 D_001A4BE0[];
extern V_3ACA10 D_001A4C60;
extern u8 D_L35_001E70C0[];
extern u8 *D_L35_001DF980;
extern f32 D_L35_001DEBCC;
extern f32 D_L35_001DEBD0;
extern void func_L30_0034CDC0(f32 *, f32 *, f32 *, f32 *, f32);
extern void func_L30_0034CCD0(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 func_L30_003A9B00(f32, f32, f32);
extern f32 func_L30_003A98C8(V_3ACA10 *, f32);
/* Computes the vid-comic camera position for this frame: x and z are fixed, follow the hero or
   follow the ground depending on the settings' modes, the pull-back distance grows to fit the
   linked cuboid, and small movements are ignored. */
void func_L35_003ACA10(C_3ACA10 *settings, V_3ACA10 *out_pos, V_3ACA10 *last_pos) {
    V_3ACA10 view;
    V_3ACA10 area;
    u8 *cuboid;
    u8 *cam;
    u8 *hstate;
    u8 *hpos;
    f32 distance;
    f32 x;
    f32 min_distance;
    s32 hero_state;

    func_L30_0034CDC0(&view.x, &view.y, &view.z, &view.w, 1.0f);
    distance = 0.0f;
    if (D_L35_001DF440 < 5) {
        distance = 15.0f;
    }
    x = settings->f_04 * 15.0f;
    min_distance = (x < distance) ? distance : x;
    distance = min_distance;
    if (settings->f_10 == 0) {
        out_pos->x = settings->f_08;
    } else if (settings->f_10 == 1) {
        u8 *hero = D_001A4BE0;
        out_pos->x = func_L30_003A9B00(*(f32 *)(hero + 0x80), settings->f_08, view.y - view.x);
    } else {
        out_pos->x = last_pos->x;
    }
    hstate = D_001A4BE0;
    hero_state = *(s32 *)(hstate + 0x25C4);
    if (hero_state == 0x9F || (settings->f_14 != 3 && ((hero_state == 0x9C && *(s16 *)(hstate + 0x1B3E) == 0) || hero_state == 0xA2 || hero_state == 0xAA))) {
        out_pos->z = last_pos->z;
    } else if (settings->f_14 == 0) {
        out_pos->z = settings->f_0C;
    } else if (settings->f_14 == 1 || settings->f_14 == 3) {
        u8 *hero = D_001A4BE0;
        out_pos->z = func_L30_003A9B00(*(f32 *)(hero + 0x88), settings->f_0C, view.w - view.z);
    } else if (settings->f_14 == 2) {
        out_pos->z = func_L30_003A9B00(func_L30_003A98C8(&D_001A4C60, D_001A4C60.z - view.z), settings->f_0C, view.w - view.z);
    } else {
        out_pos->z = last_pos->z;
    }
    if (settings->f_18 != -1) {
        cuboid = D_L35_001DF980 + settings->f_18 * 128;
        func_L30_0034CCD0(cuboid, &area.x, &area.y, &area.z, &area.w);
        if (settings->f_10 == 0) {
            out_pos->x = *(f32 *)(cuboid + 0x30);
        }
        cam = D_L35_001E70C0;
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
            u8 *hero = D_001A4BE0;
            out_pos->z = area.z + settings->f_0C * fabs_asm((*(f32 *)(hero + 0x80) - area.x) / (area.y - area.x));
        }
        cam = D_L35_001E70C0;
        if (*(f32 *)(cam + 0xB4) != 0.0f) {
            f32 d;
            d = (area.w - area.z) / (*(f32 *)(cam + 0xB4) + *(f32 *)(cam + 0xB4));
            if (d < distance) {
                d = distance;
            }
            distance = d;
        }
    }
    hpos = D_001A4BE0;
    out_pos->y = *(f32 *)(hpos + 0x84) - distance;
    if (fabs_asm(out_pos->x - last_pos->x) < D_L35_001DEBCC) {
        out_pos->x = last_pos->x;
    } else {
        f32 lim;
        f32 dx;
        lim = fabs_asm(last_pos->x - out_pos->x) - D_L35_001DEBCC;
        dx = out_pos->x - last_pos->x;
        if (lim < dx) {
            dx = lim;
        } else if (dx < -lim) {
            dx = -lim;
        }
        out_pos->x = last_pos->x + dx;
    }
    if (fabs_asm(out_pos->z - last_pos->z) < D_L35_001DEBD0) {
        out_pos->z = last_pos->z;
    }
    *last_pos = *out_pos;
}
/* localdecomp:end func_L35_003ACA10 */
