#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `coil_ball_arcs_send` in src/levels/shared/gameplay/lava_pools_update.c: the
 * arc's kind is 20, not 17.
 */
/* localdecomp:start func_L01_0030C5D8 */
extern u8 *coil_arcs_us;
extern f32 rand_range_us(f32,f32);
extern f32 rand_range_signed_us(f32,f32);
extern u8 *moby_damage_record_us(u8 *);
extern void moby_gravity_up(u8 *,f32 *,s32);
extern void vec_scale_us(f32 *,f32 *,f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} CoilBallArcsSendObj;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} CoilBallArcsSendAttachment;


/* Takes a free slot among the 12 coil arcs and sends an arc from ball to target that arrives in
   duration frames, ending at the target's position raised by the height in its damage record. */
void coil_ball_arcs_send_us(struct Moby *m, u8 *attachment, s32 life) {
 vu0_v4 offset;
 LavaPoolsUpdateCoilArc *base=(LavaPoolsUpdateCoilArc *)coil_arcs_us;
 struct CoilBallVars *vars=m->pvar;
 LavaPoolsUpdateCoilArc *p;
 CoilBallArcsSendObj *obj;
 s32 i;
 for(i=0;i<12;i++) {
  p=&base[i];
  if(p->owner) continue;
  p->owner=m;
  (vars->timer)++;
  p->position=m->position;
  p->angle[0]=rand_range_us(-3.141592741f,3.141592741f);
  p->angle[1]=rand_range_us(-3.141592741f,3.141592741f);
  p->angle[2]=rand_range_us(-3.141592741f,3.141592741f);
  p->angle2[0]=rand_range_us(-3.141592741f,3.141592741f);
  p->angle2[1]=rand_range_us(-3.141592741f,3.141592741f);
  p->angle2[2]=rand_range_us(-3.141592741f,3.141592741f);
  p->rate[0]=rand_range_signed_us(0.001f,0.05f);
  p->rate[1]=rand_range_signed_us(0.001f,0.05f);
  p->rate[2]=rand_range_signed_us(0.001f,0.05f);
  p->rate2[0]=rand_range_signed_us(0.001f,0.05f);
  p->rate2[1]=rand_range_signed_us(0.001f,0.05f);
  p->rate2[2]=rand_range_signed_us(0.001f,0.05f);
  p->size[0]=rand_range_us(3.25f,6.75f);
  p->size[1]=rand_range_us(3.25f,6.75f);
  p->size[2]=rand_range_us(3.25f,6.75f);
  p->size2[0]=rand_range_us(1.25f,4.75f);
  p->size2[1]=rand_range_us(1.25f,4.75f);
  p->size2[2]=rand_range_us(1.25f,4.75f);
  qzero(&p->a);
  qzero(&p->b);
  p->timer=life;
  p->duration=life;
  p->attachment=attachment;
  p->finished=0;
  p->kind=20;
  obj=moby_damage_record_us(attachment);
  if(obj) {
   moby_gravity_up(attachment,(f32 *)&offset,1);
   vec_scale_us((f32 *)&offset,(f32 *)&offset,obj->unk_10);
   vec_add_ba(&p->attached,&offset,attachment+0x10);
  } else {
   *(vu0_q *)&p->attached=((CoilBallArcsSendAttachment *)attachment)->unk_10;
  }
  break;
 }
}
/* localdecomp:end func_L01_0030C5D8 */
