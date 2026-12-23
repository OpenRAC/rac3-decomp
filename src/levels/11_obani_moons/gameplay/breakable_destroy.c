#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L11_003BDA60 */
extern u8 D_L11_001D66B0[8];
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L05_003DC520(void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L02_00429840(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void func_L02_003E2E38(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Destroys a breakable object: plays its first sound, throws the pieces in piece_mask, drops the
   level's bolts and deletes the moby. It can also leave a moby of wreck_class in its place and
   add glints, a particle spray and an explosion, offset along direction by a distance scaled
   with the moby. */
void func_L11_003BDA60(void *moby, s32 piece_mask, void *direction, s32 unused, s32 wreck_class, s32 glints, s32 spray, s32 explosion, u32 glint_color, f32 offset_distance, f32 radius) {
    vu0_v4 dir, origin, offset, velocity;
    u8 *moby_bytes = moby;
    vu0_v4 *dir_ptr = &dir;
    *(vu0_q *)dir_ptr = *(vu0_q *)direction;
    func_003A52A0(0, 0, moby);
    func_L01_00451FE0(moby, piece_mask, D_L11_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (wreck_class) func_L05_003DC520(moby, wreck_class);
    *(vu0_q *)&origin = *(vu0_q *)(moby_bytes + 0x10);
    *(vu0_q *)&offset = *(vu0_q *)dir_ptr;
    func_0038CF68(&offset, &offset, (*(f32 *)(moby_bytes + 0x2C) / *(f32 *)(*(u8 **)(moby_bytes + 0x24) + 0x24)) * offset_distance);
    vec_add_ab(&origin, &origin, &offset);
    func_0038CF68(&velocity, dir_ptr, 0.030000001192092896f);
    if (glints) func_L02_00429840(moby, &origin, 1.0f, 15, 0, &velocity, 0.1600000113248825f, 0.5f, 1.0f, glint_color, 0, 58);
    if (spray) func_L02_003E2E38(moby, &origin, &velocity, 15, 0, 1, 1.5f, 0.020000001415610313f, 2.0f, 6.0f, 1.0f);
    if (explosion) func_L01_003303B8(&origin, 0, 0, 0, 0, 2, 5, 0, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0, radius, 0.0f, 0.0f, 0.0f);
    func_L01_00451E78(moby, 1, 0.0f);
    func_003C2880(moby);
}
/* localdecomp:end func_L11_003BDA60 */
