#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"

/*
 * NTSC-U version of `tyhrranoid_appear` in src/levels/shared/enemies/tyhrranoid_find_dormant.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L13_003ADAD8 */
#include "vu0.h"


extern f32 tyhrranoid_appear_forward_speed_us;
__asm__(".extern D_L13_001DE720, 4");
extern f32 tyhrranoid_appear_start_scale_us;
__asm__(".extern D_L13_001DE724, 4");
extern f32 D_L13_001DE72C;
__asm__(".extern D_L13_001DE72C, 4");
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);

/* Brings a dormant Tyhrranoid in at the given position and yaw: restores collision, starts it
   small and transparent with a forward velocity, and enters the appearing state 0x26. */
void tyhrranoid_appear_us(struct Moby *a0, vu0_v4 *a1, f32 f, s32 a2) {
    vu0_v4 v;
    DormantTyhrranoidVars *p;

    qzero(&v);
    p = a0->pvar;
    v.z = f;
    ((TyhrranoidFindDormantView *)a0)->unk_10 = *a1;
    ((TyhrranoidFindDormantView *)a0)->rotation = v;
    mat3_from_euler_vu0_us(a0->matrix, &v);
    a0->mode_flags = (a0->mode_flags & 0xFFBE);
    a0->mode_flags |= ((TyhrranoidClassView *)a0->pclass)->unk_44 & 0x1000;
    a0->collision = ((TyhrranoidClassView *)a0->pclass)->collision;
    p->unk_3DC = tyhrranoid_appear_start_scale_us;
    a0->scale = ((TyhrranoidClassView *)a0->pclass)->unk_24 * p->unk_3DC;
    p->unk_3D8 = a2;
    vec_scale_us(p->unk_1F0, a0->matrix, tyhrranoid_appear_forward_speed_us * 0.0166666675f);
    p->unk_200 = tyhrranoid_appear_forward_speed_us * 0.0166666675f;
    a0->opacity = (s32)(D_L13_001DE72C * 0.0166666675f * 127.0f);
    a0->mode_flags |= 0x2800;
    moby_set_state(a0, 0x26, 0);
}
/* localdecomp:end func_L13_003ADAD8 */
