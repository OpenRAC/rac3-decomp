#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L01_003A44C8 */
extern f32 D_L01_001DE264_3A44C8;
__asm__(".extern D_L01_001DE264_3A44C8, 4");
extern f32 D_L01_001DE25C_3A44C8;
__asm__(".extern D_L01_001DE25C_3A44C8, 4");
extern f32 D_L01_001DE260_3A44C8;
__asm__(".extern D_L01_001DE260_3A44C8, 4");
extern s32 D_L01_001DE248_3A44C8;
__asm__(".extern D_L01_001DE248_3A44C8, 4");
extern s32 D_L01_001DE24C_3A44C8;
__asm__(".extern D_L01_001DE24C_3A44C8, 4");
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut(void *, s32, s32);

/* Launches a Mecha-Tyhrranoid: places it at position facing yaw, gives it forward and upward
   speed, remembers the launching moby in pvars +0x3B8, starts it small and puts it in state
   0x11. */
void mecha_tyhrranoid_launch(MechaTyhrranoidLaunchMoby *moby, vu0_v4 *position, s32 launcher, f32 yaw) {
    vu0_v4 rotation;
    MechaTyhrranoidLaunchPvars *pvars;

    qzero(&rotation);
    pvars = moby->pvars;
    rotation.z = yaw;
    moby->unk_10 = *position;
    moby->rotation = rotation;
    mat3_from_euler_vu0(&moby->unk_C0, &rotation);
    moby->unk_34 = (moby->unk_34 & 0xFFBE);
    moby->unk_34 |= moby->unk_24->unk_44 & 0x1000;
    moby->unk_98 = moby->unk_24->unk_10;
    pvars->unk_3BC = D_L01_001DE264_3A44C8;
    moby->f2c = moby->unk_24->unk_24 * pvars->unk_3BC;
    pvars->launcher = launcher;
    vec_scale(pvars->unk_110, &moby->unk_C0, D_L01_001DE25C_3A44C8 * 0.020000001f);
    pvars->unk_120 = D_L01_001DE25C_3A44C8 * 0.020000001f;
    pvars->unk_118 = D_L01_001DE260_3A44C8 * 0.020000001f;
    pvars->unk_148 = -1;
    pvars->unk_100 = 0;
    pvars->unk_F8 = 0;
    pvars->unk_FC = 0;
    qzero(&pvars->unk_C0);
    moby_set_state(moby, 0x11, 7);
    moby_anim_cut(moby, D_L01_001DE248_3A44C8, D_L01_001DE24C_3A44C8);
}
/* localdecomp:end func_L01_003A44C8 */
