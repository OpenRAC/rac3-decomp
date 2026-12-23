#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L40_0048C560 */
typedef struct M_0048C560 M_0048C560;
typedef struct H_0048C560 {
 float health; short threshold; char pad06[0x11]; unsigned char kind;
} H_0048C560;
typedef struct E_0048C560 { H_0048C560 *health; char pad04[0x1c]; void *extra; } E_0048C560;
struct M_0048C560 {
 char p00[0x18]; float f18; char p1c[4]; unsigned char b20; char p21[0x13];
 unsigned short flags34; char p36[0x32]; E_0048C560 *state;
 char p6c[0x29]; unsigned char b95; char p96[0x12]; unsigned char bA8; char pA9; short id;
 char pAC[0x14]; float vec[4]; char pD0[0x30];
};
typedef struct A_0048C560 {
 char p00[7]; unsigned char b07; char p08[8]; unsigned char b10; char p11[9]; unsigned char b1A;
 char p1b[0x1d]; unsigned short f38; char p3a[6]; float f40; int tick; unsigned char b48;
 char p49[15]; float f58, f5c; char p60[0x10]; short owner; char p72[3]; unsigned char b75;
 char p76; unsigned char b77; char p78[0x30]; float fA8,fAC; int padB0; int flagsB4, fB8, fBC;
} A_0048C560;
typedef struct C_0048C560 {
 char p00[0x10]; unsigned int vector[4]; M_0048C560 *owner; char p24[4]; unsigned char kind;
 char p29[3]; float damage; int flags;
} C_0048C560;
typedef unsigned int Q_0048C560 __attribute__((mode(TI)));
extern M_0048C560 *D_L40_0024845C;
extern int D_L40_0024112C;
extern int D_001D5A1C_sda;
/* moby_take_hit_classify: applies a hit to a moby: scales the damage by the attacker's
   multipliers, takes it from the health and classifies the hit from 1 (light) to 6 (special) for
   the reaction callbacks and the knockback state. A non-zero special marks a special hit, a
   non-zero mode uses damage mask 1 instead of 0x10000, and a non-zero force reacts even while
   the reaction timer runs. Returns the hit class, or 0 for none. */
int func_L40_0048C560(M_0048C560 *moby, A_0048C560 *react, int special, int mode, int force)
{
 extern void func_L01_0044ABD0(M_0048C560 *, A_0048C560 *);
 extern void func_L01_00452E60(M_0048C560 *, A_0048C560 *);
 extern C_0048C560 *func_L01_00447490(M_0048C560 *, int, int);
 extern int func_0038CB00(void *);
 extern void func_0038CAD0(void *);
 extern float func_L01_004474E8(M_0048C560 *, C_0048C560 *);
 extern int func_L01_00452F30(M_0048C560 *, A_0048C560 *);
 extern void func_L01_00455E18(M_0048C560 *, void *, H_0048C560 *);
 extern void func_L01_00459BE8(M_0048C560 *, int, float);
 extern void func_0038CE20(void *, void *, float);
 extern int func_003C56E0(M_0048C560 *, A_0048C560 *, void *, int, int);
 extern void func_L01_004450F0(M_0048C560 *, int, int);
 extern void func_L01_00454370(M_0048C560 *, A_0048C560 *);
 extern void func_003C4A40(M_0048C560 *, A_0048C560 *);
 float knockback[4] __attribute__((aligned(16)));
 int result=0; short is_kind_ten; float base_damage, damage; int one;
 H_0048C560 *health_rec; void *extra; C_0048C560 *hit;
 if (!(moby->flags34 & 0x20)) return 0;
 health_rec=moby->state->health; extra=moby->state->extra;
 if (!react || !health_rec) return 0;
 func_L01_0044ABD0(moby,react);
 one=1;
 func_L01_00452E60(moby,react);
 base_damage=0.0f;
 {int mask=0x10000;if(mode)mask=one;hit=func_L01_00447490(moby,mask,0);}
 if (!func_0038CB00((char *)health_rec+6)) hit=0;
 func_0038CAD0(&react->fBC);
 is_kind_ten=0;
 if(hit){
  base_damage=hit->damage; is_kind_ten=(hit->kind==10)?one:0;
  if(is_kind_ten && moby->id==0x1b39 && health_rec->health<=0.0f) is_kind_ten=0;
  if(react->fA8!=0.0f && hit->owner && moby->id==hit->owner->id) hit->damage*=react->fA8;
  if(special) hit->damage*=react->fAC;
 }
 damage=func_L01_004474E8(moby,hit);
 moby->bA8=255;
 if(func_L01_00452F30(moby,react) || moby->f18<react->f40){damage=health_rec->health;hit=0;}
 if(!is_kind_ten) health_rec->health-=damage;
 if(extra)func_L01_00455E18(moby,extra,health_rec);
 if(damage==0.0f)return 0;
 func_L01_00459BE8(moby,health_rec->kind,damage);
 react->owner=-1;
 if(hit && hit->owner)react->owner=hit->owner-D_L40_0024845C;
 {
 float stagger_threshold=health_rec->threshold*react->f58;
 int merge_frames=300;
 if(stagger_threshold<=0.0f)merge_frames=90;
 if(!react->b77){long frames_since_hit=abs_asm(D_L40_0024112C-react->tick);
 if((merge_frames*5+2)/6<frames_since_hit && damage<stagger_threshold)damage=stagger_threshold;}
 if(is_kind_ten) result=3;
 else {
 if(health_rec->health<=0.0f) result=4;
 else if(health_rec->threshold*react->f5c<=damage)result=3;
 else if(health_rec->threshold*react->f58<=damage)result=2;
 else if(damage!=0.0f && !react->b77 && hit && hit->owner && hit->owner->id==0x47)result=2;
 else if(base_damage!=0.0f)result=1;
 if(health_rec->health<=0.0f && moby->id==0x19db)result=5;
 if(hit && hit->owner && hit->owner->id==0x1843 && !react->fB8){result=2;if(health_rec->health<=0.0f)result=4;}
 if(special && (unsigned)(result-1)<=2)result=6;
 }
 }
 if(!result || (react->f38&3))return 0;
 if(moby->b95==react->b48 && result<4){if(react->b75)return 0;if(react->b1A<2)return 0;}
 if(hit && (hit->flags&1))*(Q_0048C560 *)knockback=*(Q_0048C560 *)hit->vector;
 else{func_0038CE20(knockback,moby->vec,-1.0f);knockback[2]=1.0f;knockback[3]=5627.9248046875f;}
 {
 int allow_reaction=1;
 if((react->flagsB4&1) && (react->b10==255 || moby->b20==react->b10) && (react->b48==255 || moby->b95==react->b48)){if(result!=4)allow_reaction=0;}
 if((!react->fBC && !force) || health_rec->health<=0.0f){
 if(allow_reaction){
 if(func_003C56E0(moby,react,knockback,result,-1)){
 react->tick=D_001D5A1C_sda;
 if(react->b48!=255 && react->b48)func_L01_004450F0(moby,react->b10,react->b48);
 else if(react->b10!=255 && react->b10)func_L01_004450F0(moby,react->b10,-1);
 react->b1A=0;func_L01_00454370(moby,react);
 }
 return result;
 }
 }
 react->b07=255;func_003C4A40(moby,react);
 }
 return result;
}
/* localdecomp:end func_L40_0048C560 */

LINKER_REMNANT("asm/levels", func_L40_0048CB60);
