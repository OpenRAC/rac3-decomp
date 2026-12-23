#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L12_003D37F0 (src/levels/shared/L12_003D2E60.c) */
/* localdecomp:start func_L12_003D1BE8 */
typedef struct {
    u8 pad0[0x19E0];
    u8 *f19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    s32 f25C0;
} TurretHeroView;

typedef struct {
    u8 pad0[0x140];
    s32 f140;
    u8 pad144[0x160 - 0x144];
    u8 f160[0x1C8 - 0x160];
    f32 f1C8;
    u8 pad1CC[0x1E0 - 0x1CC];
    u8 f1E0[0x240 - 0x1E0];
    f32 f240;
    u8 pad244[0x274 - 0x244];
    f32 f274;
    f32 f278;
} TurretAimVars;

extern TurretHeroView D_001A4BE0_003D1BE8;
extern f32 func_003893C8(f32, f32);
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
void turret_l12_aim_joints_us(u8 *obj, TurretAimVars *p)
{
    if (p->f140 == D_001A4BE0_003D1BE8.f25C0 && D_001A4BE0_003D1BE8.f19E0 != 0 &&
        *(s16 *)(D_001A4BE0_003D1BE8.f19E0 + 0xAA) == 0x1A17) {
        p->f1C8 = func_003893C8(p->f274, *(f32 *)(obj + 0xF8));
        joint_layer_drive(obj, p->f160, 0, D_001DEF30_sda * 2.0f, D_001DEF34_sda * 2.0f);
        p->f240 = p->f278;
        joint_layer_drive(obj, p->f1E0, 2, D_001DEF3C_sda * 2.0f, D_001DEF40_sda * 2.0f);
    } else {
        p->f1C8 = func_003893C8(p->f274, *(f32 *)(obj + 0xF8));
        joint_layer_drive(obj, p->f160, 0, D_001DEF30_sda, D_001DEF34_sda);
        p->f240 = p->f278;
        joint_layer_drive(obj, p->f1E0, 2, D_001DEF3C_sda, D_001DEF40_sda);
    }
    if (obj[0x31] != 0 && vec_distance_squared(camera_transform_rilgar_us, obj + 0x10) < 576.0f) {
        moby_ground_probe(obj);
        obj[0x6F] = 0x16;
    }
}
/* localdecomp:end func_L12_003D1BE8 */
