#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L02_003BBA80 */
void func_L01_004AA7E8(s32, s32);
/* In state 0, clears the word at +0x98, sets mode flag bits 0x41, clears 0x1000 and stops the
   moby's sounds. */
void func_L02_003BBA80(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
        func_L01_004AA7E8((s32) moby, 1);
    }
}
/* localdecomp:end func_L02_003BBA80 */

/* localdecomp:start func_L02_003BBAC0 */
typedef struct { s32 cuboid_1a, cuboid_2, cuboid_3, cuboid_1b, track_1, track_2, track_3; } T_3BBAC0;
typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0xF]; u8 f30; u8 pad31[0x37]; T_3BBAC0 *p; } S_3BBAC0;
extern u8 D_001A4C60[];
s32 func_00382380(void *, s32, s32);
void func_L01_0045F1E8(s32, s32);
void func_L01_004450F0(void *, s32, s32);
/* Music switcher: an invisible moby that watches which cuboid the hero is in and requests that
   area's track. Its state (1 to 3) is the area whose music was last chosen. */
void func_L02_003BBAC0(S_3BBAC0 *moby) {
    T_3BBAC0 *pvars = moby->p;
    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_00382380(D_001A4C60, pvars->cuboid_2, 0)) {
            func_L01_0045F1E8(pvars->track_2, -1);
            func_L01_004450F0(moby, 2, -1);
        } else if (func_00382380(D_001A4C60, pvars->cuboid_3, 0)) {
            func_L01_0045F1E8(pvars->track_3, -1);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 2:
        if (func_00382380(D_001A4C60, pvars->cuboid_1a, 0) || func_00382380(D_001A4C60, pvars->cuboid_1b, 0)) {
            func_L01_0045F1E8(pvars->track_1, -1);
            func_L01_004450F0(moby, 1, -1);
        } else if (func_00382380(D_001A4C60, pvars->cuboid_3, 0)) {
            func_L01_0045F1E8(pvars->track_3, -1);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_00382380(D_001A4C60, pvars->cuboid_1a, 0) || func_00382380(D_001A4C60, pvars->cuboid_1b, 0)) {
            func_L01_0045F1E8(pvars->track_1, -1);
            func_L01_004450F0(moby, 1, -1);
        }
        if (func_00382380(D_001A4C60, pvars->cuboid_2, 0)) {
            func_L01_0045F1E8(pvars->track_2, -1);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L02_003BBAC0 */

/* localdecomp:start func_L02_003BBC98 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 D_L02_001D66B0[2];
extern f32 D_L02_001DDFB0;
extern f32 D_L02_001DDFB4;
__asm__(".extern D_L02_001DDFB0, 4");
__asm__(".extern D_L02_001DDFB4, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of an explosive breakable: once hit it plays its sound, throws debris and particles,
   spawns an explosion at its position, drops bolts and removes itself. */
void func_L02_003BBC98(u8 *self) {
    vu0_v4 point, spread;
    f32 inverse_class_scale;

    if (func_L01_00447490(self, -1, 0) == 0) return;
    func_003A52A0(0, 0, self);
    func_L01_00451FE0(self, 0x1F, D_L02_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    func_L01_00452460(self, 0x1EA2, 0);
    inverse_class_scale = 1.0f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24);
    *(u128_t *)&point = 0;
    func_0038CE20(&point, &point, inverse_class_scale);
    *(u128_t *)&spread = 0;
    spread.z = 0.14000002f;
    func_L02_003E2E38(self, &point, &spread, 0x14, 0, 0, 0.1f, 0.18f, D_L02_001DDFB4 * inverse_class_scale * *(f32 *)(self + 0x2C), 20.0f, 1.0f);
    func_0038CE20(&point, &point, *(f32 *)(self + 0x2C));
    func_0038D000(&point, &point, self + 0xC0);
    vec_add_ab(&point, &point, self + 0x10);
    func_L01_003303B8((u8 *)&point, 0, 0, 0, 0, 2, 5, 0, D_L02_001DDFB0 * inverse_class_scale * *(f32 *)(self + 0x2C), 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
    func_L01_00451E78(self, 1, 0.0f);
    func_003C2880(self);
}
/* localdecomp:end func_L02_003BBC98 */
