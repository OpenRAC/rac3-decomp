#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L12_003D1BE8 */


extern struct Hero D_001A4BE0_003D1BE8;
extern f32 angle_sub_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_rilgar_us[];
extern f32 D_001DEF30_sda;
extern f32 D_001DEF34_sda;
extern f32 D_001DEF3C_sda;
extern f32 D_001DEF40_sda;
__asm__(".extern D_001DEF30_sda, 4");
__asm__(".extern D_001DEF34_sda, 4");
__asm__(".extern D_001DEF3C_sda, 4");
__asm__(".extern D_001DEF40_sda, 4");

/* Drives two joint layers of a moby toward a target angle, at double speed when the hero's held
 * item is class 0x1A17 and the hero state matches, and triggers `moby_ground_probe` when the hero is
 * within 24 units. */
void turret_l12_aim_joints_us(struct TurretAimJointsRecord *obj, TurretAimVars *p)
{
    if (p->target == (s32)D_001A4BE0_003D1BE8.body_moby && D_001A4BE0_003D1BE8.vehicle_moby != 0 &&
        D_001A4BE0_003D1BE8.vehicle_moby->oclass == 0x1A17) {
        p->angle = angle_sub_us(p->angle2, obj->angle);
        joint_layer_drive(obj, p->layer, 0, D_001DEF30_sda * 2.0f, D_001DEF34_sda * 2.0f);
        p->pitch_target = p->aim_pitch;
        joint_layer_drive(obj, p->layer2, 2, D_001DEF3C_sda * 2.0f, D_001DEF40_sda * 2.0f);
    } else {
        p->angle = angle_sub_us(p->angle2, obj->angle);
        joint_layer_drive(obj, p->layer, 0, D_001DEF30_sda, D_001DEF34_sda);
        p->pitch_target = p->aim_pitch;
        joint_layer_drive(obj, p->layer2, 2, D_001DEF3C_sda, D_001DEF40_sda);
    }
    if (obj->in_view != 0 && vec_distance_squared(camera_transform_rilgar_us, &obj->unk_10) < 576.0f) {
        moby_ground_probe(obj);
        obj->shadow_range = 0x16;
    }
}
/* localdecomp:end func_L12_003D1BE8 */
