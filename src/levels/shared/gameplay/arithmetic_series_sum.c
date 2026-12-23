#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003F2158 */
/* arithmetic_series_sum: sum of count terms of an arithmetic series: count * first + (count-1) * count * step / 2. */
float arithmetic_series_sum(int count, float first, float step)
{
    return (float)count * first + (float)((count - 1) * count) * step * 0.5f;
}
/* localdecomp:end func_L40_003F2158 */

/* localdecomp:start func_L40_003F2198 */
/* arithmetic_series_step: the step that makes a count-term series fall by total over its terms: -total / (count - 1). */
f32 arithmetic_series_step(s32 count, f32 total) {
    return -total / (f32) (count - 1);
}
/* localdecomp:end func_L40_003F2198 */
