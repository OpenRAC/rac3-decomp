#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_vehicles_records.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L40_003F4FF8 */
#include "vu0.h"
extern void moby_colour_pulse_update_us(void *);
extern void net_msg_send_destroy_us(void *);
extern u8 *damage_queue_get(void *, int, int);
extern int timer_tick_short_us(void *);
extern u8 *moby_class_interface(void *);
extern void func_003BF4F8(void *, void *);
extern float moby_hit_damage_us(void *,void *);
extern int moby_guber_kind(void *);
extern void moby_anim_blend_us(void *,int,int,int);
extern void moby_bangles_break_by_health_us(void *,void *,void *);
extern u8 *moby_array_base_us __attribute__((section(".sdata")));
extern int frame_counter_l40_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 pad_08[0xB0];
    /* 0xB8 */ u8 *parent;
} UnitTakeDamageDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ short unk_04;
} UnitTakeDamageData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ void *unk_1C;
} UnitTakeDamageObj;

typedef struct {
    /* 0x00 */ u8 pad_00[0xAA];
    /* 0xAA */ short oclass;
} UnitTakeDamageState;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ void *unk_1C;
} UnitTakeDamageObjUnk14;





/*
 * Applies the hits queued on a unit moby (damage_queue_get, mask 0x10000, or 1 with any_hit): a
 * same-team shooter is ignored (guber interface slot 0x1C), the damage taken (`moby_hit_damage`)
 * is taken off the health at pVar[0] and the hit flash is set. A unit at 0 health for 200 frames,
 * or killed (its guber kind set and state not the dying one), is destroyed (net_msg_send_destroy
 * with uid). Plays the hurt animation (3 or 4) when a big hit lands. Records the attacker's moby
 * index at params +0x70.
 * @param moby the unit
 * @param params class parameter block
 * @param uid the unit's UID
 * @param any_hit non-zero to take every kind of hit
 * @return 0.
 */
int unit_take_damage_us(struct Moby *m,struct UnitTakeParams *a,void *arg,int unused,int flag) {
 struct ShockDroidNetVars *v=m->pvar;
 struct GuberRecord *x=m->guber;
 u8 *p=v->health;
 u8 *q=v->hit_block;
 struct Moby *hit;
 float damage;
 moby_colour_pulse_update_us(m);
 if (v->unk_30<=0.0f) (v->counter)++;
 if (v->counter>200) net_msg_send_destroy_us(arg);
 if(flag) hit=(struct Moby *)damage_queue_get(m,1,0); else hit=(struct Moby *)damage_queue_get(m,65536,0);
 if(!timer_tick_short_us(p+6)) hit=0;
 if(hit) {
  u8 *o=*(u8 **)&hit->state;
  if(o && x) {
   UnitTakeDamageDataView *r=o;
   UnitTakeDamageObj *obj;
   while(r->parent) r=r->parent;
   obj=((u8 *(*)(void *))((UnitTakeDamageDataView *)moby_class_interface(r))->unk_04)(r);
   if(obj && ((int (*)(void *,int))((UnitTakeDamageObjUnk14 *)obj->unk_14)->unk_1C)(obj,x->team_code)) {hit=0; m->hit=255;}
  }
  if(hit) {
   v->pulse.to[0]=128; func_003BF4F8(m,&v->pulse);
   { float f=hit->scale;
   if(a->unk_A8!=0.0f) {
    if(*(u8 **)&hit->state && m->oclass==((UnitTakeDamageState *)(*(u8 **)&hit->state))->oclass) hit->scale=f*a->unk_A8;
   }
   }
  }
 }
 damage=moby_hit_damage_us(m,hit); m->hit=255;
 *(float *)p-=damage;
 if(v->unk_30<=0.0f && moby_guber_kind(m) && m->state!=a->unk_10) net_msg_send_destroy_us(arg);
 else if(hit && v->unk_30*0.01f<damage && m->cur_seq!=4) moby_anim_blend_us(m,4,0,10);
 if(q) moby_bangles_break_by_health_us(m,q,p);
 if(damage==0.0f) {
  if((m->prev_seq==4 || m->cur_seq==4) && (m->anim_flags&2)) {
   if(m->state==4) {if(m->cur_seq!=3) {moby_anim_blend_us(m,3,0,10);}}
   else if(m->cur_seq!=2) {moby_anim_blend_us(m,2,0,10);}
  }
  return 0;
 }
 {
  int n;
  a->unk_70=-1;
  if(hit && *(u8 **)&hit->state) a->unk_70=(*(u8 **)&hit->state-moby_array_base_us)>>8;
  n=300;
  if(((UnitTakeDamageData *)p)->unk_04*a->unk_58<=0.0f) n=90;
  if(a->unk_77 || abs_asm(frame_counter_l40_us-a->unk_44)>(n)) return 0;
 }
 return 0;
}
/* localdecomp:end func_L40_003F4FF8 */
