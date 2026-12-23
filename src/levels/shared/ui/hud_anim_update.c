#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct HudAnimKeyTimes {
 u8 pad[0x70];
 float keys[1];
} HudAnimKeyTimes;

/* localdecomp:start func_L01_004CF498 */
extern f32 hermite_interpolate(f32, f32, f32, f32, f32);
extern void tween_play(u8 *p, s32 a);

/* Steps a HUD keyframe animation forward or backward, finds the pair of keys around the new
   time, and applies the interpolated value to its target. At the end it stops, restarts or
   reverses, as its end mode says. */
void hud_anim_update(char *anim, int advance)
{
 int key_to, key_from, i, playing;
 float eased, clamped, *key_times;
 if (!*(u8 *)(anim+0x28)) return;
 key_from=0;key_to=0;
 if (*(int *)(anim+0x1c)==1) {
  float value=*(float *)(anim+0x18);
  if (advance) value+=*(float *)(anim+0x24);
  *(float *)(anim+0x18)=value;
  playing=1;
  if (value>1.0f) playing=0;
  *(u8 *)(anim+0x28)=playing;
  clamped=!(value>1.0f)?value:1.0f;
  *(float *)(anim+0x18)=clamped;
  value=clamped;
  for(i=0,key_times=(float *)(anim+0x70);i<*(int *)(anim+0x84);i++) {
   int next=key_to+1;
   if(next<*(int *)(anim+0x84) && key_times[key_to]<=*(float *)(anim+0x18)) {key_from=key_to;key_to=next;} else break;
  }
 } else {
  float value=*(float *)(anim+0x18);
  if(advance) value-=*(float *)(anim+0x24);
  *(float *)(anim+0x18)=value;
  playing=1;
  if (value<0.0f) playing=0;
  *(u8 *)(anim+0x28)=playing;
  clamped=!(value<0.0f)?value:0.0f;
  *(float *)(anim+0x18)=clamped;
  value=clamped;
  key_times=(float *)(anim+0x70);
  key_to=*(int *)(anim+0x84)-1;key_from=key_to;
  { int j; for(j=key_to;j>0;j--) {
   int next=key_from-1;
   if(next>=0 && *(float *)(anim+0x18)<=((HudAnimKeyTimes *)anim)->keys[key_from]) {key_to=key_from;key_from=next;} else break;
  }}
 }
 eased=hermite_interpolate((*(float *)(anim+0x18)-((HudAnimKeyTimes *)anim)->keys[key_from])/(((HudAnimKeyTimes *)anim)->keys[key_to]-((HudAnimKeyTimes *)anim)->keys[key_from]),0.0f,*(float *)anim,*(float *)(anim+12),1.0f);
 if(*(int *)(anim+0x2c)) {
  char *target=*(char **)(anim+0x80);char *vt=*(char **)target;
  ((void (*)(void *,int,void *,void *,float))*(void **)(vt+12))(target,*(int *)(anim+0x2c),anim+(key_from*16+0x30),anim+(key_to*16+0x30),eased);
 }
 if(!*(u8 *)(anim+0x28)) {
  switch(*(int *)(anim+0x20)) {
   case 0:break;
   case 1:tween_play((u8 *)anim,*(int *)(anim+0x1c));break;
   case 2:*(int *)(anim+0x1c)=*(int *)(anim+0x1c)==1?-1:1;tween_play((u8 *)anim,*(int *)(anim+0x1c));break;
  }
 }
}
/* localdecomp:end func_L01_004CF498 */
