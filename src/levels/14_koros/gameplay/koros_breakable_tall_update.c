#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L14_00353718 */
__asm__(".extern D_L14_001DD570, 4");
extern s32 D_L14_001DD570;
__asm__(".extern D_L14_001DD578, 4");
extern s32 D_L14_001DD578;
__asm__(".extern D_L14_001DD550, 4");
extern s32 D_L14_001DD550;
__asm__(".extern D_L14_001DD588, 4");
extern s32 D_L14_001DD588;
__asm__(".extern D_L14_001DD580, 4");
extern s32 D_L14_001DD580;
__asm__(".extern D_L14_001DD584, 4");
extern s32 D_L14_001DD584;
extern void func_L14_003AD768(void *);
/* Glow object update: on the first frame fills its pvars with the tables of points, sizes and
   colors for 2 glows, then runs the shared glow sprite update. */
void func_L14_00353718(u8 *moby) {
    s32 *vars = *(s32 **)(moby + 0x68);
    s32 near_color, far_color;
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        near_color = D_L14_001DD580;
        far_color = D_L14_001DD584;
        vars[5] = (s32)&D_L14_001DD570;
        vars[4] = (s32)&D_L14_001DD578;
        vars[3] = 2;
        vars[1] = (s32)&D_L14_001DD550;
        vars[7] = far_color;
        vars[2] = (s32)&D_L14_001DD588;
        vars[6] = near_color;
        vars[0] = 0;
        vars[8] = near_color;
    }
    func_L14_003AD768(moby);
}
/* localdecomp:end func_L14_00353718 */

/* localdecomp:start func_L14_00353790 */
extern u8 D_L14_001D66B0;
extern s32 D_L14_001D67B8;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L02_00429840_00353790(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_L01_00459C50(s32);
extern void func_003C2880(void *);
extern void func_0038CF68(void *, void *, f32);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and
   glints, drops the level's bolts and deletes itself. Each one counts towards skill point 17,
   awarded at 100. */
void func_L14_00353790(u8 *moby) {
    vu0_v4 origin;
    vu0_v4 offset;
    vu0_v4 *origin_ptr;
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 7, &D_L14_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        origin_ptr = &origin;
        *origin_ptr = *(vu0_v4 *)(moby + 0x10);
        origin.z += 1.5f;
        func_0038CF68(&offset, moby + 0xD0, 1.0f);
        vec_add_ab(origin_ptr, origin_ptr, &offset);
        func_L02_00429840_00353790(moby, origin_ptr, 5, 0, &D_L14_001D66B0, 0x463C5028, 0, 0xA7, 1.0f, 30.0f, 1.5f, 2.5f);
        func_L01_00451E78(moby, 1, 0.0f);
        D_L14_001D67B8 = D_L14_001D67B8 + 1;
        if (D_L14_001D67B8 >= 100) {
            func_L01_00459C50(0x11);
        }
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L14_00353790 */

/* localdecomp:start func_L14_00353910 */
extern u8 D_L14_001D66B0;
extern void func_L02_00429840(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
/* Throws five glint pieces and a small particle spray from pos. The dir and n arguments have no
   effect. */
void func_L14_00353910(void *moby, void *pos, void *dir, s32 n) {
    vu0_v4 origin;
    vu0_v4 unused_dir;
    origin = *(vu0_v4 *)pos;
    unused_dir = *(vu0_v4 *)dir;
    func_L02_00429840(moby, &origin, 0.0f, 5, 0, &D_L14_001D66B0, 10.0f, 0.8f, 1.2f, 0xC850C828, 0, 0x7D);
    func_L02_003E2E38(moby, &origin, 0.0f, &D_L14_001D66B0, 10, 0, 0.050000004f, 1.5f, 3.0f, 1.0f, 1);
}
/* localdecomp:end func_L14_00353910 */

/* localdecomp:start func_L14_003539E0 */
extern u8 D_L14_001D66B0;
extern vu0_v4 D_L14_001D66B0_v __attribute__((section(".sdata")));
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L14_00353910(void *, void *, void *, s32);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and
   bursts glints and spray at three heights scaled with the moby, drops the level's bolts and
   deletes itself. */
void func_L14_003539E0(u8 *moby) {
    vu0_v4 burst_point;
    vu0_v4 burst_dir;
    vu0_v4 side;
    f32 relative_scale;
    f32 u;
    s32 n;
    if (func_L01_00447490(moby, -1, 0) != 0) {
        relative_scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        n = (s32)(relative_scale * 15.0f);
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 7, &D_L14_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        side = *(vu0_v4 *)(moby + 0xD0);
        vec_sub_ab(&side, &D_L14_001D66B0_v, &side);
        func_0038CDF8((f32 *)&burst_dir, (f32 *)(moby + 0xC0), (f32 *)&side, 0.5f);
        func_0038CF68(&burst_dir, &burst_dir, 1.0f);
        vec_add_ba(&burst_point, moby + 0x10, &burst_dir);
        func_L14_00353910(moby, &burst_point, &burst_dir, n);
        burst_point.z += relative_scale * 1.1f;
        func_L14_00353910(moby, &burst_point, &burst_dir, n);
        u = (relative_scale + relative_scale) * 1.1f;
        burst_point.z -= u;
        func_L14_00353910(moby, &burst_point, &burst_dir, n);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L14_003539E0 */

/* localdecomp:start func_L14_00353BC8 */
extern u8 D_L14_001D66B0;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L02_00429840_00353BC8(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and
   glints, drops the level's bolts and deletes itself. */
void func_L14_00353BC8(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 7, &D_L14_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L02_00429840_00353BC8(moby, moby + 0x10, 5, 0, &D_L14_001D66B0, 0x963C6428, 0, 0x7D, 2.0f, 10.0f, 1.5f, 2.0f);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L14_00353BC8 */

/* localdecomp:start func_L14_00353CD0 */
extern u8 D_L14_001D66B0;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L02_00429840_00353CD0(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and
   glints, drops the level's bolts and deletes itself. */
void func_L14_00353CD0(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 7, &D_L14_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L02_00429840_00353CD0(moby, moby + 0x10, 5, 0, &D_L14_001D66B0, 0x963C6428, 0, 0x7D, 2.0f, 10.0f, 1.5f, 2.0f);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L14_00353CD0 */

/* localdecomp:start func_L14_00353DD8 */
extern u8 D_L14_001D66B0;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L02_00429840_00353DD8(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 1) and
   glints, drops the level's bolts and deletes itself. */
void func_L14_00353DD8(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 1, &D_L14_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L02_00429840_00353DD8(moby, moby + 0x10, 5, 0, &D_L14_001D66B0, 0x963C6428, 0, 0x7D, 2.0f, 10.0f, 1.5f, 2.0f);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L14_00353DD8 */
