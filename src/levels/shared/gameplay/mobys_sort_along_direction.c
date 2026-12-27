#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L39_00557FD0 */
#include "vu0.h"
extern f32 vec3_dot();
/* Sorts up to five mobys (does nothing for six or more) by how far each lies from the origin
   along the given direction, ignoring height, farthest along first. */
void mobys_sort_along_direction(void *dir, void *origin, void *list, s32 count) {
    struct Moby **mobys = list;
    vu0_v4 flat;
    f32 along[5];
    vu0_v4 delta;
    vu0_v4 tmp;
    s32 i;
    s32 j;
    f32 t;
    struct Moby *o;

    if (count < 6) {
        for (i = 0; i < count; i++) {
            vec_sub_ab(&tmp, &mobys[i]->position, origin);
            delta = tmp;
            flat = delta;
            flat.z = 0.0f;
            along[i] = vec3_dot(&flat, dir);
        }
        for (i = 0; i < count; i++) {
            for (j = i + 1; j < count; j++) {
                if (along[i] < along[j]) {
                    t = along[i];
                    along[i] = along[j];
                    along[j] = t;
                    o = mobys[i];
                    mobys[i] = mobys[j];
                    mobys[j] = o;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00557FD0 */
