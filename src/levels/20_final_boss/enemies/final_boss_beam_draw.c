#include "common.h"

/* localdecomp:start func_L20_003B2698 */
#include "vu0.h"
typedef int q_003B2698 __attribute__((mode(TI)));
typedef struct { vu0_v4 pos; u8 pad1[0x1910 - 0x10]; u8 *x1910; } H_003B2698;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad1[0xE0]; } M_003B2698;
extern H_003B2698 D_001A4CB0;
extern M_003B2698 *D_L20_001E029C;
__asm__(".extern D_L20_001E029C, 16");
extern vu0_v4 D_L20_001E9BE0;
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);
extern f32 func_00382538(void);
extern void func_003D9508(void *p, s32 a, u32 color, s32 b, f32 f0, f32 f1, f32 f2);

/* Draw callback that moves and draws the boss's beam: its end swings toward the hero's vehicle,
   or toward another chosen moby when the hero is not in one, stops at the first thing it hits,
   and is drawn as two beam layers with a glow at the end. The end point is kept in the pvars. */
void func_L20_003B2698(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 origin;
    vu0_v4 joint_matrix[4];
    vu0_v4 joint_offset;
    vu0_v4 end;
    vu0_v4 aim;
    vu0_v4 to_target;
    vu0_v4 target_pos;
    u8 *vehicle;
    f32 glow_size;

    func_003C2EC0(*(void **)(pvars + 0x2E0), 1, joint_matrix);
    func_0038CF68(&joint_offset, joint_matrix, 3.0f);
    vec_add_ab(&origin, &joint_matrix[3], &joint_offset);
    target_pos = D_001A4CB0.pos;
    vehicle = D_001A4CB0.x1910;
    if (vehicle == 0) {
        M_003B2698 *target_moby = &D_L20_001E029C[*(s32 *)(pvars + 0x2DC)];
        target_pos = target_moby->pos;
    }
    vec_sub_ba(&aim, pvars + 0x300, &origin);
    vec_sub_ab(&to_target, &target_pos, &origin);
    if (vehicle != 0 && *(s16 *)(vehicle + 0xAA) == 0x107E) {
        func_003C4098(&aim, &aim, &to_target, 0.06f);
    } else {
        func_003C4098(&aim, &aim, &to_target, 0.1f);
    }
    func_0038CF68(&aim, &aim, *(f32 *)(pvars + 0x2F8) * 120.0f);
    vec_add_ab(&aim, &aim, &origin);
    if (func_003D3CB0(&origin, &aim, 2, moby, 0)) {
        end = D_L20_001E9BE0;
        *(vu0_v4 *)(pvars + 0x300) = end;
    } else {
        end = aim;
        *(vu0_v4 *)(pvars + 0x300) = end;
    }
    *(f32 *)(pvars + 0x2F0) -= func_003824E0(0.025f, 0.035f);
    if (*(f32 *)(pvars + 0x2F0) <= -8.0f) {
        *(f32 *)(pvars + 0x2F0) += 8.0f;
    }
    func_L01_0040A8C0(&origin, &end, 14, 0, *(f32 *)(pvars + 0x2FC), 0.5f, *(f32 *)(pvars + 0x2F0),
                      0x4F802060, 0x4F802060, 0x4F802060, 0x4F802060);
    func_L01_0040A8C0(&origin, &end, 14, 3, *(f32 *)(pvars + 0x2FC) * 0.5f, 0.5f, -*(f32 *)(pvars + 0x2F0),
                      0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF);
    glow_size = *(f32 *)(pvars + 0x2F4) * 0.5f;
    func_003D9508(&end, 0x31, 0x60808080, 3, glow_size, 0.08f, func_00382538());
    *(vu0_v4 *)(pvars + 0x310) = end;
}
/* localdecomp:end func_L20_003B2698 */
