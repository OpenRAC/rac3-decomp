#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* localdecomp:start func_L39_00557FD0 */
#include "vu0.h"
typedef struct { u8 p0[0x10]; vu0_v4 pos; } O_00557FD0;
extern f32 func_0038CE68();
/* Sorts up to five mobys (does nothing for six or more) by how far each lies from the origin
   along the given direction, ignoring height, farthest along first. */
void func_L39_00557FD0(void *dir, void *origin, void *list, s32 count) {
    O_00557FD0 **mobys = list;
    vu0_v4 flat;
    f32 along[5];
    vu0_v4 delta;
    vu0_v4 tmp;
    s32 i;
    s32 j;
    f32 t;
    O_00557FD0 *o;

    if (count < 6) {
        for (i = 0; i < count; i++) {
            vec_sub_ab(&tmp, &mobys[i]->pos, origin);
            delta = tmp;
            flat = delta;
            flat.z = 0.0f;
            along[i] = func_0038CE68(&flat, dir);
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
