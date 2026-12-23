#include "common.h"

/* localdecomp:start func_L19_00349A18 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00349A18;
typedef struct { V4_00349A18 r[4]; } M4_00349A18;

extern f32 D_L19_001DD440;
__asm__(".extern D_L19_001DD440, 4");
extern f32 D_L19_001DD444;

extern void func_0038D328(void *, void *);
extern void func_0038D5B0(void *, void *);
extern void func_003C5060(void *, void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);

/* Writes to out a point along the moby's local x axis, on the side (ahead or behind) where
   target lies. The distance is one tuned value for class 0xE87 and another for other classes. */
void func_L19_00349A18(u8 *moby, void *target, void *out) {
    V4_00349A18 local_offset;
    M4_00349A18 rotation;
    M4_00349A18 inverse;
    f32 distance;

    func_0038D328(&rotation, moby + 0xF0);
    func_0038D5B0(&inverse, &rotation);
    vec_sub_ab(&local_offset, target, moby + 0x10);
    func_003C5060(moby, &local_offset, &local_offset, 0);
    if (*(s16 *)(moby + 0xAA) == 0xE87) {
        distance = D_L19_001DD440;
    } else {
        distance = D_L19_001DD444;
    }
    if (local_offset.x < 0.0f) {
        distance = -distance;
    }
    func_0038CF68(out, &rotation, distance);
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L19_00349A18 */
