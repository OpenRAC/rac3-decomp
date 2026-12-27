#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "common.h"
typedef struct {
    void (*unk_00)(void *);
    void (*unk_04)(void *);
    u8 pad8[8];
    void (*unk_10)(u8 *);
} SaucerHandlerVtable;
typedef struct {
    u8 pad[0x30];
    u8 unk_30;
    u8 pad2[3];
    u16 unk_34;
    u8 pad3[0x98 - 0x36];
    int unk_98;
} S_3A9AC0m;
typedef struct {
    u8 pad0[0x60];
    s32 group;
} CarrierGroupVars;
#include "vu0.h"
extern u8 *map_path_table_veldin_us[];
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(S_3A9AC0m *, int, int);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void rider_carrier_init_us(struct Moby *, struct RiderCarrierVars *);
extern void rider_carrier_attach_from_group(struct Moby *, CarrierGroupVars *);
#include "vu0.h"
#include "structs/hero.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_003A96F8 */
#include "vu0.h"
extern f32 rider_carrier_look_ahead_min,rider_carrier_turn_speed_us;
extern s32 rider_carrier_start_delay_us;

typedef struct {
    /* 0x000 */ u8 pad_00[0xC70];
    /* 0xC70 */ s32 unk_C70;
} RiderCarrierInitData;

__asm__(".extern D_L01_001DE3E8, 4");
__asm__(".extern D_L01_001DE414, 4");
__asm__(".extern D_L01_001DE47C, 4");
/* Initializes the carrier: faces it along its first path, seeds the hover phases, then parks it,
   attaches a rider or starts it waiting according to the level settings. */
void rider_carrier_init_us(struct Moby *m, struct RiderCarrierVars *s) {
 extern void spline_measure_segments(s32,s32);
 extern f32 vec_length_xy_us(void *);
 extern f32 fast_atan2_us(f32,f32);
 extern void mat3_from_euler_vu0_us(void *,void *);
 extern void rider_carrier_set_base_pose(struct RiderCarrierVars *,Vec4,Vec4);
 extern f32 rand_range_us(f32,f32);
 extern SaucerHandlerVtable *class_vtable_get_kind0(s32,s32);
 extern void rider_carrier_attach_from_group(struct Moby *,CarrierGroupVars *);
 extern void moby_set_state(S_3A9AC0m *,int,int);
 Vec4 pos,rot;
 SaucerHandlerVtable *table;
 s32 changed=0,i;
 if(s->unk_50==0 || abs_asm(s->unk_50)==2) {
  s32 *ids=&s->path, *states=(s32 *)&s->unk_C74[12];
  for(i=0;i<4;i++) {
   if(states[i]!=-1) {
    spline_measure_segments(ids[i],0);
    changed=1;
   }
  }
  spline_measure_segments(s->spline_index,0);
 }
 m->update_dist=255;
 if(m->draw_dist<128) m->draw_dist=128;
 if(s->spline_index!=-1 && !changed) {
  u8 *rotation=&m->rotation;
  {
   u8 *target=map_path_table_veldin_us[s->spline_index];
   vec_sub_ba(&pos, (target+0x10), &m->position);
  }
  qzero(rotation);
  m->rotation.y=-fast_atan2_us(vec_length_xy_us(&pos),pos.v[2]);
  m->rotation.z=fast_atan2_us(pos.v[0],pos.v[1]);
  mat3_from_euler_vu0_us(m->matrix,rotation);
 }
 pos=*(Vec4 *)&m->position;
 rot=*(Vec4 *)&m->rotation;
 rider_carrier_set_base_pose(s,pos,rot);
 { f32 amplitude=rider_carrier_look_ahead_min;
 s->unk_D20=0;
 s->unk_D1C=-1;
 s->x_d0_c=-1;
 s->unk_D00=rand_range_us(-amplitude,amplitude); }
 s->unk_D04=rand_range_us(0.0f,3.141592741f);
 { f32 phase=rand_range_us(0.0f,3.141592741f);
 f32 speed=rider_carrier_turn_speed_us*0.0166666675f;
 f32 scale;
 qzero(&s->goal);
 scale=s->scale;
 s->phase=phase;
 s->distance=speed*scale;
 s->unk_C44=1.0f;
 s->scale2=s->scale;
 s->pulse_state=0;
 s->unk_CFC=0.0f;
 s->unk_C60=0;
 s->unk_CEC=-1;
 s->owner=0;
 s->settings=0;
 s->unk_C48=0; }
 if(s->unk_50>0) {
  s32 i;
  table=class_vtable_get_kind0(6625,108);
  s->unk_50=-s->unk_50;
  for(i=0;i<4;i++) {
   if(((s32 *)&s->unk_C74[12])[i]!=-1) break;
  }
  if(i<4) {
   struct Moby *target=(struct Moby *)map_path_table_veldin_us[((RiderCarrierInitData *)((u8 *)s+(i<<2)))->unk_C70];
   s->start_position=target->position;
   vec_sub_ab(&pos, ((u8 *)target+0x20), ((u8 *)target+0x10));
   qzero(&s->unk_D40);
   s->unk_D40.y=-fast_atan2_us(vec_length_xy_us(&pos),pos.v[2]);
   s->unk_D40.z=fast_atan2_us(pos.v[0],pos.v[1]);
  } else {
   s->start_position=m->position;
   s->unk_D40=m->rotation;
  }
  s->unk_5E=6;
  s->unk_5F=4;
  table->unk_00(m);
 } else if(s->unk_D2E) {
  rider_carrier_attach_from_group(m,(CarrierGroupVars *)s);
  s->timer=rider_carrier_start_delay_us;
  s->unk_C44=0.0f;
  moby_set_state((S_3A9AC0m *)m,2,1);
 } else {
  moby_set_state((S_3A9AC0m *)m,1,0);
 }
}
/* localdecomp:end func_L01_003A96F8 */
