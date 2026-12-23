#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct {
    f32 value;
    s32 pad;
} BeamPieceCorner;

/* declared by functions of L01_0040A8B8.c, which this file was cut from */
extern void vec_scale(f32 *, f32 *, f32);

/* localdecomp:start func_L01_0040BE10 */
#include "vu0.h"

extern void vec_scale(f32 *, f32 *, f32);

/* If any of to's x, y or z is not positive, pulls it back along the line from from to just short
   of where the first of them reaches zero. */
void segment_clip_positive(f32 *from, f32 *to) {
    s32 i;
    f32 fraction;
    f32 t;
    f32 *pa;
    f32 *pb;

    if (to[0] > 0.0f && to[1] > 0.0f && to[2] > 0.0f) {
        return;
    }
    fraction = 1.0f;
    pa = from;
    pb = to;
    i = 0;
    while (i < 3) {
        if (*pb <= 0.0f) {
            t = 1.0f - *pb / (*pb - *pa);
            if (t < fraction) {
                fraction = t;
            }
        }
        i++;
        pa++;
        pb++;
    }
    vec_sub_ab(to, to, from);
    vec_scale(to, to, fraction - 0.01f);
    vec_add_ba(to, to, from);
}
/* localdecomp:end func_L01_0040BE10 */
