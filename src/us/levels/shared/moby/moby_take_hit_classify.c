#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_0048C560 (src/levels/shared/L40_0048C560.c): frame count not scaled by 5/6 */
#include "vu0.h"

/* localdecomp:start func_L40_0048A620 */
typedef struct HitTargetMoby HitTargetMoby;
typedef struct HitHealthRecord {
 float health; short threshold; char pad06[0x11]; unsigned char kind;
} HitHealthRecord;
typedef struct HitMobyState { HitHealthRecord *health; char pad04[0x1c]; void *extra; } HitMobyState;
struct HitTargetMoby {
 char p00[0x18]; float f18; char p1c[4]; unsigned char b20; char p21[0x13];
 unsigned short flags34; char p36[0x32]; HitMobyState *state;
 char p6c[0x29]; unsigned char b95; char p96[0x12]; unsigned char bA8; char pA9; short id;
 char pAC[0x14]; float vec[4]; char pD0[0x30];
};
typedef struct HitReactionRecord {
 char p00[7]; unsigned char b07; char p08[8]; unsigned char b10; char p11[9]; unsigned char b1A;
 char p1b[0x1d]; unsigned short f38; char p3a[6]; float f40; int tick; unsigned char b48;
 char p49[15]; float f58, f5c; char p60[0x10]; short owner; char p72[3]; unsigned char b75;
 char p76; unsigned char b77; char p78[0x30]; float fA8,fAC; int padB0; int flagsB4, fB8, fBC;
} HitReactionRecord;
typedef struct HitDamageRecord {
 char p00[0x10]; unsigned int vector[4]; HitTargetMoby *owner; char p24[4]; unsigned char kind;
 char p29[3]; float damage; int flags;
} HitDamageRecord;
typedef unsigned int Q_0048C560 __attribute__((mode(TI)));
extern HitTargetMoby *moby_array_base_us;
extern int frame_counter_l40_us;
extern int D_001D5A1C_sda;
/* Applies a hit to a moby: scales the damage by the attacker's multipliers, takes it from the
 * health and classifies the hit (1 to 6) for the reaction callbacks. */
int moby_take_hit_classify_us(HitTargetMoby *m, HitReactionRecord *a, int special, int mode, int force)
{
 extern void moby_colour_pulse_update_us(HitTargetMoby *, HitReactionRecord *);
 extern void func_U_L01_0044FB80(HitTargetMoby *, HitReactionRecord *);
 extern HitDamageRecord *damage_queue_get(HitTargetMoby *, int, int);
 extern int fe_func_0038CB00(void *);
 extern void fe_func_0038CAD0(void *);
 extern float moby_hit_damage_us(HitTargetMoby *, HitDamageRecord *);
 extern int enemy_ground_material_is_lethal(HitTargetMoby *, HitReactionRecord *);
 extern void moby_bangles_break_by_health_us(HitTargetMoby *, void *, HitHealthRecord *);
 extern void item_damage_tally_add(HitTargetMoby *, int, float);
 extern void fe_func_0038CE20(void *, void *, float);
 extern int fe_func_003C56E0(HitTargetMoby *, HitReactionRecord *, void *, int, int);
 extern void moby_set_state(HitTargetMoby *, int, int);
 extern void enemy_knockback_update(HitTargetMoby *, HitReactionRecord *);
 extern void fe_func_003C4A40(HitTargetMoby *, HitReactionRecord *);
 float v[4] __attribute__((aligned(16)));
 int result=0; short isTen; float old, damage; int one;
 HitHealthRecord *h; void *extra; HitDamageRecord *c;
 if (!(m->flags34 & 0x20)) return 0;
 h=m->state->health; extra=m->state->extra;
 if (!a || !h) return 0;
 moby_colour_pulse_update_us(m,a);
 one=1;
 func_U_L01_0044FB80(m,a);
 old=0.0f;
 {int mask=0x10000;if(mode)mask=one;c=damage_queue_get(m,mask,0);}
 if (!fe_func_0038CB00((char *)h+6)) c=0;
 fe_func_0038CAD0(&a->fBC);
 isTen=0;
 if(c){
  old=c->damage; isTen=(c->kind==10)?one:0;
  if(isTen && m->id==0x1b39 && h->health<=0.0f) isTen=0;
  if(a->fA8!=0.0f && c->owner && m->id==c->owner->id) c->damage*=a->fA8;
  if(special) c->damage*=a->fAC;
 }
 damage=moby_hit_damage_us(m,c);
 m->bA8=255;
 if(enemy_ground_material_is_lethal(m,a) || m->f18<a->f40){damage=h->health;c=0;}
 if(!isTen) h->health-=damage;
 if(extra)moby_bangles_break_by_health_us(m,extra,h);
 if(damage==0.0f)return 0;
 item_damage_tally_add(m,h->kind,damage);
 a->owner=-1;
 if(c && c->owner)a->owner=c->owner-moby_array_base_us;
 {
 float t=h->threshold*a->f58;
 int n=300;
 if(t<=0.0f)n=90;
 if(!a->b77){int d=abs_asm(frame_counter_l40_us-a->tick);
 if(n<d && damage<t)damage=t;}
 if(isTen) result=3;
 else {
 if(h->health<=0.0f) result=4;
 else if(h->threshold*a->f5c<=damage)result=3;
 else if(h->threshold*a->f58<=damage)result=2;
 else if(damage!=0.0f && !a->b77 && c && c->owner && c->owner->id==0x47)result=2;
 else if(old!=0.0f)result=1;
 if(h->health<=0.0f && m->id==0x19db)result=5;
 if(c && c->owner && c->owner->id==0x1843 && !a->fB8){result=2;if(h->health<=0.0f)result=4;}
 if(special && (unsigned)(result-1)<=2)result=6;
 }
 }
 if(!result || (a->f38&3))return 0;
 if(m->b95==a->b48 && result<4){if(a->b75)return 0;if(a->b1A<2)return 0;}
 if(c && (c->flags&1))*(Q_0048C560 *)v=*(Q_0048C560 *)c->vector;
 else{fe_func_0038CE20(v,m->vec,-1.0f);v[2]=1.0f;v[3]=5627.9248046875f;}
 {
 int allow=1;
 if((a->flagsB4&1) && (a->b10==255 || m->b20==a->b10) && (a->b48==255 || m->b95==a->b48)){if(result!=4)allow=0;}
 if((!a->fBC && !force) || h->health<=0.0f){
 if(allow){
 if(fe_func_003C56E0(m,a,v,result,-1)){
 a->tick=D_001D5A1C_sda;
 if(a->b48!=255 && a->b48)moby_set_state(m,a->b10,a->b48);
 else if(a->b10!=255 && a->b10)moby_set_state(m,a->b10,-1);
 a->b1A=0;enemy_knockback_update(m,a);
 }
 return result;
 }
 }
 a->b07=255;fe_func_003C4A40(m,a);
 }
 return result;
}
/* localdecomp:end func_L40_0048A620 */
