#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005BA3A0 */
#include "vu0.h"
extern void vec_scale(void *, void *, f32);
extern s32 vector_to_packed_chars(f32 *);
/* Packs three angles in radians into bytes of one word, mapping -pi..pi onto 0..255. */
void pack_angles_mp(vu0_v4 *angles, s32 *packed) {
    vu0_v4 scaled;
    vu0_v4 pi_vec;

    *(vu0_q *)&pi_vec = 0;
    pi_vec.x = 3.1415925f;
    pi_vec.y = 3.1415925f;
    pi_vec.z = 3.1415925f;
    vec_add_ba(&scaled, angles, &pi_vec);
    vec_scale(&scaled, &scaled, 40.58451f);
    *packed = vector_to_packed_chars(&scaled.x);
}
/* localdecomp:end func_L39_005BA3A0 */

/* localdecomp:start func_L39_005BA418 */
#include "vu0.h"

extern void vec4_unpack_bytes(vu0_v4 *, u32);
extern void vec_scale(void *, void *, f32);

/* Unpacks a word of three angle bytes into radians from -pi to pi; the inverse of
   `pack_angles_mp`. */
void unpack_angles_mp(vu0_v4 *angles, u32 *packed) {
    vu0_v4 pi_vec;

    *(vu0_q *)&pi_vec = 0;
    pi_vec.x = 3.1415925f;
    pi_vec.y = 3.1415925f;
    pi_vec.z = 3.1415925f;
    vec4_unpack_bytes(angles, *packed);
    vec_scale(angles, angles, 0.024639942f);
    vec_sub_ab(angles, angles, &pi_vec);
}
/* localdecomp:end func_L39_005BA418 */
