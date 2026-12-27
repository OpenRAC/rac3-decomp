#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L03_0039DB68 */
#include "vu0.h"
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
    LobbedBombSpawnLobbedBombVars *pvars;
    vu0_v4 velocity;
    if (projectile != 0) {
        projectile->unk_30 = 0xFF;
        projectile->unk_32 = 0x1FF;
        pvars = projectile->pvars;
        projectile->unk_31 = 1;
        projectile->unk_20 = 1;
        if (thrower != 0) {
            projectile->unk_B8 = thrower;
            thrower[0xBC] = 0;
            pvars->unk_24 = 0;
        }
        vec_sub_ba(&velocity, to_pos, from_pos);
        velocity.z = 0.0f;
        vec_set_length(&velocity, &velocity, speed);
        velocity.z = ballistic_launch_vz(&from_pos->x, &to_pos->x, 0, speed, -0.00392f);
        projectile->pos = *from_pos;
        *(vu0_q *)&pvars->dir = *(vu0_q *)&velocity;
        pvars->unk_10 = (D_001DE3A0_sda * 5 + 2) / 6;
        pvars->unk_20 = f;
        pvars->damage_flags = damage_flags;
        pvars->damage = damage;
        pvars->unk_14 = (D_001DE3A8_sda * 5 + 2) / 6;
        projectile->unk_F0 = rand_range(-3.1415927f, 3.1415927f);
        projectile->unk_F4 = rand_range(-3.1415927f, 3.1415927f);
        projectile->unk_F8 = rand_range(-3.1415927f, 3.1415927f);
        projectile->unk_FC = 0;
        projectile->unk_34 |= 0x10;
        moby_update_bounds(projectile);
    }
    return projectile;
}
/* localdecomp:end func_L03_0039DB68 */
