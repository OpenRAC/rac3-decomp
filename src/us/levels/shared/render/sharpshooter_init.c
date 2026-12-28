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
 d->state=13;
 d->light_hit_sequence=10;
 d->heavy_hit_sequence=11;
 d->behavior=3;
 d->death_sequence=12;
 d->hit_speed=0.266666681f;
 d->hit_up_speed=0.100000009f;
 d->hit_acceleration=0.00611111149f;
 d->half_time_190=half_time;
 d->hit_fall_acceleration=0.0102777779f;
 d->long_time_19C=long_time;
 d->damping=0.0111111114f;
 d->unk_1CC=6;
 d->unk_1CD=12;
 d->half_time_194=half_time;
 d->unk_1CE=6;
 d->death_stop_frame=8;
 d->death_end_frame=15;
 d->unk_1CF=12;
 d->death_key=2;
 d->no_flinch=0;
 d->finish_frame=17;
 d->flags=0;
 d->light_hit_key=3;
 d->long_time_1BC=long_time;
 d->checks_ground=1;
 d->walker.radius=0.699999988079071f;
 d->short_time_1B8=short_time;
 d->heavy_hit_key=3;
 d->walker.clearance=short_time;
 d->walker.step_up=0.75f;

 d->walker.step_down=1.0f;
 d->walker.max_slope=DEG_TO_RAD(85.0f);
 d->walker.turn_limit=DEG_TO_RAD(20.0f);
 d->walker.gravity=0.00272222236f;
 walker_set_params(m,0.00666666683f,0.125f,DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
 d->damage.look_distance=20; d->damage.look_height=14;
 d->position=m->position;
 if(d->damage.max_health==0) { d->damage.max_health=8; d->damage.health=8.0f; }
 d->damage.hit_sound=1; d->damage.life_state=1; d->damage.suckable=0; d->damage.aim_height=1.0f;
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
