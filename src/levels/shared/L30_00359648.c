#include "common.h"

/* localdecomp:start func_L30_00359648 */
extern u8 D_001A4C60[];
extern s32 D_L30_001DDAE0;

extern int func_00382380(void *, int, int);
extern void func_L30_003582E0(int, int);

/* Level 33 events: while the hero is in one of four cuboids, copies that cuboid's value to
   D_L30_001DDAE0; shows a help message in another cuboid. */
void func_L30_00359648(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 104);
    int i;
    int *zone_value = (int *)(vars + 160);
    for (i = 0; i < 4; i++, zone_value++) {
        int cuboid = zone_value[-24];
        if (cuboid != -1 && func_00382380(D_001A4C60, cuboid, 0)) {
            D_L30_001DDAE0 = *zone_value;
        }
    }
    if (func_00382380(D_001A4C60, *(int *)(vars + 88), 0)) {
        func_L30_003582E0(3173, 80);
    }
}
/* localdecomp:end func_L30_00359648 */

/* localdecomp:start func_L30_003596E8 */
extern s32 D_00142BC0[];
extern s32 D_L30_001DDAE0;
extern s32 D_L30_001DDAE4;
extern u8 D_L30_001E8DC0[];
extern void func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
/* Level 33 start-up: clears two level values, then plays the level's opening scene unless its
   seen bit is already set, and marks the controller as waiting for it. */
void func_L30_003596E8(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 104);
    unsigned long seen_bits;
    D_L30_001DDAE0 = 0;
    D_L30_001DDAE4 = 0;
    seen_bits = D_00142BC0[0];
    if (!((seen_bits >> 3) & 1)) {
        func_00392B20(D_L30_001E8DC0, 35);
        func_00392C78(D_L30_001E8DC0);
        *(s32 *)(vars + 212) = 1;
    }
}
/* localdecomp:end func_L30_003596E8 */
