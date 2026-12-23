#include "common.h"

/* localdecomp:start func_L01_0045CCD8 */
#include "vu0.h"
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern u8 D_L01_001EAA00_0045CCD8[];

/* One collision pass for a walker whose up axis follows the moby's matrix: tests its body
   sphere, and on a touch records the contact and pushes the moby out. Returns whether it did. */
s32 func_L01_0045CCD8(u8 *moby, u8 *walker) {
    f32 center[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 local_offset[4] __attribute__((aligned(16)));
    u8 *hit;

    *(vu0_q *)local_offset = 0;
    local_offset[2] = *(f32 *)(walker + 4) + *(f32 *)walker;
    *(vu0_q *)offset = *(vu0_q *)local_offset;
    func_0038D000(offset, offset, moby + 0xC0);
    vec_add_ba(center, moby + 0x10, offset);
    if (func_L01_003FB640(center, *(s32 *)(walker + 0x38) & 2, moby, *(f32 *)walker) != 0) {
        hit = D_L01_001EAA00_0045CCD8;
        *(s32 *)(walker + 0x84) = *(s32 *)(hit + 0x18);
        *(vu0_q *)(walker + 0x60) = *(vu0_q *)(hit + 0x20);
        *(vu0_q *)center = *(vu0_q *)(hit + 0x30);
        vec_sub_ab(moby + 0x10, center, offset);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045CCD8 */

/* localdecomp:start func_L01_0045CDA0 */
extern void func_003C5180_0045CDA0(void *, void *, s32);
extern void func_0038CF68(f32, void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, u8 *, s32);
extern f32 func_L01_00451580(void *);
extern u8 D_L01_001EAA00_0045CDA0[];

/* Probes the ground along the local up direction, from step-up above to step-down below the
   moby, and records its gravity height, moby and normal. */
void func_L01_0045CDA0(u8 *moby, u8 *walker) {
    f32 up[4] __attribute__((aligned(16)));
    f32 top[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    u8 *hit;

    func_003C5180_0045CDA0(moby + 0x10, up, 1);
    func_0038CF68(*(f32 *)(walker + 8) + 0.1f, top, up);
    func_0038CF68(-*(f32 *)(walker + 0xC) - 0.1f, bottom, up);
    vec_add_ba(top, top, moby + 0x10);
    vec_add_ba(bottom, bottom, moby + 0x10);
    if (func_003D3CB0(top, bottom, 0, moby, 0) != 0) {
        *(f32 *)(walker + 0x90) = func_L01_00451580(D_L01_001EAA00_0045CDA0 + 0x20);
        hit = D_L01_001EAA00_0045CDA0;
        *(s32 *)(walker + 0x88) = *(s32 *)(hit + 0x18);
        *(s32 *)(walker + 0x8C) = *(s32 *)(hit + 0x1C);
        *(s32 *)(walker + 0xD8) = -1;
        func_0038CF68(1.0f, walker + 0x50, hit + 0x40);
    } else {
        *(s32 *)(walker + 0x90) = 0;
        *(s32 *)(walker + 0xD8) = -1;
        *(s32 *)(walker + 0x88) = 0;
        *(s32 *)(walker + 0x8C) = 0;
        qzero(walker + 0x50);
    }
}
/* localdecomp:end func_L01_0045CDA0 */
