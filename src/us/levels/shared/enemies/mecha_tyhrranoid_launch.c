#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `mecha_tyhrranoid_launch`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
#include "vu0.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L01_003A2D80 */
extern f32 D_L01_001DE2A4_3A44C8;
__asm__(".extern D_L01_001DE2A4_3A44C8, 4");
extern f32 D_L01_001DE29C_3A44C8;
__asm__(".extern D_L01_001DE29C_3A44C8, 4");
extern f32 D_L01_001DE2A0_3A44C8;
__asm__(".extern D_L01_001DE2A0_3A44C8, 4");
extern s32 D_L01_001DE288_3A44C8;
__asm__(".extern D_L01_001DE288_3A44C8, 4");
extern s32 D_L01_001DE28C_3A44C8;
__asm__(".extern D_L01_001DE28C_3A44C8, 4");
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut_us(void *, s32, s32);

/* Launches a Mecha-Tyhrranoid: places it at position facing yaw, gives it forward and upward
   speed, remembers the launching moby in pvars +0x3B8, starts it small and puts it in state 0x11.
   */
void mecha_tyhrranoid_launch_us(struct Moby *a0, vu0_v4 *a1, s32 a2, f32 f) {
    vu0_v4 v;
    MechaTyhrranoidLaunchPvars *p;

    qzero(&v);
    p = a0->pvar;
    v.z = f;
    a0->position = *a1;
    a0->rotation = v;
    mat3_from_euler_vu0_us(&a0->matrix[0], &v);
    a0->mode_flags = (a0->mode_flags & 0xFFBE);
    a0->mode_flags |= a0->pclass->mode_flags & 0x1000;
    a0->collision = a0->pclass->collision;
    p->unk_3BC = D_L01_001DE2A4_3A44C8;
    a0->scale = a0->pclass->scale * p->unk_3BC;
    p->launcher = a2;
    vec_scale_us(p->unk_110, &a0->matrix[0], D_L01_001DE29C_3A44C8 * 0.0166666675f);
    p->unk_120 = D_L01_001DE29C_3A44C8 * 0.0166666675f;
    p->unk_118 = D_L01_001DE2A0_3A44C8 * 0.0166666675f;
    p->unk_148 = -1;
    p->unk_100 = 0;
    p->unk_F8 = 0;
    p->unk_FC = 0;
    qzero(&p->unk_C0);
    moby_set_state(a0, 0x11, 7);
    moby_anim_cut_us(a0, D_L01_001DE288_3A44C8, D_L01_001DE28C_3A44C8);
}
/* localdecomp:end func_L01_003A2D80 */
