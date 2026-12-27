#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/hero_types.h"
/* localdecomp:start func_L01_00510F08 */

typedef struct {
    /* 0x00 */ vu0_q q;
} HeroLowerVu0Quad;
static __inline__ void vec_add_c_00510F08(void *d, HeroLowerVu0Quad *a, HeroLowerVu0Quad *b) {
    vu0_q qa = a->q, qb = b->q, qr;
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
extern struct Hero hero;
extern void vec_set_length(void *, void *, f32);
extern void hero_frame_set_length_xy(f32 *, f32 *, f32);
extern void hero_set_up_component(GatlingVec4 *, GatlingVec4 *, f32);

/* Lowers a point by depth along the hero's up: out gets the up component of point minus depth
   times up, and keeps its own position across it. In gravity mode 0 only out's z is written. */
void hero_lower_along_up(GatlingVec4 *out, GatlingVec4 *point, f32 depth) {
    GatlingVec4 down;
    GatlingVec4 point_up;
    struct Hero *ratchet = &hero;

    switch (ratchet->gravity_mode) {
    case 0:
        out->f[2] = point->f[2] - depth;
        break;
    case 1: {
        GatlingVec4 c;
        vec_set_length(&down, &ratchet->ground_normal, -depth);
        hero_frame_set_length_xy(point_up.f, point->f, 0.0f);
        hero_set_up_component(out, out, 0.0f);
        vec_add_copy_00510F08(out, &point_up, &c, &down);
        vec_add_c_00510F08(out, out, &c);
        break;
    }
    case 2: {
        GatlingVec4 c;
        vec_set_length(&down, &ratchet->down, depth);
        hero_frame_set_length_xy(point_up.f, point->f, 0.0f);
        hero_set_up_component(out, out, 0.0f);
        vec_add_copy_00510F08(out, &point_up, &c, &down);
        vec_add_c_00510F08(out, out, &c);
        break;
    }
    }
}
/* localdecomp:end func_L01_00510F08 */
