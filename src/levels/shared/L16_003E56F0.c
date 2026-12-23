#include "common.h"

/* localdecomp:start func_L16_003E56F0 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_003E56F0;
extern void func_0038D000(void *, void *, void *);
extern s32 func_00382498(s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern f32 D_L16_001DF484;
__asm__(".extern D_L16_001DF484, 4");
extern f32 D_L16_001DF488;
__asm__(".extern D_L16_001DF488, 4");

/* Fires two particle sprays, one to each side of the moby, then sets the timer in its pvars to a
   random delay (75 to 150 frames) before the next. */
void func_L16_003E56F0(u8 *moby) {
    V4_003E56F0 spray_dir;
    V4_003E56F0 spray_offset;
    s32 count;
    s32 *timer;

    timer = *(s32 **)(moby + 0x68);
    spray_offset = (V4_003E56F0){0.0f, 0.0f, 0.0f, 0.0f};
    spray_offset.z = D_L16_001DF484 * (1.0f / D_L16_001DF488);
    spray_dir = spray_offset;
    spray_offset = (V4_003E56F0){0.0f, 0.0f, 0.0f, 0.0f};
    spray_offset.x = 0.040000003f;
    spray_offset.z = 0.040000003f;
    func_0038D000(&spray_offset, &spray_offset, moby + 0xC0);
    count = func_00382498(3, 6);
    func_L02_003E2E38(moby, &spray_dir, 0.0f, &spray_offset, count, 0, 0, 0.040000003f, 0.7f, 15.0f, 1.0f);
    spray_offset.x = -0.040000003f;
    spray_offset.z = 0.048000004f;
    func_0038D000(&spray_offset, &spray_offset, moby + 0xC0);
    count = func_00382498(3, 6);
    func_L02_003E2E38(moby, &spray_dir, 0.0f, &spray_offset, count, 1, 0, 0.040000003f, 0.7f, 15.0f, 1.0f);
    *timer = (func_00382498(90, 180) * 5 + 2) / 6;
}
/* localdecomp:end func_L16_003E56F0 */
