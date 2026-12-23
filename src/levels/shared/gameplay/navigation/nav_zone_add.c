#include "common.h"

typedef int u128_48EF48 __attribute__((mode(TI)));
typedef struct {
    u128_48EF48 pos;
    f32 x10;
    f32 x14;
    f32 x18;
    s32 x1C;
} E_48EF48;

/* localdecomp:start func_L40_00490E98 */


extern void func_L01_004A0A78_00490E98(void *);
extern s32 D_L40_00248624;
extern u8 D_L40_002433D8[];
extern E_48EF48 D_L40_002916E0[];

/* nav_zone_add: adds a circular zone to the list D_L40_002916E0 (128 entries; func_L01_004A0A78
   is called when it is full): a position and three floats. The callers pass a fifth of the size
   as the radius. Returns the entry's id word. */
s32 func_L40_00490E98(u128_48EF48 *pos, f32 radius, f32 size, f32 f14) {
    E_48EF48 *zone;
    if (D_L40_00248624 >= 128) {
        func_L01_004A0A78_00490E98(D_L40_002433D8);
    }
    zone = &D_L40_002916E0[D_L40_00248624++];
    zone->pos = *pos;
    zone->x10 = radius;
    zone->x14 = size;
    zone->x18 = f14;
    return zone->x1C;
}
/* localdecomp:end func_L40_00490E98 */
