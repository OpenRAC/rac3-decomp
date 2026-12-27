#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/shared_moby_records.h"
/* localdecomp:start func_L03_003CE5D8 */
extern void vec_jitter_us(void *,float);
extern void vec_set_length_us(void *,void *,float);
extern void vec_scale_us(void *,void *,float);
extern float rand_range_us(float,float);
extern void particle_spawn_glare_us(void *,void *,int,float);

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ float unk_24;
} MobyEmitGlareBurstRecordUnk24;

static __inline__ void copy83(void *dst, const void *src) { *(vu0_q *)dst = *(const vu0_q *)src; }

/* Spawns n glare particles around the moby, each with a jittered start point, a velocity from a
 * moby joint-slot vector with random sideways spread and upward speed, scaled by the moby's size. */
void moby_emit_glare_burst_us(struct MobyEmitGlareBurstRecord *p, short slot,int n,float speed,float up,float angle,float spread,float unused,float upvar,float size) {
 vu0_v4 w,pos,v; int i;
 for(i=0;i<n;i++) {
  pos=p->pos;
  vec_jitter_us(&pos,angle);
  copy83(&v,(s8 *)p+0xc0+slot*16);
  vec_set_length_us(&v,&v,p->unk_2C/ ((MobyEmitGlareBurstRecordUnk24 *)p->unk_24)->unk_24*speed);
  pos.z += p->unk_2C/ ((MobyEmitGlareBurstRecordUnk24 *)p->unk_24)->unk_24*up;
  __asm__ ("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "+m"(pos) : "m"(v) : "vf1", "vf2");
  copy83(&w,((vu0_q *)((s8 *)p+0xc0)+slot));
  vec_scale_us(&w,&w,rand_range_us(upvar*0.5f,upvar)*0.0166666675f);
  w.x+=rand_range_us(-spread,spread);
  w.y+=rand_range_us(-spread,spread);
  particle_spawn_glare_us(&pos,&w,60,size*0.000277777785f);
 }
}
/* localdecomp:end func_L03_003CE5D8 */
