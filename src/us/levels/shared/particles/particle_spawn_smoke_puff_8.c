#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00465168 (src/levels/shared/L01_00463538.c). */
#include "common.h"
#include "vu0.h"
extern f32 tuned_puff_add_start_size_us;
extern f32 tuned_puff_blend_start_size_us;

/* localdecomp:start func_L01_00461BB8 */
#include "vu0.h"
extern f32 tuned_puff_drag_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EF8, 4");
extern f32 tuned_puff_rise_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EFC, 4");
extern f32 tuned_puff_add_end_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EEC, 4");
extern f32 tuned_puff_add_start_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EE8, 4");
extern f32 tuned_puff_blend_end_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7ECC, 4");
extern f32 tuned_puff_blend_start_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EC8, 4");
void particle_tuned_puff_update_us(u8 *self) {
    extern f32 func_00388770(void *);
    extern void func_003BEC60(void *, f32 *, f32, f32, f32, f32);
    extern void func_00388830(f32 *, f32 *, f32);
    extern u32 func_003894A0(u32, u32, f32);
    extern s32 func_003883C8(u8 *);
    extern void func_003C7CE0(u8 *);
    u8 *vars = self + 0x20;
    f32 drag;
    register f32 ratio;
    self[8] += vars[0x1E];
    vec_add_ab(self + 0x10, self + 0x10, vars);
    drag = -func_00388770(vars);
    func_003BEC60(self + 0x30, &drag, 0.0f, 0.0f, tuned_puff_drag_us * 0.00027777778450399637f, drag);
    func_00388830((f32 *)vars, (f32 *)vars, -drag);
    *(f32 *)(self + 0x18) += tuned_puff_rise_us * 0.01666666753590107f;
    ratio = (f32)*(s16 *)(self + 0xA) / (f32)vars[0x1D];
    if (vars[0x1F] & 1) {
        f32 start = tuned_puff_add_end_size_us;
        f32 end = tuned_puff_add_start_size_us;
        *(f32 *)(self + 0xC) = ((end - start) * ratio + start) * 210000.0f;
    } else {
        f32 start = tuned_puff_blend_end_size_us;
        f32 end = tuned_puff_blend_start_size_us;
        *(f32 *)(self + 0xC) = ((end - start) * ratio + start) * 210000.0f;
    }
    *(u32 *)(self + 4) = func_003894A0(*(u32 *)(vars + 0x18), *(u32 *)(vars + 0x14), ratio);
    if (*(s16 *)(self + 0xA) < 15) {
        *(u32 *)(self + 4) = func_003894A0(*(u32 *)(self + 4) & 0xFFFFFF, *(u32 *)(self + 4), (f32)*(s16 *)(self + 0xA) / 10.0f);
    }
    if (*(f32 *)(self + 0x10) < 2.0f || *(f32 *)(self + 0x10) > 1021.0f ||
        *(f32 *)(self + 0x14) < 2.0f || *(f32 *)(self + 0x14) > 1021.0f ||
        *(f32 *)(self + 0x18) < 2.0f || *(f32 *)(self + 0x18) > 1021.0f || func_003883C8(self + 0xA)) {
        func_003C7CE0(self);
    } else if (*(f32 *)(vars + 0x10) < 0.009999999776482582f) {
        (*(s16 *)(self + 0xA))--;
    }
}
/* localdecomp:end func_L01_00461BB8 */
