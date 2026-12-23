#include "common.h"

/* localdecomp:start func_L20_003F4520 */
extern s32 D_L20_001DF430;
extern s32 D_L20_001DF434;
extern s32 D_L20_001DF438;
extern s32 D_L20_001DF43C;
extern s32 D_L20_001DF440;
extern s32 D_L20_001DF444;
extern s32 D_L20_001DF448;
extern s32 D_L20_001DF44C;
extern s32 D_L20_001DF450;
extern s32 D_L20_001DF454;

/* Looks up the two values and the flag for set *selector (0 to 4) from a table of globals; other
   values write nothing, and set 0 leaves the flag alone. The values are used as particle colors. */
void func_L20_003F4520(s32 *selector, s32 *colour_a, s32 *colour_b, s32 *flag) {
    switch (*selector) {
    case 0:
        *colour_a = D_L20_001DF430;
        *colour_b = D_L20_001DF434;
        break;
    case 1:
        *colour_a = D_L20_001DF438;
        *colour_b = D_L20_001DF43C;
        *flag = 0;
        break;
    case 2:
        *colour_a = D_L20_001DF440;
        *colour_b = D_L20_001DF444;
        *flag = 1;
        break;
    case 3:
        *colour_a = D_L20_001DF448;
        *colour_b = D_L20_001DF44C;
        *flag = 0;
        break;
    case 4:
        *colour_a = D_L20_001DF450;
        *colour_b = D_L20_001DF454;
        *flag = 0;
        break;
    }
}
/* localdecomp:end func_L20_003F4520 */
