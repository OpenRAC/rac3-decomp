#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003CE450 */
#include "vu0.h"
typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28;
extern S_3C8B28 *D_001DA5F0_003CE450;
extern s32 D_001DA610[2];
extern void func_0038D728(void *, void *);
/* Advances the three rotation angles of entry idx by n steps of their speeds (65536 to a turn)
   and builds its rotation matrix at D_001DA610; probably a sky shell. */
s32 func_003CE450(s32 idx, s32 steps) {
    f32 angles[4] __attribute__((aligned(16)));
    s16 *entry = D_001DA5F0_003CE450->arr[idx];
    if (steps > 0) {
        s32 speed_x = (u16)entry[5], speed_y = (u16)entry[6], speed_z = (u16)entry[7];
        s32 a, b, c;
        s32 x = (u16)entry[2], y = (u16)entry[3], z = (u16)entry[4];
        do {
            a = x + speed_x;
            b = y + speed_y;
            c = z + speed_z;
            x = a;
            y = b;
            z = c;
        } while (--steps);
        entry[4] = c;
        entry[3] = b;
        entry[2] = a;
    }
    qzero(angles);
    if (entry[2] != 0) angles[0] = entry[2] * 9.58738019107841e-05f;
    if (entry[3] != 0) angles[1] = entry[3] * 9.58738019107841e-05f;
    if (entry[4] != 0) angles[2] = entry[4] * 9.58738019107841e-05f;
    func_0038D728(D_001DA610, angles);
}
/* localdecomp:end func_003CE450 */
