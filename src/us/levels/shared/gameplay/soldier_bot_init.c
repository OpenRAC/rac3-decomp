#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "pvars/soldier_bot.h"
#include "structs/moby.h"

typedef union Mo_60C8_ Mo_60C8;
extern u8 *D_L05_001DF84C_00358B60;
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_sounds_stop(Mo_60C8 *, s32);
extern void soldier_bot_pick_move_mode(Mo_60C8 *);
extern void moby_set_state(void *, s32, s32);
extern void soldier_bot_anim_blend(void *, s32, s32, s32);
extern void moby_remove_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_L05_00358B60 */
typedef int Pair_359C78 __attribute__((mode(DI)));
extern struct Moby *moby_spawn_us(int,int);
extern void moby_update_bounds_us(void*);
extern void mat3_from_euler_vu0_us(void*,void*);

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ short unk_32;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ int *unk_40;
} SoldierBotInitData;

static inline void show_359C78(struct Moby *m, struct SoldierBotVars *s) {
 m->collision=0;
 m->mode_flags=(m->mode_flags|0x41)&0xefff;
 moby_sounds_stop((Mo_60C8 *)m,1);
 s->torso->mode_flags|=0x41;
 s->torso->mode_flags&=0xefff;
 s->torso->collision=0;
 moby_sounds_stop((Mo_60C8 *)s->torso,1);
 s->torso->mode_flags|=2;
 s->torso->mode_flags|=4;
}
/* First-frame setup of the Soldier Bot: fills its pvars, spawns and attaches the torso moby
   (class 0x1610) and picks the starting state from the pvars. Returns 1 if no torso could be
   spawned and the bot was removed. */
s32 soldier_bot_init_us(u8 *a0) {
 struct Moby *m=(struct Moby *)a0;
 struct SoldierBotVars *s=m->pvar;
 struct Moby *child;
 s->reaction.behavior=3;
 s->reaction.state=6;
 s->reaction.light_hit_sequence=16;
 s->reaction.heavy_hit_sequence=17;
 s->reaction.probe_range=0.6875f;
 s->reaction.probe_offset=0.9375f;
 s->reaction.repel=0.150000006f;
 s->reaction.hit_speed=0.25f;
 s->reaction.hit_up_speed=NTSC_FRAME_TIME;
 s->reaction.hit_acceleration=0.004166666884f;
 s->reaction.hit_fall_acceleration=0.01805555634f;
 s->reaction.damping=0.000555555569f;
 s->reaction.hit_frames[0]=6;
 s->reaction.hit_frames[1]=12;
 s->walker.boundary_path=s->unk_404;
 s->reaction.finish_frame=27;
 s->reaction.hit_frames[2]=6;
 s->reaction.hit_frames[3]=12;
 s->reaction.heavy_hit_share=0.5f;
 s->reaction.light_hit_share=0.200000003f;
 s->reaction.collision_id=s->unk_404;
 s->walker.radius=0.6875f;
 s->walker.clearance=0.3125f;
 s->reaction.no_flinch=1;
 s->reaction.light_hit_key=0;
 s->reaction.heavy_hit_key=0;
 *(s16 *)&s->reaction.flags=0;
 s->reaction.checks_ground=1;
 s->walker.step_up=1.25f;
 s->walker.step_down=2.1875f;
 s->walker.max_slope=DEG_TO_RAD(95.0f);
 s->walker.turn_limit=DEG_TO_RAD(50.0f);
 s->walker.gravity=0.002722222358f;

 walker_set_params(m,0.008333333768f,0.125f,(DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED),DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
 s->damage.look_distance=20;
 s->damage.look_height=14;
 if(!s->damage.max_health) {s->damage.max_health=10;s->damage.health=10.0f;}
 s->damage.life_state=1;
 s->damage.hit_sound=0;
 s->damage.suckable=0;
 s->damage.aim_height=1.6f;
 child=moby_spawn_us(0x1610,0x80);
 s->torso=child;
 if(!child) {moby_remove_us(a0);return 1;}
 if(s->unk_40E)child->mode_flags &=0xfbff;
 s->torso->parent=m;
 s->torso->position=m->position;
 s->torso->rotation=m->rotation;
 s->torso->light=m->light;
 moby_update_bounds_us(s->torso);
 *(u16 *)&s->torso->draw_dist=*(u16 *)&m->draw_dist;
 s->torso->update_dist=m->update_dist;
 s->torso->mode_flags|=0x100;
 s->torso->position=m->position;
 s->torso->rotation=m->rotation;
 mat3_from_euler_vu0_us((char *)s->torso+0xc0,&s->torso->rotation);
 s->unk_240=s->torso;
 *(s16 *)&s->torso->bangles=7;
 s->mode_done=1;
 m->scale=m->pclass->scale*1.25f;
 s->torso->scale=s->torso->pclass->scale*1.25f;
 if(s->area!=-1) {
  SoldierBotInitData *p=D_L05_001DF84C_00358B60+s->area*0x30;
  if(p->unk_32==1) {
   int value=*p->unk_40;
   s->area=-1;
   s->unk_388=value;
  }
 }
 soldier_bot_pick_move_mode((Mo_60C8 *)m);
 if(s->unk_3B8) {
  s->start_point=m->position;
  s->start_yaw=m->rotation.z;
  moby_set_state(m,7,4);
  show_359C78(m,s);
  goto configured;
 } else if(s->wait_moby!=-1) {
  moby_set_state(m,3,4);
  show_359C78(m,s);
  goto configured;
 } else if(s->wait_group!=-1) {
  if(s->unk_3AC) {
   moby_set_state(m,4,4);
   s->torso->mode_flags|=2;
   s->torso->mode_flags|=4;
  } else {
   moby_set_state(m,5,4);
   s->group_left=0;
  }
  show_359C78(m,s);
  goto configured;
 } else if(s->waiting) {
  moby_set_state(m,7,0);
  soldier_bot_anim_blend(m,2,0,0);
  show_359C78(m,s);
  goto configured;
 }

 moby_set_state(m,1,0);
 soldier_bot_anim_blend(m,0,0,0);
configured:
 if(s->unk_3C8) {
  m->collision=0;
  m->mode_flags=(m->mode_flags|0x41)&0xefff;
  moby_sounds_stop((Mo_60C8 *)m,1);
  s->torso->mode_flags|=0x41;
  s->torso->mode_flags&=0xefff;
  s->torso->collision=0;
  moby_sounds_stop((Mo_60C8 *)s->torso,1);
  m->mode_flags|=6;
  s->torso->mode_flags|=2;
  s->torso->mode_flags|=4;
 }
 if(s->delayed) {
  s->walker.flags|=4;
  s->walker.step_up=0.7f;
  s->walker.step_down=0.7f;
  m->mode_flags|=0x100;
  s->walker.max_slope=DEG_TO_RAD(720.0f);
  s->walker.flags|=1;
 }
 if(s->flying) {
  s->fires_on_the_move=1;
  s->reaction.heavy_hit_share=1.0f;
  s->reaction.light_hit_share=0.2f;
  moby_anim_blend_us(m,19,0,0);
  moby_anim_blend_us(s->torso,2,0,0);
  moby_anim_blend_us(m,19,0,1);
  moby_anim_blend_us(s->torso,2,0,1);
  s->walker.flags|=0x414;
 }
 return 0;
}
/* localdecomp:end func_L05_00358B60 */
