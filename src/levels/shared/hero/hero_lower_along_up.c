#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_lower_along_up.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} hero_t;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
/* localdecomp:start func_L01_00510F08 */

typedef struct { vu0_q q; } HeroLowerVu0Quad;
static __inline__ void vec_add_c_00510F08(void *d, void *a, void *b) {
    vu0_q qa = ((HeroLowerVu0Quad *)a)->q, qb = ((HeroLowerVu0Quad *)b)->q, qr;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(HeroLowerVu0Quad *)d) : "j"(qr));
}
static __inline__ void vec_add_copy_00510F08(void *d, void *b, void *cd, void *cs) {
    vu0_q x, y, qc;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(HeroLowerVu0Quad *)b));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(HeroLowerVu0Quad *)d), "j"(x), "j"(x));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %1, %3\n\tsqc2 %1, %0\n\tsqc2 %4, %2" : "=m"(*(HeroLowerVu0Quad *)cd), "+j"(x), "=m"(*(HeroLowerVu0Quad *)d) : "m"(*(HeroLowerVu0Quad *)cs), "j"(y));
}
extern hero_t hero;
extern void vec_set_length(void *, void *, f32);
extern void hero_frame_set_length_xy(f32 *, f32 *, f32);
extern void hero_set_up_component(Vec4 *, Vec4 *, f32);

/* Lowers a point by depth along the hero's up: out gets the up component of point minus depth
   times up, and keeps its own position across it. In gravity mode 0 only out's z is written. */
void hero_lower_along_up(Vec4 *out, Vec4 *point, f32 depth) {
    Vec4 down;
    Vec4 point_up;
    u8 *ratchet = (u8 *)&hero;

    switch (ratchet[0x25F4]) {
    case 0:
        out->f[2] = point->f[2] - depth;
        break;
    case 1: {
        Vec4 c;
        vec_set_length(&down, ratchet + 0x2C0, -depth);
        hero_frame_set_length_xy(point_up.f, point->f, 0.0f);
        hero_set_up_component(out, out, 0.0f);
        vec_add_copy_00510F08(out, &point_up, &c, &down);
        vec_add_c_00510F08(out, out, &c);
        break;
    }
    case 2: {
        Vec4 c;
        vec_set_length(&down, ratchet + 0x2E0, depth);
        hero_frame_set_length_xy(point_up.f, point->f, 0.0f);
        hero_set_up_component(out, out, 0.0f);
        vec_add_copy_00510F08(out, &point_up, &c, &down);
        vec_add_c_00510F08(out, out, &c);
        break;
    }
    }
}
/* localdecomp:end func_L01_00510F08 */
