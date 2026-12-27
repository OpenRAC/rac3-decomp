#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern s32 timer_tick_short_us(s16 *);
extern void vec_copy_unless_flag(void *, void *);

/* localdecomp:start func_L01_00463578 */
void particle_update_smoke_us(Particle *particle) {
 extern void vec_copy_unless_flag(void *,void *);
 extern s32 timer_tick_short_us(s16 *);
 extern void particle_free_us(Particle *);
 SmokeData *data=&particle->data.smoke;
 f32 blend;
 s32 elapsed;
 particle->spin+=data->spin;
 vec_add_ab(&particle->position,&particle->position,&particle->data.smoke.drift);
 if(particle->position.w!=0.0f) {
  if(particle->position.w==2.0f) vec_copy_unless_flag(&particle->position,&particle->position);
  particle->position.w=2.0f;
 }
 particle->size*=data->growth;
 if(data->state==0) {
  if(timer_tick_short_us(&particle->timer)) {
   data->state=1;
   particle->timer=20;
   particle->color=data->color|0x7f000000;
  } else {
   particle->color=(((s32)((10-particle->timer)*9.6f)+32)<<24)|data->color;
  }
 } else if(data->state==2) {
  if(timer_tick_short_us(&particle->timer)) {
   particle_free_us(particle);
  } else {
   particle->color=((s32)(data->alpha*((f32)particle->timer/data->fade_frames)+0.0f)<<24)|(data->color&0xffffff);
  }
 } else if(data->state==3) {
  timer_tick_short_us(&particle->timer);
  elapsed=data->fade_frames-particle->timer;
  blend=(f32)elapsed / data->drift.w;
  if(blend>1.0f) blend=1.0f;
  particle->color=((s32)(data->alpha*blend+0.0f)<<24)|(data->color&0xffffff);
  if(data->fade_frames-particle->timer>=(s32)data->drift.w) {
   data->fade_frames-=(s32)data->drift.w;
   data->state=2;
  }
 } else {
  if(timer_tick_short_us(&particle->timer)) {
   particle_free_us(particle);
  } else {
   particle->color=((s32)(particle->timer*6.35f)<<24)|data->color;
  }
 }
}
/* localdecomp:end func_L01_00463578 */
