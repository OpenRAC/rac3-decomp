#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_002FFF00 */
extern u8 *carry_platform;
__asm__(".extern D_L01_001DAFEC, 16");
extern f32 frame_load[];
extern void moby_carry_with_platform(u8 *, u8 *);
extern s32 func_L01_003F7EE8(void *);
extern s32 rand_below(s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);

/* Update of a loose piece: carries it along with the platform moby in `carry_platform`, if any,
   and runs drop physics. When the drop physics reports so (or, at random, while `frame_load`
   is high, probably a frame-load gauge) it starts to fade, and it is removed once faded out. */
void drop_piece_update(u8 *self) {
    if (carry_platform != 0)
        moby_carry_with_platform(self, carry_platform);
    switch (self[0x20]) {
    case 0:
        if (func_L01_003F7EE8(self) != 0 || (frame_load[0] > 0.95f && rand_below(10) == 0)) {
            moby_set_state(self, 1, -1);
            *(u16 *)(self + 0x34) |= 0x2800;
        }
        break;
    case 1:
        func_L01_003F7EE8(self);
        if (self[0x23] < 2)
            moby_remove(self);
        else
            self[0x23] -= 2;
        break;
    }
}
/* localdecomp:end func_L01_002FFF00 */

LINKER_REMNANT("asm/levels", func_L01_002FFFE8);

/* localdecomp:start func_L01_002FFFF0 */
extern u8 *moby_moving_collision(u8 *);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void matrix_multiply(void *, void *, void *);
/* Moves and turns moby by the motion that the platform's moving-collision record describes for
   this frame. Does nothing if the platform has no such record. */
void moby_carry_with_platform(u8 *moby, u8 *platform) {
    u8 carry_rotation[64];
    u8 alt_inverse[64];
    u8 alt_rotation[64];
    u8 *carry;
    carry = moby_moving_collision(platform);
    if (carry != 0) {
        matrix_from_angles(carry_rotation, carry);
        vec_add_ba(moby + 16, moby + 16, carry + 16);
        vec_sub_ab(moby + 16, moby + 16, platform + 16);
        if (*(s32 *)(carry + 60) & 2) {
            matrix_from_angles(alt_rotation, carry + 32);
            matrix_transpose_rotation(alt_inverse, alt_rotation);
            vec_rotate_by_matrix(moby + 16, moby + 16, alt_inverse);
            vec_rotate_by_matrix(moby + 16, moby + 16, platform + 192);
        } else {
            vec_rotate_by_matrix(moby + 16, moby + 16, carry_rotation);
        }
        vec_add_ba(moby + 16, moby + 16, platform + 16);
        matrix_multiply(moby + 192, carry_rotation, moby + 192);
    }
}
/* localdecomp:end func_L01_002FFFF0 */
