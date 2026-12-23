#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L06_00352648 (src/levels/shared/L06_00351930.c). */
#include "vu0.h"
#include "common.h"
extern void func_003BDA38(u8 *a, s32 b, f32 *out);
extern void func_003886E8(void *, void *, f32);


/* localdecomp:start func_L06_00351950 */
#include "vu0.h"
extern void func_003BDA38(u8 *a, s32 b, f32 *out);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern u8 *func_L06_00358938_00351950(u8 *a0, u8 *a1, f32 *a2, s32 a3, f32 f);
extern void particle_spawn_jet(s32, void *, void *, void *, s32);
extern void megabot_spawn_ground_dust(u8 *, u8 *, void *, s32);
__asm__(".extern D_L06_001DD320, 4");
extern s32 megabot_mortar_joints_us[2];
__asm__(".extern D_L06_001DD330, 4");
extern s32 megabot_mortar_jet_joints_us[2];
__asm__(".extern D_L06_001DD338, 4");
extern u8 D_L06_001DD338;

void megabot_fire_mortar(u8 *a0, u8 *a1, s32 side) {
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 p;
    vu0_v4 q;
    vu0_v4 t;
    s32 i;

    func_003BDA38(*(u8 **)(a1 + 0x260), megabot_mortar_joints_us[side], (f32 *)&pos);
    if (side == 0) {
        func_003886E8(&t, *(u8 **)(a1 + 0x260) + 0xD0, -0.35f);
        vec_add_ab(&pos, &t, &pos);
    } else {
        func_003886E8(&t, *(u8 **)(a1 + 0x260) + 0xD0, 0.35f);
        vec_add_ab(&pos, &t, &pos);
    }
    pos.z += 0.3f;
    func_003886E8(&dir, *(u8 **)(a1 + 0x260) + 0xC0, 0.2f);
    dir.z = 1.0f;
    func_00388830(&dir, &dir, 0.5f);
    func_L06_00358938_00351950(a0, (u8 *)&pos, (f32 *)&dir, ((*(s32 *)(a1 + 0x35C) - 1) & 3) == 0, a1[0x45]);
    func_003BDA38(*(u8 **)(a1 + 0x260), megabot_mortar_jet_joints_us[side], (f32 *)&p);
    qzero(&q);
    q.z += -0.300000012f;
    for (i = 3; i >= 0; i--) {
        particle_spawn_jet(0, &p, &q, &D_L06_001DD338, 1);
        func_003886E8(&q, &q, 0.75f);
    }
    megabot_spawn_ground_dust(a0, a1, &p, 15);
}
/* localdecomp:end func_L06_00351950 */
