#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* declared by functions of L01_00450F00.c, which this file was cut from */
extern void vec_rotate_by_matrix(void *, void *, void *);

/* localdecomp:start func_L01_00451020 */
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Gives in v a vector of length x along the moby's first matrix axis (probably forward). */
void moby_axis_vector(u8 *moby, f32 *v, f32 length) {
    qzero(v);
    v[0] = length;
    vec_rotate_by_matrix(v, v, moby + 0xC0);
}
/* localdecomp:end func_L01_00451020 */

/* localdecomp:start func_L01_00451048 */
extern void vec_to_moby_space(void *, void *, f32);
extern void set_vector_length_xy(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Takes a vector into the moby's frame (`vec_to_moby_space`), sets its horizontal length to f and
   turns it back into the world. */
void moby_vec_set_horizontal_length(u8 *moby, void *out, f32 length) {
    vec_to_moby_space(moby, out, length);
    set_vector_length_xy(out, out, length);
    vec_rotate_by_matrix(out, out, moby + 192);
}
/* localdecomp:end func_L01_00451048 */

/* localdecomp:start func_L01_004510A8 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_to_moby_space(void *, void *, f32);

/* Takes a vector into the moby's frame (`vec_to_moby_space`), replaces its z with f and turns it back
   into the world. */
void moby_vec_set_vertical(u8 *moby, u8 *out, float height)
{
    ((void (*)(u8 *a, u8 *b))vec_to_moby_space)(moby, out);
    *(float *)(out + 8) = height;
    ((void (*)(u8 *a, u8 *b, u8 *c))vec_rotate_by_matrix)(out, out, moby + 192);
}
/* localdecomp:end func_L01_004510A8 */

/* localdecomp:start func_L01_004510F8 */
extern void vec_to_moby_space();
extern f32 vec_length_xy(f32 *);
/* Returns the horizontal length of a vector as seen in the moby's frame. */
f32 moby_vec_horizontal_length(s32 moby, s32 vec, s32 player) {
    f32 local[4];
    vec_to_moby_space(moby, local, vec, player);
    return vec_length_xy(local);
}
/* localdecomp:end func_L01_004510F8 */
