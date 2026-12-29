#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

typedef struct HudAnimKeyTimes {
 u8 pad[0x70];
 float keys[1];
} HudAnimKeyTimes;

/* localdecomp:start func_L01_004CF498 */
extern f32 hermite_interpolate(f32, f32, f32, f32, f32);
extern void tween_play(u8 *p, s32 a);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ void *unk_0C;
} HudAnimUpdateData;


/* Steps a HUD keyframe animation forward or backward, finds the pair of keys around the new
   time, and applies the interpolated value to its target. At the end it stops, restarts or
   reverses, as its end mode says. */
void hud_anim_update(struct HudAnimRecord *anim, int advance)
{
 int key_to, key_from, i, playing;
 float eased, clamped, *key_times;
 if (!anim->playing) return;
 key_from=0;key_to=0;
 if (anim->direction==1) {
  float value=anim->clamped;
  if (advance) value+=anim->unk_24;
  anim->clamped=value;
  playing=1;
  if (!(value>1.0f)) {
  } else {
      playing=0;
  }
  anim->playing=playing;
  clamped=!(value>1.0f)?value:1.0f;
  anim->clamped=clamped;
  value=clamped;
  for(i=0,key_times=(float *)&anim->unk_30[64];i<anim->unk_84;i++) {
   int next=key_to+1;
   if(next<anim->unk_84 && key_times[key_to]<=anim->clamped) {key_from=key_to;key_to=next;} else break;
  }
 } else {
  float value=anim->clamped;
  if(advance) value-=anim->unk_24;
  anim->clamped=value;
  {
   int on=1;
   if (!(value<0.0f)) {
   } else {
    on=0;
   }
   anim->playing=on;
  }
  clamped=!(value<0.0f)?value:0.0f;
  anim->clamped=clamped;
  value=clamped;
  key_times=(float *)&anim->unk_30[64];
  key_to=anim->unk_84-1;key_from=key_to;
  { int j; for(j=key_to;j>0;j--) {
   int next=key_from-1;
   if(next>=0 && anim->clamped<=((HudAnimKeyTimes *)anim)->keys[key_from]) {key_to=key_from;key_from=next;} else break;
  }}
 }
 eased=hermite_interpolate((anim->clamped-((HudAnimKeyTimes *)anim)->keys[key_from])/(((HudAnimKeyTimes *)anim)->keys[key_to]-((HudAnimKeyTimes *)anim)->keys[key_from]),0.0f,anim->unk_00,anim->unk_0C,1.0f);
 if(anim->unk_2C) {
  char *target=anim->target;HudAnimUpdateData *vt=*(char **)target;
  ((void (*)(void *,int,void *,void *,float))vt->unk_0C)(target,anim->unk_2C,(s8 *)anim+(key_from*16+0x30),(s8 *)anim+(key_to*16+0x30),eased);
 }
 if(!anim->playing) {
  switch(anim->state) {
   case 0:break;
   case 1:tween_play((u8 *)anim,anim->direction);break;
   case 2:anim->direction=anim->direction==1?-1:1;tween_play((u8 *)anim,anim->direction);break;
  }
 }
}
/* localdecomp:end func_L01_004CF498 */
