#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef union { int q __attribute__((mode(TI))); float f[4]; } Vector;
typedef struct {
    /* 0x00 */ int count;
    /* 0x04 */ int pad[3];
    /* 0x10 */ Vector v[1];
} VList;

LINKER_REMNANT("asm/levels", func_L06_004591D0);

/* localdecomp:start func_L06_004591F8 */
extern float vec_distance(Vector *, Vector *);
extern float vec_distance_xy(Vector *, Vector *);

/* Returns the index of the point in list closest to pos, or -1 for no list. With flag set the
   distance is in 3D, otherwise across x and y only. */
int path_nearest_point(Vector *pos, VList *path, unsigned char use_3d)
{
    Vector p;
    Vector *pp = &p;
    float best_distance = 9999999.0f;
    int best_index = -1;
    int i;
    float distance;

    p.q = pos->q;
    if (path == 0)
        return -1;
    for (i = 0; i < path->count; i++) {
        if (use_3d)
            distance = vec_distance(pp, &path->v[i]);
        else
            distance = vec_distance_xy(pp, &path->v[i]);
        if (distance < best_distance) {
            best_distance = distance;
            best_index = i;
        }
    }
    return best_index;
}
/* localdecomp:end func_L06_004591F8 */
