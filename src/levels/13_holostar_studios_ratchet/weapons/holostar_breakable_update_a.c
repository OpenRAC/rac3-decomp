#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L13_003C4AB0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C4AB0;
typedef struct {
    char _p0[0x24];
    f32 f24;
} C_3C4AB0;
typedef struct {
    char _p0[0x10];
    V4_3C4AB0 v10;
    char _p20[4];
    C_3C4AB0 *f24;
    char _p28[4];
    f32 f2C;
    char _p30[0xC0 - 0x30];
    V4_3C4AB0 vC0;
} M_3C4AB0;

extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern u8 D_L13_001D66B0[8];
__asm__(".extern D_L13_001DEB54, 4");
__asm__(".extern D_L13_001DEB50, 4");
extern f32 D_L13_001DEB54;
extern f32 D_L13_001DEB50;

/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 0x3F),
   sprays particles and sets off an explosion at a point in its own frame, drops the level's
   bolts and deletes itself. */
void func_L13_003C4AB0(M_3C4AB0 *moby) {
    V4_3C4AB0 point;
    V4_3C4AB0 velocity;
    f32 inverse_scale;

    if (func_L01_00447490(moby, -1, 0) == 0) {
        return;
    }
    func_003A52A0(0, 0, moby);
    func_L01_00451FE0(moby, 0x3F, D_L13_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    inverse_scale = 1.0f / moby->f24->f24;
    *(vu0_q *)&point = 0;
    point.x = 4.4f;
    point.y = 2.9f;
    point.z = 35.0f;
    func_0038CE20(&point, &point, inverse_scale);
    *(vu0_q *)&velocity = 0;
    velocity.z = -0.14000002f;
    func_L02_003E2E38(moby, &point, 0.1f, &velocity, 0x14, 0, 0, 0.18f, D_L13_001DEB54 * inverse_scale * moby->f2C, 20.0f, 1.0f);
    func_0038CE20(&point, &point, moby->f2C);
    func_0038D000(&point, &point, &moby->vC0);
    vec_add_ab(&point, &point, &moby->v10);
    func_L01_003303B8((u8 *)&point, 0, 0, 0, 0, 2, 5, 0, D_L13_001DEB50 * inverse_scale * moby->f2C, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
    func_L01_00451E78(moby, 1, 0.0f);
    func_003C2880(moby);
}
/* localdecomp:end func_L13_003C4AB0 */
