#include "common.h"

/* localdecomp:start func_L21_003A41F8 */
#include "vu0.h"
extern u8 D_001A4C60[];
extern vu0_v4 D_001D66E0 __attribute__((section(".sdata")));
__asm__(".extern D_001D66E0, 16");
extern void func_003C4098(void *, void *, void *, f32);
extern void func_L01_0040EE50(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_003C47E8(void *, void *);
extern void func_0038D688(void *, void *, void *);

/* Eases the look-at point at pvars +0x40 toward the hero when close (else toward a point below
   the moby) and builds the joint rotation at pvars +0x10 that aims at it. */
void func_L21_003A41F8(u8 *moby, u8 *pvars) {
    vu0_v4 delta;
    vu0_v4 up;
    vu0_v4 angles;
    vu0_v4 inverse_rotation;
    vu0_v4 moby_matrix[3];
    vu0_v4 aim_matrix[3];
    vu0_v4 aim_basis[3];
    vu0_v4 correction[3];
    vu0_v4 from;
    vu0_v4 to;

    vec_sub_ab(&delta, D_001A4C60, moby + 0x10);
    if (fabs_asm(delta.x) + fabs_asm(delta.y) + fabs_asm(delta.z) < 25.0f) {
        from = *(vu0_v4 *)(pvars + 0x40);
        to = *(vu0_v4 *)D_001A4C60;
        func_003C4098(pvars + 0x40, &from, &to, *(f32 *)(pvars + 0x54));
    } else {
        delta = *(vu0_v4 *)(moby + 0x10);
        from = *(vu0_v4 *)(pvars + 0x40);
        delta.z -= 1.0f;
        func_003C4098(pvars + 0x40, &from, &delta, *(f32 *)(pvars + 0x54));
    }
    func_L01_0040EE50(moby_matrix, moby + 0xC0);
    up = D_001D66E0;
    vec_sub_ba(&delta, pvars + 0x40, moby + 0x10);
    func_0038CF68(&aim_basis[0], &delta, 1.0f);
    func_0038CE90(&aim_basis[1], &aim_basis[0], &up);
    func_0038CF68(&aim_basis[1], &aim_basis[1], 1.0f);
    func_0038CE90(&aim_basis[2], &aim_basis[1], &aim_basis[0]);
    angles.x = 0.0f;
    angles.y = -1.5707964f;
    angles.z = 0.0f;
    angles.w = 0.0f;
    func_0038D308(correction, &angles);
    func_0038D5F0(aim_matrix, aim_basis, correction);
    func_003C47E8(pvars + 0x10, aim_matrix);
    func_003C47E8(&inverse_rotation, moby_matrix);
    func_0038D688(pvars + 0x10, pvars + 0x10, &inverse_rotation);
}
/* localdecomp:end func_L21_003A41F8 */
