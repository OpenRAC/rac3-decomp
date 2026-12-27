#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U version of `moby_take_hit_classify`: frame count not scaled by 5/6. */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L40_0048A620 */
typedef unsigned int Q_0048C560 __attribute__((mode(TI)));
extern struct Moby *moby_array_base_us;
extern int frame_counter_l40_us;
extern int D_001D5A1C_sda;
/* Applies a hit to a moby: scales the damage by the attacker's multipliers, takes it from the
 * health and classifies the hit (1 to 6) for the reaction callbacks. */
int moby_take_hit_classify_us(struct Moby *m, HitReactionRecord *a, int special, int mode, int force)
{
 extern void moby_colour_pulse_update_us(struct Moby *, HitReactionRecord *);
 extern void func_U_L01_0044FB80(struct Moby *, HitReactionRecord *);
 extern HitDamageRecord *damage_queue_get(struct Moby *, int, int);
 extern int timer_tick_short_us(void *);
 extern void fe_func_0038CAD0(void *);
 extern float moby_hit_damage_us(struct Moby *, HitDamageRecord *);
 extern int enemy_ground_material_is_lethal(struct Moby *, HitReactionRecord *);
 extern void moby_bangles_break_by_health_us(struct Moby *, void *, HitHealthRecord *);
 extern void item_damage_tally_add(struct Moby *, int, float);
 extern void fe_func_0038CE20(void *, void *, float);
 extern int moby_start_hit_reaction_us(struct Moby *, HitReactionRecord *, void *, int, int);
 extern void moby_set_state(struct Moby *, int, int);
 extern void enemy_knockback_update(struct Moby *, HitReactionRecord *);
 extern void fe_func_003C4A40(struct Moby *, HitReactionRecord *);
 float v[4] __attribute__((aligned(16)));
 int result=0; short isTen; float old, damage; int one;
 HitHealthRecord *h; void *extra; HitDamageRecord *c;
 if (!(m->mode_flags & 0x20)) return 0;
 h=((HitMobyState *)m->pvar)->health; extra=((HitMobyState *)m->pvar)->extra;
 if (!a || !h) return 0;
 moby_colour_pulse_update_us(m,a);
 one=1;
 func_U_L01_0044FB80(m,a);
 old=0.0f;
 {int mask=0x10000;if(mode)mask=one;c=damage_queue_get(m,mask,0);}
 if (!timer_tick_short_us((char *)h+6)) c=0;
 fe_func_0038CAD0(&a->unk_BC);
 isTen=0;
 if(c){
  old=c->damage; isTen=(c->kind==10)?one:0;
  if(isTen && m->oclass==0x1b39 && h->health<=0.0f) isTen=0;
  if(a->unk_A8!=0.0f && c->owner && m->oclass==c->owner->oclass) c->damage*=a->unk_A8;
  if(special) c->damage*=a->unk_AC;
 }
 damage=moby_hit_damage_us(m,c);
 m->hit=255;
 if(enemy_ground_material_is_lethal(m,a) || m->position.z<a->unk_40){damage=h->health;c=0;}
 if(!isTen) h->health-=damage;
 if(extra)moby_bangles_break_by_health_us(m,extra,h);
 if(damage==0.0f)return 0;
 item_damage_tally_add(m,h->kind,damage);
 a->owner=-1;
 if(c && c->owner)a->owner=c->owner-moby_array_base_us;
 {
 float t=h->threshold*a->unk_58;
 int n=300;
 if(t<=0.0f)n=90;
 if(!a->unk_77){int d=abs_asm(frame_counter_l40_us-a->tick);
 if(n<d && damage<t)damage=t;}
 if(isTen) result=3;
 else {
 if(h->health<=0.0f) result=4;
 else if(h->threshold*a->f5c<=damage)result=3;
 else if(h->threshold*a->unk_58<=damage)result=2;
 else if(damage!=0.0f && !a->unk_77 && c && c->owner && c->owner->oclass==0x47)result=2;
 else if(old!=0.0f)result=1;
 if(h->health<=0.0f && m->oclass==0x19db)result=5;
 if(c && c->owner && c->owner->oclass==0x1843 && !a->unk_B8){result=2;if(h->health<=0.0f)result=4;}
 if(special && (unsigned)(result-1)<=2)result=6;
 }
 }
 if(!result || (a->unk_38&3))return 0;
 if(m->behavior==a->substate && result<4){if(a->unk_75)return 0;if(a->unk_1A<2)return 0;}
 if(c && (c->flags&1))*(Q_0048C560 *)v=*(Q_0048C560 *)c->vector;
 else{fe_func_0038CE20(v,(&m->matrix),-1.0f);v[2]=1.0f;v[3]=5627.9248046875f;}
 {
 int allow=1;
 if((a->flagsB4&1) && (a->state==255 || m->state==a->state) && (a->substate==255 || m->behavior==a->substate)){if(result!=4)allow=0;}
 if((!a->unk_BC && !force) || h->health<=0.0f){
 if(allow){
 if(moby_start_hit_reaction_us(m,a,v,result,-1)){
 a->tick=D_001D5A1C_sda;
 if(a->substate!=255 && a->substate)moby_set_state(m,a->state,a->substate);
 else if(a->state!=255 && a->state)moby_set_state(m,a->state,-1);
 a->unk_1A=0;enemy_knockback_update(m,a);
 }
 return result;
 }
 }
 a->unk_07=255;fe_func_003C4A40(m,a);
 }
 return result;
}
/* localdecomp:end func_L40_0048A620 */
