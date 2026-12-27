#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"
#include "common.h"
extern void moby_point_position_us(u8 *a, s32 b, f32 *out);
extern void vec_scale_us(void *, void *, f32);


/* localdecomp:start func_L06_00351950 */
#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern u8 *func_L06_00358938_00351950(u8 *a0, u8 *a1, f32 *a2, s32 a3, f32 f);
extern void particle_spawn_jet(s32, void *, void *, void *, s32);
extern void megabot_spawn_ground_dust_us(u8 *, struct MegabotFireMortarVars *, void *, s32);
__asm__(".extern D_L06_001DD320, 4");
extern s32 megabot_mortar_joints_us[2];
__asm__(".extern D_L06_001DD330, 4");
extern s32 megabot_mortar_jet_joints_us[2];
__asm__(".extern D_L06_001DD338, 4");
extern u8 D_L06_001DD338;

/* Launches a mortar shell from one side of the part, aimed forward and up, with muzzle jets and
   dust below. When (shots left - 1) is a multiple of 4 the shell is spawned with its aim flag
   set. */
void megabot_fire_mortar_us(u8 *a0, struct MegabotFireMortarVars *a1, s32 side) {
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 p;
    vu0_v4 q;
    vu0_v4 t;
    s32 i;

    moby_point_position_us(a1->moby, megabot_mortar_joints_us[side], (f32 *)&pos);
    if (side == 0) {
        vec_scale_us(&t, (u8 *)a1->moby + 0xD0, -0.35f);
        vec_add_ab(&pos, &t, &pos);
    } else {
        vec_scale_us(&t, (u8 *)a1->moby + 0xD0, 0.35f);
        vec_add_ab(&pos, &t, &pos);
    }
    pos.z += 0.3f;
    vec_scale_us(&dir, (u8 *)a1->moby + 0xC0, 0.2f);
    dir.z = 1.0f;
    vec_set_length_us(&dir, &dir, 0.5f);
    func_L06_00358938_00351950(a0, (u8 *)&pos, (f32 *)&dir, ((a1->unk_35C - 1) & 3) == 0, a1->damage);
    moby_point_position_us(a1->moby, megabot_mortar_jet_joints_us[side], (f32 *)&p);
    qzero(&q);
    q.z += -0.300000012f;
    for (i = 3; i >= 0; i--) {
        particle_spawn_jet(0, &p, &q, &D_L06_001DD338, 1);
        vec_scale_us(&q, &q, 0.75f);
    }
    megabot_spawn_ground_dust_us(a0, a1, &p, 15);
}
/* localdecomp:end func_L06_00351950 */
