#include "common.h"

/* declared by functions of L20_003FF170.c, which this file was cut from */
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);

/* localdecomp:start func_L20_003FF1F8 */
/* from func_L05_0035AD60 (src/levels/shared/L05_00355DD8.c) */
#include "vu0.h"
extern f32 D_001DF624_sda;
__asm__(".extern D_001DF624_sda, 4");
extern f32 D_001DF62C_sda;
__asm__(".extern D_001DF62C_sda, 4");
extern f32 D_001DF630_sda;
__asm__(".extern D_001DF630_sda, 4");
extern s32 func_00382468(s32);
extern s32 func_L05_0035AC08(u8 *);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L05_003C8890(void *, void *, void *, void *, f32);
extern void func_003A52A0(s32, s32, void *);

/* Fires a shot from the companion moby's point 0 toward the point at pvars +0x220, with a sound.
   One time in four (and only when func_L05_0035AC08 returns 0) the aim is exact; otherwise a
   random offset is added to it. */
void func_L20_003FF1F8(u8 *moby)
{
    u8 *pvars;
    vu0_v4 muzzle;
    vu0_v4 velocity;
    vu0_v4 muzzle_offset;
    vu0_v4 aim_point;
    vu0_v4 spread;
    vu0_v4 joint_matrix[4];

    pvars = *(u8 **)(moby + 0x68);
    aim_point = *(vu0_v4 *)(pvars + 0x220);
    if (func_00382468(4) == 0 && func_L05_0035AC08(moby) == 0) {
        func_L01_00443B88(&spread, D_001DF62C_sda, D_001DF630_sda);
        if (func_00382468(2)) {
            spread.x = -spread.x;
        }
        if (func_00382468(2)) {
            spread.y = -spread.y;
        }
        vec_add_ab(&aim_point, &aim_point, &spread);
    }
    func_003C2F58(*(u8 **)(pvars + 0x3EC), 0, (u8 *)&muzzle);
    func_003C2EC0(*(void **)(pvars + 0x3EC), 0, joint_matrix);
    func_0038CF68(&muzzle_offset, joint_matrix, 0.1f);
    vec_add_ab(&muzzle, &muzzle, &muzzle_offset);
    vec_sub_ab(&velocity, &aim_point, &muzzle);
    func_0038CF68(&velocity, &velocity, D_001DF624_sda * 0.020000001f);
    func_L05_003C8890(moby, *(void **)(pvars + 0x230), &muzzle, &velocity, pvars[0x44]);
    func_003A52A0(3, 0, moby);
}
/* localdecomp:end func_L20_003FF1F8 */
