#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/render_types.h"
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 sharpshooter_init_us(struct Moby *);


/* localdecomp:start func_L05_0035BEB0 */
extern float D_L05_001DD7F0_0035BEB0;
__asm__(".extern D_L05_001DD7F0_0035BEB0, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
/* First-frame setup of the Sharpshooter: fills its pvars, scales the moby and picks state 1, or
   state 2 when a path is set (pvars +0x3A0). Always returns 0. */
s32 sharpshooter_init_us(struct Moby *m) {
 float half_time=0.5f;
 float long_time=0.4000000059604645f;
 float short_time=0.20000000298023224f;
 struct SharpshooterVars *d=m->pvar;
 d->unk_170=13;
 d->unk_171=10;
 d->unk_172=11;
 d->unk_1A8=3;
 d->unk_176=12;
 d->unk_17C=0.266666681f;
 d->unk_180=0.100000009f;
 d->unk_184=0.00611111149f;
 d->half_time_190=half_time;
 d->unk_188=0.0102777779f;
 d->long_time_19C=long_time;
 d->unk_18C=0.0111111114f;
 d->unk_1CC=6;
 d->unk_1CD=12;
 d->half_time_194=half_time;
 d->unk_1CE=6;
 d->unk_1D2=8;
 d->unk_1D3=15;
 d->unk_1CF=12;
 d->unk_1DA=2;
 d->unk_1D7=0;
 d->unk_1DB=17;
 d->unk_198=0;
 d->unk_1D8=3;
 d->long_time_1BC=long_time;
 d->unk_1A9=1;
 d->unk_70=0.699999988079071f;
 d->short_time_1B8=short_time;
 d->unk_1D9=3;
 d->short_time_74=short_time;
 d->unk_78=0.75f;

 d->unk_7C=1.0f;
 d->unk_80=1.483529806137085f;
 d->unk_A0=0.3490658402442932f;
 d->unk_9C=0.00272222236f;
 walker_set_params(m,0.00666666683f,0.125f,0.00698131742f,0.209439531f);
 d->damage.unk_28=20; d->damage.unk_2A=14;
 d->position=m->position;
 if(d->damage.max_health==0) { d->damage.max_health=8; d->damage.health=8.0f; }
 d->damage.unk_09=1; d->damage.life_state=1; d->damage.unk_0F=0; d->damage.aim_height=1.0f;
 m->scale*=D_L05_001DD7F0_0035BEB0;
 moby_set_state(m,1,0);
 if(m->cur_seq) moby_anim_blend_us(m,0,0,0);
 if(d->unk_3A0!=-1) {
  moby_set_state(m,2,-1);
  if(m->cur_seq!=3) moby_anim_blend_us(m,3,0,0);
 }
 return 0;
}
/* localdecomp:end func_L05_0035BEB0 */
