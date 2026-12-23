#include "common.h"

/* localdecomp:start func_L08_003B3E60 */
#include "vu0.h"

extern u8 D_001D558C;
__asm__(".extern D_001D558C, 16");
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00456160(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);

/* Update of a moby that pulses in color and, once D_001D558C is set while its pvars word +4 is
   non-zero, spawns a class 0x1BBE moby 3 units behind itself and switches to animation 3. */
void func_L08_003B3E60(u8 *moby) {
    u8 *pvars;
    u8 *spawned;
    vu0_v4 offset;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x31] != 0) {
        func_L01_00451DB8(moby, pvars, 0x80909090, 0x80404040, 0.097738445f);
    }
    if (*(s32 *)(pvars + 4) != 0) {
        if (moby[0x20] == 0) {
            if (D_001D558C != 0) {
                moby[0x20] = 1;
                spawned = func_003C24B0(0x1BBE, 0x80);
                func_0038CF68(&offset, moby + 0xC0, -3.0f);
                func_L01_00456160(spawned, moby);
                vec_add_ba(spawned + 0x10, spawned + 0x10, &offset);
                /* The result (yaw plus pi) is discarded, so the new moby keeps the same yaw. */
                func_0038DAB8(*(f32 *)(spawned + 0xF8), 3.1415927f);
                func_0038D308(spawned + 0xC0, spawned + 0xF0);
                *(f32 *)(spawned + 0x2C) = *(f32 *)(*(u8 **)(spawned + 0x24) + 0x24) * 4.0f;
                if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L08_003B3E60 */
