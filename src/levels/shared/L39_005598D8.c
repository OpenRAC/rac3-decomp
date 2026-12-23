#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* localdecomp:start func_L39_005598D8 */
extern f32 D_L39_0024B394;
extern f32 func_0038CF38(u8 *, u8 *);
/* Returns 1 if another listed squad member is closer (horizontally) to the given one than the
   crowding distance, else 0. */
s32 func_L39_005598D8(u8 *controller, u8 *member) {
    u8 *vars = *(u8 **)(controller + 104);
    u8 *other;
    s32 i;
    if (member == 0) {
        return 0;
    }
    for (i = 0; i < *(s32 *)vars; i++) {
        other = ((u8 **)(vars + 16))[i];
        if (other != 0 && other != member && func_0038CF38(other + 16, member + 16) < D_L39_0024B394) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005598D8 */

/* localdecomp:start func_L39_00559980 */
extern s32 func_L39_005B4398(s32);
extern void func_L01_00443B88(u8 *, f32, f32);
extern s32 func_L39_005598D8(u8 *, u8 *);
extern f32 func_0038CEA8(u8 *);
extern void func_0038CF68(u8 *, u8 *, f32);
extern f32 D_L39_0024B38C;
extern f32 D_L39_0024B390;

/* Varies the five formation offsets: each has a 1 in 10 chance per call of being replaced with a
   random vector, and is halved while its member is crowded by another. */
void func_L39_00559980(u8 *controller) {
    Obj_00559980 *squad = *(Obj_00559980 **)(controller + 0x68);
    f32 shrink = 0.5f;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (func_L39_005B4398(10) == 0) {
            func_L01_00443B88(squad->item[i], D_L39_0024B38C, D_L39_0024B390);
        }
        if (func_L39_005598D8(controller, squad->ptr[i]) != 0) {
            f32 new_length = func_0038CEA8(squad->item[i]) * shrink;
            func_0038CF68(squad->item[i], squad->item[i], new_length);
        }
    }
}
/* localdecomp:end func_L39_00559980 */
