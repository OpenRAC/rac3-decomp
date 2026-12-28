#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* localdecomp:start func_L12_003D8C30 */
#include "vu0.h"

extern struct Hero hero;
extern f32 machine_gun_turret_aim_gain;
__asm__(".extern D_L12_001DF024, 4");
extern f32 machine_gun_turret_aim_damping;
__asm__(".extern D_L12_001DF028, 4");
extern void moby_point_position(void *, s32, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MachineGunTurretAimVarsUnk140;


/* Points the turret's joint layer at its target, with pitch limited to 30 degrees either way.
   Without a target the layer goes back to its rest angles. */
void machine_gun_turret_aim(struct Moby *moby) {
    struct MachineGunTurretAimVars *pvars = moby->pvar;
    vu0_v4 target_pos;
    vu0_v4 joint_pos;
    f32 distance;

    if (pvars->target_info.kind != 0) {
        moby_point_position(moby, 0, &joint_pos);
        if (pvars->target_info.target != 0) {
            if (pvars->target_info.target == hero.body_moby && hero.vehicle_moby != 0) {
                target_pos = pvars->target_info.position;
            } else {
                *(vu0_q *)&target_pos = ((MachineGunTurretAimVarsUnk140 *)pvars->target_info.target)->unk_10;
                target_pos.z += 0.1f;
            }
        } else {
            target_pos = pvars->target_info.position;
        }
        distance = vec_distance_xy(&target_pos, &joint_pos);
        pvars->layer.target.x = -fast_atan2(distance, joint_pos.z - target_pos.z);
        pvars->layer.target.z = angle_add(fast_atan2(joint_pos.x - target_pos.x, joint_pos.y - target_pos.y), -(moby->rotation.z - 1.5707964f));
        if (pvars->layer.target.x > DEG_TO_RAD(30.0f)) {
            pvars->layer.target.x = DEG_TO_RAD(30.0f);
        }
        if (pvars->layer.target.x < -DEG_TO_RAD(30.0f)) {
            pvars->layer.target.x = -DEG_TO_RAD(30.0f);
        }
    } else {
        qzero(&pvars->layer.target);
        pvars->layer.target.z = -1.5707964f;
    }
    joint_layer_drive(moby, &pvars->layer, 0, machine_gun_turret_aim_gain, machine_gun_turret_aim_damping);
}
/* localdecomp:end func_L12_003D8C30 */
