#include "vu0.h"
#include "common.h"

/* localdecomp:start func_L06_00350E28 */
extern s32 D_L06_001DD2D8;
__asm__(".extern D_L06_001DD2D8, 4");
extern f32 func_0038CED8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Aims one turret cannon at a point: works out the angles from its muzzle to the target in the
   turret's frame, clamps them, stores them as the joint layer's target and drives the layer
   towards it. */
void func_L06_00350E28(u8 *moby, u8 *pvars, void *target, s32 side) {
    extern void func_L01_0040EE50(void *, void *);
    extern void func_L06_00350C50(u8 *, u8 *, s32, void *, void *, void *);
    extern void func_L06_00350D60(s32, s32, s32, f32 *);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_0038D308(void *, void *);
    extern void func_0038D5F0(void *, void *, void *);
    extern void func_003C48A8(void *, void *);
    vu0_v4 angles;
    vu0_v4 muzzle_position;
    vu0_v4 to_target;
    vu0_v4 aim_basis[3];
    vu0_v4 local_basis[3];
    vu0_v4 turret_basis[3];
    vu0_v4 muzzle_matrix[4];
    vu0_v4 side_offset;
    u8 *layer;

    func_L01_0040EE50(turret_basis, *(u8 **)(pvars + 0x260) + 0xC0);
    qzero(&angles);
    func_L06_00350C50(moby, pvars, side, muzzle_matrix, &muzzle_position, &to_target);
    vec_sub_ab(&to_target, target, &muzzle_position);
    if (side == 0) {
        func_0038CE20(&side_offset, *(u8 **)(pvars + 0x260) + 0xD0, -0.75f);
        vec_add_ab(&to_target, &side_offset, &to_target);
    } else {
        func_0038CE20(&side_offset, *(u8 **)(pvars + 0x260) + 0xD0, 0.75f);
        vec_add_ab(&to_target, &side_offset, &to_target);
    }
    angles.y = -func_0038D160(func_0038CED8(&to_target), to_target.z);
    angles.y = func_0038DAB8(angles.y, -0.22f);
    angles.z = func_0038D160(to_target.x, to_target.y);
    func_0038D308(aim_basis, &angles);
    func_0038D5F0(local_basis, turret_basis, aim_basis);
    layer = pvars + (side * 0x80 + 0x3A0);
    func_003C48A8(local_basis, layer + 0x60);
    func_L06_00350D60((s32)moby, (s32)pvars, side, (f32 *)(layer + 0x60));
    func_L01_0044E850(*(void **)(pvars + 0x260), layer, (&D_L06_001DD2D8)[side], 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L06_00350E28 */
