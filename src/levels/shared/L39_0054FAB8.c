#include "common.h"

/* localdecomp:start func_L39_0054FAB8 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

extern s32 D_L39_00241118;
extern void func_003C2F58(void *, s32, Vec4 *);
extern void func_L39_0054FE80(Vec4 *, s32, f32, f32, f32, f32);

/* Draws the Flux Rifle's scope overlay (class 0x1096) for the view of the hero that holds it. */
void func_L39_0054FAB8(u8 *rifle) {
    Vec4 scope_pos;
    u8 *pvars;

    if (rifle != 0 && *(s16 *)(rifle + 170) == 4246 && rifle[32] != 254 && rifle[32] != 253) {
        pvars = *(u8 **)(rifle + 104);
        if (pvars != 0 && (*(u8 **)(pvars + 60))[9417] == D_L39_00241118) {
            func_003C2F58(rifle, 0, &scope_pos);
            func_L39_0054FE80(&scope_pos, 120, 1.0f, 0.0f, 0.0f, 0.9f);
        }
    }
}
/* localdecomp:end func_L39_0054FAB8 */
