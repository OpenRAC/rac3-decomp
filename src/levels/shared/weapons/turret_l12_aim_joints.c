#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/turret_l12_aim_joints.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"


typedef struct {
    u8 pad0[0x140];
    s32 target;
    u8 pad144[0x160 - 0x144];
    u8 layer[0x1C8 - 0x160];
    f32 yaw_target;
    u8 pad1CC[0x1E0 - 0x1CC];
    u8 layer2[0x240 - 0x1E0];
    f32 pitch_target;
    u8 pad244[0x274 - 0x244];
    f32 aim_yaw;
    f32 aim_pitch;
} TurretL12AimJointsTurretAimVars;

/* declared by functions of L12_003D2E60.c, which this file was cut from */
extern void turret_l12_delete(struct Moby *, s32);
extern s32 turret_l12_find_target(s32, struct TurretFindTargetVars *, s32);
extern void turret_l12_aim_joints(struct Moby *, TurretL12AimJointsTurretAimVars *);
extern TurretHandlerIface *class_vtable_get_kind0(s32 a0, s32 a1);

/* localdecomp:start func_L12_003D36B0 */
extern void joint_layer_reset(struct Moby *a0, u8 *a1);
extern void moby_remove(struct Moby *a0);
/* Removes the turret: unhooks its two joint layers, then either passes the moby to class
   0x19E1's handler (also calling its second entry when a1 is set) or deletes it. */
void turret_l12_delete(struct Moby *moby, s32 full) {
    struct TurretDeleteVars *pvars = moby->pvar;
    TurretHandlerIface *handler;
    joint_layer_reset(moby, pvars->layer);
    joint_layer_reset(moby, pvars->layer2);
    if (pvars->unk_150 != 0) {
        handler = class_vtable_get_kind0(6625, 108);
        handler->unk_00(moby);
        if (full != 0) {
            handler->unk_04(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L12_003D36B0 */

/* localdecomp:start func_L12_003D3748 */
extern void enemy_find_target(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Looks for an enemy target using one of two search settings in the pvars (a2 non-zero picks the
   +0x260 pair, else the +0x268 pair) and returns whether one is held at pvars +0x14C. */
s32 turret_l12_find_target(s32 moby, struct TurretFindTargetVars *pvars, s32 first_set) {
    if (first_set) {
        enemy_find_target(moby, pvars->zone_260, 0, 0, 0, 1, 1, 0, 0, 0,
                      pvars->scale_264, pvars->scale_264 + pvars->scale_264, 1.0f);
    } else {
        enemy_find_target(moby, pvars->zone_268, 0, 0, 0, 1, 1, 0, 0, 0,
                      pvars->scale_26C, pvars->scale_26C + pvars->scale_26C, 1.0f);
    }
    return pvars->unk_14C != 0;
}
/* localdecomp:end func_L12_003D3748 */

/* localdecomp:start func_L12_003D37F0 */
extern struct Hero hero;
extern f32 angle_sub(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_rilgar[];
extern f32 turret_l12_yaw_rate_first;
extern f32 turret_l12_yaw_rate_second;
extern f32 turret_l12_pitch_rate_first;
extern f32 turret_l12_pitch_rate_second;
__asm__(".extern D_L12_001DEEF0, 4");
__asm__(".extern D_L12_001DEEF4, 4");
__asm__(".extern D_L12_001DEEFC, 4");
__asm__(".extern D_L12_001DEF00, 4");

/* Drives the turret's two joint layers toward its aim angles each frame, twice as strongly while
   the target is the hero in the class 0x1A17 vehicle, and probes the ground when drawn and near
   the camera. */
void turret_l12_aim_joints(struct Moby *moby, TurretL12AimJointsTurretAimVars *pvars)
{
    if (pvars->target == (s32)hero.body_moby && hero.vehicle_moby != 0 &&
        hero.vehicle_moby->oclass == 0x1A17) {
        pvars->yaw_target = angle_sub(pvars->aim_yaw, moby->rotation.z);
        joint_layer_drive(moby, pvars->layer, 0, turret_l12_yaw_rate_first * 2.0f * 1.44f, turret_l12_yaw_rate_second * 2.0f * 1.44f);
        pvars->pitch_target = pvars->aim_pitch;
        joint_layer_drive(moby, pvars->layer2, 2, turret_l12_pitch_rate_first * 2.0f * 1.44f, turret_l12_pitch_rate_second * 2.0f * 1.44f);
    } else {
        pvars->yaw_target = angle_sub(pvars->aim_yaw, moby->rotation.z);
        joint_layer_drive(moby, pvars->layer, 0, turret_l12_yaw_rate_first * 1.44f, turret_l12_yaw_rate_second * 1.44f);
        pvars->pitch_target = pvars->aim_pitch;
        joint_layer_drive(moby, pvars->layer2, 2, turret_l12_pitch_rate_first * 1.44f, turret_l12_pitch_rate_second * 1.44f);
    }
    if (moby->in_view != 0 && vec_distance_squared(camera_transform_rilgar, &moby->position) < 576.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x16;
    }
}
/* localdecomp:end func_L12_003D37F0 */
