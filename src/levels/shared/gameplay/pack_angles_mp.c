#include "common.h"

/* localdecomp:start func_L39_005BA3A0 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038D058(f32 *);
/* Packs three angles in radians into bytes of one word, mapping -pi..pi onto 0..255. */
void func_L39_005BA3A0(vu0_v4 *angles, s32 *packed) {
    vu0_v4 scaled;
    vu0_v4 pi_vec;

    *(vu0_q *)&pi_vec = 0;
    pi_vec.x = 3.1415925f;
    pi_vec.y = 3.1415925f;
    pi_vec.z = 3.1415925f;
    vec_add_ba(&scaled, angles, &pi_vec);
    func_0038CE20(&scaled, &scaled, 40.58451f);
    *packed = func_0038D058(&scaled.x);
}
/* localdecomp:end func_L39_005BA3A0 */

/* localdecomp:start func_L39_005BA418 */
#include "vu0.h"

extern void func_L01_0040E858(vu0_v4 *, u32);
extern void func_0038CE20(void *, void *, f32);

/* Unpacks a word of three angle bytes into radians from -pi to pi; the inverse of
   func_L39_005BA3A0. */
void func_L39_005BA418(vu0_v4 *angles, u32 *packed) {
    vu0_v4 pi_vec;

    *(vu0_q *)&pi_vec = 0;
    pi_vec.x = 3.1415925f;
    pi_vec.y = 3.1415925f;
    pi_vec.z = 3.1415925f;
    func_L01_0040E858(angles, *packed);
    func_0038CE20(angles, angles, 0.024639942f);
    vec_sub_ab(angles, angles, &pi_vec);
}
/* localdecomp:end func_L39_005BA418 */
