#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0039DB68 */
#include "vu0.h"
typedef int Q_0039DB68 __attribute__((mode(TI)));
typedef struct { vu0_v4 dir; s32 i10; s32 i14; s32 i18; s32 i1C; f32 f20; u8 b24; } LobbedBombVars;
typedef struct {
    u8 pad0[0x10]; vu0_v4 pos; u8 b20; u8 pad21[0xF]; u8 b30; u8 b31; s16 h32; u16 h34;
    u8 pad36[0x68 - 0x36]; LobbedBombVars *p68; u8 pad6C[0xB8 - 0x6C]; void *pB8; u8 padBC[0xF0 - 0xBC];
    f32 fF0; f32 fF4; f32 fF8; s32 iFC;
} LobbedBombMoby;
extern s32 D_001DE3A0_sda;
__asm__(".extern D_001DE3A0_sda, 4");
extern s32 D_001DE3A8_sda;
__asm__(".extern D_001DE3A8_sda, 4");
extern LobbedBombMoby *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 ballistic_launch_vz(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
extern f32 rand_range(f32, f32);
extern void moby_update_bounds(void *);

/* Spawns a thrown projectile (class 0x1960) at 'from', launched at horizontal speed 'speed' with
   the vertical speed that makes it arc onto 'to', with a random spin. Stores the thrower's
   damage flags and amount in its pvars and returns the new moby, or 0 if none was free. */
LobbedBombMoby *lobbed_bomb_spawn(vu0_v4 *from_pos, vu0_v4 *to_pos, u8 *thrower, s32 damage_flags, s32 damage, f32 speed, f32 f) {
    LobbedBombMoby *projectile = moby_spawn(0x1960, 0x80);
    LobbedBombVars *pvars;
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
        vec_set_length(&velocity, &velocity, speed);
        velocity.z = ballistic_launch_vz(&from_pos->x, &to_pos->x, 0, speed, -0.00392f);
        *(Q_0039DB68 *)&projectile->pos = *(Q_0039DB68 *)from_pos;
        *(Q_0039DB68 *)&pvars->dir = *(Q_0039DB68 *)&velocity;
        pvars->i10 = (D_001DE3A0_sda * 5 + 2) / 6;
        pvars->f20 = f;
        pvars->i1C = damage_flags;
        pvars->i18 = damage;
        pvars->i14 = (D_001DE3A8_sda * 5 + 2) / 6;
        projectile->fF0 = rand_range(-3.1415927f, 3.1415927f);
        projectile->fF4 = rand_range(-3.1415927f, 3.1415927f);
        projectile->fF8 = rand_range(-3.1415927f, 3.1415927f);
        projectile->iFC = 0;
        projectile->h34 |= 0x10;
        moby_update_bounds(projectile);
    }
    return projectile;
}
/* localdecomp:end func_L03_0039DB68 */
