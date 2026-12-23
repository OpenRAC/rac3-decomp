#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003F21B8 */
#include "vu0.h"
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
__asm__(".extern D_L40_0025B9A0, 16");
extern vu0_v4 coll_line_hit_point;

/* Returns how much of the line from `from` to `to` is clear, 0 to 1. It gives 1.0 when the
   center line and two lines shifted to either side by half_width along the moby's +0xD0 axis all
   miss (coll_line); otherwise the distance from `from` to the hit point divided by the line's
   length. */
f32 line_clear_fraction(vu0_v4 *from, vu0_v4 *to, s32 mask, u8 *moby, f32 half_width) {
    vu0_v4 right_offset, left_offset, right_to, left_to, right_from, left_from;
    f32 length;

    right_offset = *(vu0_v4 *)(moby + 0xD0);
    left_offset = right_offset;
    length = vec_distance(from, to);
    if (coll_line(from, to, mask, moby, 0) == 0) {
        vec_set_length(&right_offset, &right_offset, half_width);
        vec_add_ba(&right_from, &right_offset, from);
        vec_add_ba(&right_to, &right_offset, to);
        if (coll_line(&right_from, &right_to, mask, moby, 0) == 0) {
            vec_set_length(&left_offset, &left_offset, -half_width);
            vec_add_ba(&left_from, &left_offset, from);
            vec_add_ba(&left_to, &left_offset, to);
            if (coll_line(&left_from, &left_to, mask, moby, 0) == 0) {
                return 1.0f;
            }
        }
    }
    do { do { return vec_distance(from, &coll_line_hit_point) / length; } while (0); } while (0);
}
/* localdecomp:end func_L40_003F21B8 */
