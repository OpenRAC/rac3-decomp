#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L01_00450F00.c, which this file was cut from */
extern void vec_rotate_by_matrix(void *, void *, void *);

/* localdecomp:start func_L01_00451020 */

/* Gives in v a vector of length x along the moby's first matrix axis (probably forward). */
void moby_axis_vector(struct Moby *moby, f32 *v, f32 length) {
    qzero(v);
    v[0] = length;
    vec_rotate_by_matrix(v, v, moby->matrix);
}
/* localdecomp:end func_L01_00451020 */

/* localdecomp:start func_L01_00451048 */
extern void vec_to_moby_space(void *, void *, f32);
extern void set_vector_length_xy(void *, void *, f32);

/* Takes a vector into the moby's frame (`vec_to_moby_space`), sets its horizontal length to f and
   turns it back into the world. */
void moby_vec_set_horizontal_length(struct Moby *moby, void *out, f32 length) {
    vec_to_moby_space(moby, out, length);
    set_vector_length_xy(out, out, length);
    vec_rotate_by_matrix(out, out, moby->matrix);
}
/* localdecomp:end func_L01_00451048 */

/* localdecomp:start func_L01_004510A8 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ float height;
} MobyAxisVectorOut;


/* Takes a vector into the moby's frame (`vec_to_moby_space`), replaces its z with f and turns it back
   into the world. */
void moby_vec_set_vertical(struct Moby *moby, MobyAxisVectorOut *out, float height)
{
    ((void (*)(u8 *a, u8 *b))vec_to_moby_space)(moby, out);
    out->height = height;
    ((void (*)(u8 *a, u8 *b, u8 *c))vec_rotate_by_matrix)(out, out, moby->matrix);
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
