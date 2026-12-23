#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0053C1E8 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_0053C1E8;
extern void vec_set_length(void *, void *, f32);

/* Moves point by distance along the shot's up direction: world z unless the shot is on a
   magnetic surface (pvars +0x36 is -1). */
void mine_offset_up(void *moby, void *point, f32 distance)
{
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    V_0053C1E8 *pos = point;
    V_0053C1E8 v;

    if (*(s16 *)(pvars + 0x36) != -1) {
        pos->z += distance;
    } else {
        vec_set_length(&v, pvars + 0x20, distance);
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(*pos) : "m"(v));
    }
}
/* localdecomp:end func_L39_0053C1E8 */
