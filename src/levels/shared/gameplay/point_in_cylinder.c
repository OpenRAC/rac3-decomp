#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0044BFC8 */
extern u8 *D_L01_001E012C;
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CED8(void *);
/* Returns 1 if the point is inside the level's cylinder volume number idx; a negative index
   gives 0. */
s32 func_L01_0044BFC8(u8 *point, s32 index) {
    vu0_v4 offset;
    vu0_v4 local;
    u8 *cylinder;
    if (index < 0)
        return 0;
    cylinder = D_L01_001E012C + index * 128;
    vec_sub_ab(&offset, point, cylinder + 48);
    offset.w = 0;
    func_0038D000(&local, &offset, cylinder + 64);
    if (func_0038CED8(&local) < 1.0f && local.z >= -1.0f && local.z <= 1.0f)
        return 1;
    return 0;
}
/* localdecomp:end func_L01_0044BFC8 */

/* localdecomp:start func_L01_0044C078 */
extern u8 *D_L01_001E0124;
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
/* Returns 1 if the point is inside the level's sphere volume number idx; a negative index gives
   0. */
s32 func_L01_0044C078(u8 *point, s32 index) {
    vu0_v4 offset;
    vu0_v4 local;
    u8 *sphere;
    if (index >= 0) {
        sphere = D_L01_001E0124 + index * 128;
        vec_sub_ab(&offset, point, sphere + 48);
        offset.w = 0;
        func_0038D000(&local, &offset, sphere + 64);
        if (func_0038CEA8(&local) < 1.0f)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0044C078 */

LINKER_REMNANT("asm/levels", func_L01_0044C0F8);

/* localdecomp:start func_L01_0044C108 */
typedef struct {
    s32 cur;
    u8 pad4[8];
    s32 count;
} Struct_001F3FC0;

extern Struct_001F3FC0 D_L01_001F3F40;
extern u8 D_L01_001F3F60[][16];
extern s32 func_L01_0040F5B8(s32, void *, void *);

/* Returns 1 if the level chunk containing the point is the current one; a point in no chunk box
   counts as chunk 0. */
s32 func_L01_0044C108(s32 point)
{
    s32 i;
    s32 chunk = 0;

    for (i = D_L01_001F3F40.count - 1; i >= 0; i--) {
        if (func_L01_0040F5B8(point, D_L01_001F3F60[i], D_L01_001F3F60[i + 2])) {
            chunk = i + 1;
            break;
        }
    }
    return chunk == D_L01_001F3F40.cur;
}
/* localdecomp:end func_L01_0044C108 */

LINKER_REMNANT("asm/levels", func_L01_0044C198);

/* localdecomp:start func_L01_0044C1B8 */
extern f32 func_0038DAB8(f32, f32);

/* Adds three angles to the three angles in angles, wrapping each. */
void func_L01_0044C1B8(f32 *angles, f32 *deltas) {
    angles[2] = func_0038DAB8(angles[2], deltas[2]);
    angles[1] = func_0038DAB8(angles[1], deltas[1]);
    angles[0] = func_0038DAB8(angles[0], deltas[0]);
}
/* localdecomp:end func_L01_0044C1B8 */

LINKER_REMNANT("asm/levels", func_L01_0044C218);
