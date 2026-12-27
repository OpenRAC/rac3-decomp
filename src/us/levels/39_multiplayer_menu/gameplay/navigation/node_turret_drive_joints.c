#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "pvars/vidcomic_3.h"

/* localdecomp:start func_L39_0055ED80 */
extern const f32 D_001DFC50_sda;
extern const f32 D_001DFC54_sda;
extern const f32 D_001DFC58_sda;
extern const f32 D_001DFC5C_sda;
__asm__(".extern D_001DFC50_sda, 4");
__asm__(".extern D_001DFC54_sda, 4");
__asm__(".extern D_001DFC58_sda, 4");
__asm__(".extern D_001DFC5C_sda, 4");
extern f32 angle_sub_us(f32, f32);
extern void joint_layer_drive(f32, void *, f32, void *, s32);

/*
 * Drives the turret's three joint layers: the first by the yaw difference to the aim yaw, the
 * other two by the aim pitch (the last at 0.35 of it).
 */
void node_turret_drive_joints_us(struct VidcomicGunshipVars *a, struct ClassL39_0055ed80Record *b) {
    b->angle = angle_sub_us(b->angle2, a->layer_C0.offset.z);
    joint_layer_drive(D_001DFC50_sda, a, D_001DFC54_sda, b->unk_80, 0);
    b->unk_160 = b->unk_214;
    joint_layer_drive(D_001DFC58_sda, a, D_001DFC5C_sda, b->unk_100, 2);
    b->unk_1E0 = b->unk_214 * 0.35f;
    joint_layer_drive(D_001DFC58_sda, a, D_001DFC5C_sda, b->unk_180, 3);
}
/* localdecomp:end func_L39_0055ED80 */
