#include "common.h"

/* localdecomp:start func_L30_00348198 */
#include "vu0.h"

extern vu0_v4 D_L30_001E9020;

extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D160(f32, f32);

/* If the crawler's sphere overlaps the world, pushes it out to its radius from the contact point
   and points its heading at the contact. */
void func_L30_00348198(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 from_contact;

    if (func_L01_003FB640(moby + 0x10, 0x12, moby, *(f32 *)(pvars + 0x40)) != 0) {
        vec_sub_ab(&from_contact, moby + 0x10, &D_L30_001E9020);
        func_0038CF68(&from_contact, &from_contact, *(f32 *)(pvars + 0x40));
        vec_add_ba(moby + 0x10, &from_contact, &D_L30_001E9020);
        func_0038CE20(&from_contact, &from_contact, -1.0f);
        *(f32 *)(pvars + 0x48) = func_0038D160(from_contact.x, from_contact.z);
    }
}
/* localdecomp:end func_L30_00348198 */
