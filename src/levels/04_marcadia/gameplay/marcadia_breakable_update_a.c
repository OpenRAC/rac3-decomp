#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003EBDB8 */
typedef int u128_t_3EBDB8 __attribute__((mode(TI)));
extern u8 D_L04_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update for a breakable object: on any hit it plays a sound, throws debris, spawns a moby of
   class 0x1CC9, sprays particles with an explosion above it, drops bolts and removes itself. */
void func_L04_003EBDB8(u8 *moby) {
    vu0_v4 offset;
    vu0_v4 velocity;
    f32 size_ratio;
    u8 *spawned;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x7FF, D_L04_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        spawned = func_L01_00452460(moby, 0x1CC9, 0);
        if (spawned != 0) {
            *(s32 *)(spawned + 0x98) = *(s32 *)(*(u8 **)(spawned + 0x24) + 0x10);
        }
        size_ratio = *(f32 *)(moby + 0x2C) / 0.14969000f;
        *(u128_t_3EBDB8 *)&velocity = 0;
        velocity.z = size_ratio + size_ratio;
        offset = velocity;
        *(u128_t_3EBDB8 *)&velocity = 0;
        velocity.z = -0.14000001f;
        func_L02_003E2E38(moby, &offset, 0.1f, &velocity, 0x50, 3, 0.18f, 2.5f, 20.0f, 1.0f, 0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        func_L01_003303B8(&offset, 0, 0, 0, 0, 2, 5, 0, size_ratio, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L04_003EBDB8 */

/* localdecomp:start func_L04_003EC000 */
typedef int u128_t_3EC000 __attribute__((mode(TI)));
extern u8 D_L04_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update for a breakable object: on any hit it plays a sound, throws debris, spawns a moby of
   class 0x1F25, sprays particles with an explosion just off it along its own axes, drops bolts
   and removes itself. */
void func_L04_003EC000(u8 *moby) {
    vu0_v4 offset;
    vu0_v4 velocity;
    f32 size_ratio;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, D_L04_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_00452460(moby, 0x1F25, 0);
        size_ratio = *(f32 *)(moby + 0x2C) / 0.03721f;
        *(u128_t_3EC000 *)&offset = 0;
        offset.y = -0.3f;
        offset.z = size_ratio * 0.2f;
        func_0038D000(&offset, &offset, moby + 0xC0);
        *(u128_t_3EC000 *)&velocity = 0;
        velocity.z = -0.14000001f;
        func_L02_003E2E38(moby, &offset, 0.1f, &velocity, 0x50, 3, 0.18f, 2.5f, 20.0f, 1.0f, 0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        func_L01_003303B8(&offset, 0, 0, 0, 0, 2, 5, 0, size_ratio * 0.6f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L04_003EC000 */

/* localdecomp:start func_L04_003EC268 */
extern u8 D_L04_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update for a small breakable object: on any hit it plays a sound, throws debris, drops bolts
   and removes itself. */
void func_L04_003EC268(void *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 15, D_L04_001D66B0, 2.0f, 4.0f, 2.0f, 4.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L04_003EC268 */
