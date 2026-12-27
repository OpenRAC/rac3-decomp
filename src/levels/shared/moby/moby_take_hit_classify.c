#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_take_hit_classify.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L40_0048C560 */
typedef unsigned int Q_0048C560 __attribute__((mode(TI)));
extern struct Moby *moby_array;
extern int frame_counter;
extern int frame_counter_sda;
/*
 * Applies a hit to a moby: scales the damage by the attacker's multipliers, takes it from the
 * health and classifies the hit from 1 (light) to 6 (special) for the reaction callbacks and the
 * knockback state. A non-zero special marks a special hit, a non-zero mode uses damage mask 1
 * instead of 0x10000, and a non-zero force reacts even while the reaction timer runs. Returns the
 * hit class, or 0 for none.
 */
int moby_take_hit_classify(struct Moby *moby, HitReactionRecord *react, int special, int mode, int force)
{
 extern void moby_colour_pulse_update(struct Moby *, HitReactionRecord *);
 extern void enemy_record_ground_material(struct Moby *, HitReactionRecord *);
 extern HitDamageRecord *damage_queue_get(struct Moby *, int, int);
 extern int timer_tick_short(void *);
 extern void timer_tick(void *);
 extern float moby_hit_damage(struct Moby *, HitDamageRecord *);
 extern int enemy_ground_material_is_lethal(struct Moby *, HitReactionRecord *);
 extern void moby_bangles_break_by_health(struct Moby *, void *, HitHealthRecord *);
 extern void item_damage_tally_add(struct Moby *, int, float);
 extern void vec_scale(void *, void *, float);
 extern int moby_start_hit_reaction(struct Moby *, HitReactionRecord *, void *, int, int);
 extern void moby_set_state(struct Moby *, int, int);
 extern void enemy_knockback_update(struct Moby *, HitReactionRecord *);
 extern void moby_hit_flash_start_front(struct Moby *, HitReactionRecord *);
 float knockback[4] __attribute__((aligned(16)));
 int result=0; short is_kind_ten; float base_damage, damage; int one;
 HitHealthRecord *health_rec; void *extra; HitDamageRecord *hit;
 if (!(moby->mode_flags & 0x20)) return 0;
 health_rec=((HitMobyState *)moby->pvar)->health; extra=((HitMobyState *)moby->pvar)->extra;
 if (!react || !health_rec) return 0;
 moby_colour_pulse_update(moby,react);
 one=1;
 enemy_record_ground_material(moby,react);
 base_damage=0.0f;
 {int mask=0x10000;if(mode)mask=one;hit=damage_queue_get(moby,mask,0);}
 if (!timer_tick_short((char *)health_rec+6)) hit=0;
 timer_tick(&react->unk_BC);
 is_kind_ten=0;
 if(hit){
  base_damage=hit->damage; is_kind_ten=(hit->kind==10)?one:0;
  if(is_kind_ten && moby->oclass==0x1b39 && health_rec->health<=0.0f) is_kind_ten=0;
  if(react->unk_A8!=0.0f && hit->owner && moby->oclass==hit->owner->oclass) hit->damage*=react->unk_A8;
  if(special) hit->damage*=react->unk_AC;
 }
 damage=moby_hit_damage(moby,hit);
 moby->hit=255;
 if(enemy_ground_material_is_lethal(moby,react) || moby->position.z<react->unk_40){damage=health_rec->health;hit=0;}
 if(!is_kind_ten) health_rec->health-=damage;
 if(extra)moby_bangles_break_by_health(moby,extra,health_rec);
 if(damage==0.0f)return 0;
 item_damage_tally_add(moby,health_rec->kind,damage);
 react->owner=-1;
 if(hit && hit->owner)react->owner=hit->owner-moby_array;
 {
 float stagger_threshold=health_rec->threshold*react->unk_58;
 int merge_frames=300;
 if(stagger_threshold<=0.0f)merge_frames=90;
 if(!react->unk_77){long frames_since_hit=abs_asm(frame_counter-react->tick);
 if((merge_frames*5+2)/6<frames_since_hit && damage<stagger_threshold)damage=stagger_threshold;}
 if(is_kind_ten) result=3;
 else {
 if(health_rec->health<=0.0f) result=4;
 else if(health_rec->threshold*react->f5c<=damage)result=3;
 else if(health_rec->threshold*react->unk_58<=damage)result=2;
 else if(damage!=0.0f && !react->unk_77 && hit && hit->owner && hit->owner->oclass==0x47)result=2;
 else if(base_damage!=0.0f)result=1;
 if(health_rec->health<=0.0f && moby->oclass==0x19db)result=5;
 if(hit && hit->owner && hit->owner->oclass==0x1843 && !react->unk_B8){result=2;if(health_rec->health<=0.0f)result=4;}
 if(special && (unsigned)(result-1)<=2)result=6;
 }
 }
 if(!result || (react->unk_38&3))return 0;
 if(moby->behavior==react->substate && result<4){if(react->unk_75)return 0;if(react->unk_1A<2)return 0;}
 if(hit && (hit->flags&1))*(Q_0048C560 *)knockback=*(Q_0048C560 *)hit->vector;
 else{vec_scale(knockback,(&moby->matrix),-1.0f);knockback[2]=1.0f;knockback[3]=5627.9248046875f;}
 {
 int allow_reaction=1;
 if((react->flagsB4&1) && (react->state==255 || moby->state==react->state) && (react->substate==255 || moby->behavior==react->substate)){if(result!=4)allow_reaction=0;}
 if((!react->unk_BC && !force) || health_rec->health<=0.0f){
 if(allow_reaction){
 if(moby_start_hit_reaction(moby,react,knockback,result,-1)){
 react->tick=frame_counter_sda;
 if(react->substate!=255 && react->substate)moby_set_state(moby,react->state,react->substate);
 else if(react->state!=255 && react->state)moby_set_state(moby,react->state,-1);
 react->unk_1A=0;enemy_knockback_update(moby,react);
 }
 return result;
 }
 }
 react->unk_07=255;moby_hit_flash_start_front(moby,react);
 }
 return result;
}
/* localdecomp:end func_L40_0048C560 */

LINKER_REMNANT("asm/levels", func_L40_0048CB60);
