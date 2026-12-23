#include "common.h"

/* localdecomp:start func_L39_00573158 */
typedef struct {
    u8 pad0[0x460];
} Ent_00573158;

extern Ent_00573158 D_L39_0024DE80[];
extern s32 D_L39_00241128;
__asm__(".extern D_L39_00241128, 16");
extern s32 D_L39_0024BB44;

/* Condition of a camera mode: returns 1 when camera class 0x20 is requested, the current camera
   is class 0 and the game mode is 0. In the first two frames of the mode it also sets the
   camera's reset timer to 1. */
s32 func_L39_00573158(u8 *camera_object, u8 *current) {
    u8 *camera = (u8 *)&D_L39_0024DE80[*(s32 *)(camera_object + 0x94)];
    u8 *hero_copy = camera + 0x150;

    if (D_L39_00241128 == 0 && *(s32 *)(hero_copy + 0xFC) == 0x20 && *(s16 *)(current + 0x86) == 0) {
        if (D_L39_0024BB44 < 2) {
            *(s32 *)(camera + 0x458) = 1;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00573158 */
