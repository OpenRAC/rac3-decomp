#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L40_003F54B8 (src/levels/shared/L40_003F52E0.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L40_003F4FF8 */
#include "vu0.h"
extern void moby_colour_pulse_update_us(void *);
extern void net_msg_send_destroy_us(void *);
extern u8 *damage_queue_get(void *, int, int);
extern int func_003883C8(void *);
extern u8 *moby_class_interface(void *);
extern void func_003BF4F8(void *, void *);
extern float moby_hit_damage_us(void *,void *);
extern int moby_guber_kind(void *);
extern void func_003BE4F0(void *,int,int,int);
extern void moby_bangles_break_by_health_us(void *,void *,void *);
extern u8 *moby_array_base_us __attribute__((section(".sdata")));
extern int frame_counter_l40_us;
int unit_take_damage(u8 *m,u8 *a,void *arg,int unused,int flag) {
 u8 *v=*(u8 **)(m+0x68), *x=*(u8 **)(m+0x90), *p=*(u8 **)v, *q=*(u8 **)(v+0x20), *hit;
 float damage;
 moby_colour_pulse_update_us(m);
 if (*(float *)(v+0x30)<=0.0f) (*(int *)(v+0x2e4))++;
 if (*(int *)(v+0x2e4)>200) net_msg_send_destroy_us(arg);
 if(flag) hit=damage_queue_get(m,1,0); else hit=damage_queue_get(m,65536,0);
 if(!func_003883C8(p+6)) hit=0;
 if(hit) {
  u8 *o=*(u8 **)(hit+0x20);
  if(o && x) {
   u8 *r=o, *obj;
   while(*(u8 **)(r+0xb8)) r=*(u8 **)(r+0xb8);
   obj=((u8 *(*)(void *))*(void **)(moby_class_interface(r)+4))(r);
   if(obj && ((int (*)(void *,int))*(void **)(*(u8 **)(obj+0x14)+0x1c))(obj,*(int *)(x+0x18))) {hit=0; m[0xa8]=255;}
  }
  if(hit) {
   v[0x137]=128; func_003BF4F8(m,v+0x130);
   { float f=*(float *)(hit+0x2c);
   if(*(float *)(a+0xa8)!=0.0f) {
    if(*(u8 **)(hit+0x20) && *(short *)(m+0xaa)==*(short *)(*(u8 **)(hit+0x20)+0xaa)) *(float *)(hit+0x2c)=f**(float *)(a+0xa8);
   }
   }
  }
 }
 damage=moby_hit_damage_us(m,hit); m[0xa8]=255;
 *(float *)p-=damage;
 if(*(float *)(v+0x30)<=0.0f && moby_guber_kind(m) && m[0x20]!=a[0x10]) net_msg_send_destroy_us(arg);
 else if(hit && *(float *)(v+0x30)*0.01f<damage && m[0x43]!=4) func_003BE4F0(m,4,0,10);
 if(q) moby_bangles_break_by_health_us(m,q,p);
 if(damage==0.0f) {
  if((m[0x42]==4 || m[0x43]==4) && (m[0x60]&2)) {
   if(m[0x20]==4) {if(m[0x43]!=3) {func_003BE4F0(m,3,0,10);}}
   else if(m[0x43]!=2) {func_003BE4F0(m,2,0,10);}
  }
  return 0;
 }
 {
  int n;
  *(short *)(a+0x70)=-1;
  if(hit && *(u8 **)(hit+0x20)) *(short *)(a+0x70)=(*(u8 **)(hit+0x20)-moby_array_base_us)>>8;
  n=300;
  if(*(short *)(p+4)**(float *)(a+0x58)<=0.0f) n=90;
  if(a[0x77] || abs_asm(frame_counter_l40_us-*(int *)(a+0x44))>(n)) return 0;
 }
 return 0;
}
/* localdecomp:end func_L40_003F4FF8 */
