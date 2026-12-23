#include "common.h"

/* localdecomp:start func_L03_0039DB68 */
#include "vu0.h"
typedef int Q_0039DB68 __attribute__((mode(TI)));
typedef struct { vu0_v4 dir; s32 i10; s32 i14; s32 i18; s32 i1C; f32 f20; u8 b24; } V_0039DB68;
typedef struct {
    u8 pad0[0x10]; vu0_v4 pos; u8 b20; u8 pad21[0xF]; u8 b30; u8 b31; s16 h32; u16 h34;
    u8 pad36[0x68 - 0x36]; V_0039DB68 *p68; u8 pad6C[0xB8 - 0x6C]; void *pB8; u8 padBC[0xF0 - 0xBC];
    f32 fF0; f32 fF4; f32 fF8; s32 iFC;
} M_0039DB68;
extern s32 D_001DE3A0_sda;
__asm__(".extern D_001DE3A0_sda, 4");
extern s32 D_001DE3A8_sda;
__asm__(".extern D_001DE3A8_sda, 4");
extern M_0039DB68 *func_003C24B0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00447878(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
extern f32 func_003824E0(f32, f32);
extern void func_003C7C38(void *);

/* Spawns a thrown projectile (class 0x1960) at 'from', launched at horizontal speed 'speed' with
   the vertical speed that makes it arc onto 'to', with a random spin. Stores the thrower's
   damage flags and amount in its pvars and returns the new moby, or 0 if none was free. */
M_0039DB68 *func_L03_0039DB68(vu0_v4 *from_pos, vu0_v4 *to_pos, u8 *thrower, s32 damage_flags, s32 damage, f32 speed, f32 f) {
    M_0039DB68 *projectile = func_003C24B0(0x1960, 0x80);
    V_0039DB68 *pvars;
    vu0_v4 velocity;
    if (projectile != 0) {
        projectile->b30 = 0xFF;
        projectile->h32 = 0x1FF;
        pvars = projectile->p68;
        projectile->b31 = 1;
        projectile->b20 = 1;
        if (thrower != 0) {
            projectile->pB8 = thrower;
            thrower[0xBC] = 0;
            pvars->b24 = 0;
        }
        vec_sub_ba(&velocity, to_pos, from_pos);
        velocity.z = 0.0f;
        func_0038CF68(&velocity, &velocity, speed);
        velocity.z = func_L01_00447878(&from_pos->x, &to_pos->x, 0, speed, -0.00392f);
        *(Q_0039DB68 *)&projectile->pos = *(Q_0039DB68 *)from_pos;
        *(Q_0039DB68 *)&pvars->dir = *(Q_0039DB68 *)&velocity;
        pvars->i10 = (D_001DE3A0_sda * 5 + 2) / 6;
        pvars->f20 = f;
        pvars->i1C = damage_flags;
        pvars->i18 = damage;
        pvars->i14 = (D_001DE3A8_sda * 5 + 2) / 6;
        projectile->fF0 = func_003824E0(-3.1415927f, 3.1415927f);
        projectile->fF4 = func_003824E0(-3.1415927f, 3.1415927f);
        projectile->fF8 = func_003824E0(-3.1415927f, 3.1415927f);
        projectile->iFC = 0;
        projectile->h34 |= 0x10;
        func_003C7C38(projectile);
    }
    return projectile;
}
/* localdecomp:end func_L03_0039DB68 */
