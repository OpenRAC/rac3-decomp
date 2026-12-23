#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x60]; u8 x60; } TurretShieldVars;
typedef struct { u8 pad[0x68]; TurretShieldVars *x68; } TurretShieldMoby;
typedef struct { u8 pad[0x70]; u8 x70[0x100]; s32 x170; u8 pad174[0x18C - 0x174]; TurretShieldMoby *x18C; } TurretHitVars;
typedef struct { u8 pad[0xA8]; u8 xA8; } HitTurretMoby;

typedef struct { s32 x0; f32 x4; s32 x8; f32 xC; u8 pad10[0x20 - 0x10]; s32 x20; s32 x24; u8 pad28[0x3C - 0x28]; s32 x3C; u8 pad40[0x54 - 0x40]; s32 x54; } Src_003D9000;
typedef struct { u8 pad[0x68]; Src_003D9000 *x68; } Req_003D9000;
typedef struct { u8 pad[0x160]; f32 x160; s32 x164; f32 x168; s32 x16C; s32 x170; s32 x174; u8 pad178[0x180 - 0x178]; s32 x180; s32 x184; } TurretSightVars;
typedef struct { u8 pad[0x68]; TurretSightVars *x68; } Obj_003D9000;

/* localdecomp:start func_L12_003D8C30 */
#include "vu0.h"
typedef int u128_003D8C30 __attribute__((mode(TI)));
typedef struct TurretAimVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) TurretAimVector;

typedef struct TurretAimHeroGlobals {
    u8 pad0[0x19E0];
    s32 x19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    u8 *x25C0;
} TurretAimHeroGlobals;
extern TurretAimHeroGlobals hero;
extern f32 machine_gun_turret_aim_gain;
__asm__(".extern D_L12_001DF024, 4");
extern f32 machine_gun_turret_aim_damping;
__asm__(".extern D_L12_001DF028, 4");
extern void moby_point_position(void *, s32, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Points the turret's joint layer at its target, with pitch limited to 30 degrees either way.
   Without a target the layer goes back to its rest angles. */
void machine_gun_turret_aim(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    TurretAimVector target_pos;
    TurretAimVector joint_pos;
    f32 distance;

    if (*(s16 *)(pvars + 0x14C) != 0) {
        moby_point_position(moby, 0, &joint_pos);
        if (*(u8 **)(pvars + 0x140) != 0) {
            if (*(u8 **)(pvars + 0x140) == hero.x25C0 && hero.x19E0 != 0) {
                *(u128_003D8C30 *)&target_pos = *(u128_003D8C30 *)(pvars + 0x130);
            } else {
                *(u128_003D8C30 *)&target_pos = *(u128_003D8C30 *)(*(u8 **)(pvars + 0x140) + 0x10);
                target_pos.z += 0.1f;
            }
        } else {
            *(u128_003D8C30 *)&target_pos = *(u128_003D8C30 *)(pvars + 0x130);
        }
        distance = vec_distance_xy(&target_pos, &joint_pos);
        *(f32 *)(pvars + 0x200) = -fast_atan2(distance, joint_pos.z - target_pos.z);
        *(f32 *)(pvars + 0x208) = angle_add(fast_atan2(joint_pos.x - target_pos.x, joint_pos.y - target_pos.y), -(*(f32 *)(moby + 0xF8) - 1.5707964f));
        if (*(f32 *)(pvars + 0x200) > 0.5235988f) {
            *(f32 *)(pvars + 0x200) = 0.5235988f;
        }
        if (*(f32 *)(pvars + 0x200) < -0.5235988f) {
            *(f32 *)(pvars + 0x200) = -0.5235988f;
        }
    } else {
        qzero(pvars + 0x200);
        *(f32 *)(pvars + 0x208) = -1.5707964f;
    }
    joint_layer_drive(moby, pvars + 0x1A0, 0, machine_gun_turret_aim_gain, machine_gun_turret_aim_damping);
}
/* localdecomp:end func_L12_003D8C30 */
