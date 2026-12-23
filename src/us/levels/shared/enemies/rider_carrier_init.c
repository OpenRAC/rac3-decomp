#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003AAE80 (src/levels/shared/L01_003A4970.c). */
#include "common.h"
typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
    u8 pad8[8];
    void (*f10)(u8 *);
} SaucerHandlerVtable;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x30];
    u8 b30;
    u8 pad2[3];
    u16 h34;
    u8 pad3[0x98 - 0x36];
    int x98;
} S_3A9AC0m;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_003AB448;
typedef struct {
    u8 pad0[0x60];
    s32 group;
} CarrierGroupVars;
#include "vu0.h"
#define MU8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define MU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define MS32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define MF32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define MPTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct { u8 p[0x12]; s16 n; u8 p14[0xC]; s32 *list; u8 p24[0xC]; } SaucerCuboidGroup;
typedef struct { s32 count; u8 p4[0x1C]; SaucerCuboidGroup recs[1]; } SaucerCuboidGroupTable;
extern SaucerCuboidGroupTable *D_L01_001DFC4C;
extern u8 *map_path_table_veldin_us[];
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(S_3A9AC0m *, int, int);
#define GRP(i) (&D_L01_001DFC4C->recs[i])
#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define L(p, o) (*(unsigned long *)((u8 *)(p) + (o)))
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void rider_carrier_init(u8 *, u8 *);
extern void rider_carrier_attach_from_group(u8 *, CarrierGroupVars *);
extern void moby_set_state(S_3A9AC0m *, int, int);
#include "vu0.h"

/* localdecomp:start func_L01_003A96F8 */
#include "vu0.h"
extern u8 *map_path_table_veldin_us[];
extern f32 rider_carrier_look_ahead_min,rider_carrier_turn_speed_us;
extern s32 rider_carrier_start_delay_us;
__asm__(".extern D_L01_001DE3E8, 4");
__asm__(".extern D_L01_001DE414, 4");
__asm__(".extern D_L01_001DE47C, 4");
void rider_carrier_init(u8 *m, u8 *s) {
 extern void spline_measure_segments(s32,s32);
 extern f32 func_003887A0(void *);
 extern f32 func_00388A28(f32,f32);
 extern void func_00388BD0(void *,void *);
 extern void rider_carrier_set_base_pose(u8 *,Vec4_003AB448,Vec4_003AB448);
 extern f32 func_0037E250(f32,f32);
 extern SaucerHandlerVtable *class_vtable_get_kind0(s32,s32);
 extern void rider_carrier_attach_from_group(u8 *,CarrierGroupVars *);
 extern void moby_set_state(S_3A9AC0m *,int,int);
 Vec4_003AB448 pos,rot;
 SaucerHandlerVtable *table;
 s32 changed=0,i;
 if(*(s32 *)(s+0x50)==0 || abs_asm(*(s32 *)(s+0x50))==2) {
  s32 *ids=(s32 *)(s+0xc70), *states=(s32 *)(s+0xc80);
  for(i=0;i<4;i++) {
   if(states[i]!=-1) {
    spline_measure_segments(ids[i],0);
    changed=1;
   }
  }
  spline_measure_segments(*(s32 *)(s+0xc50),0);
 }
 m[0x30]=255;
 if(*(s16 *)(m+0x32)<128) *(s16 *)(m+0x32)=128;
 if(*(s32 *)(s+0xc50)!=-1 && !changed) {
  u8 *rotation=m+0xf0;
  {
   u8 *target=map_path_table_veldin_us[*(s32 *)(s+0xc50)];
   vec_sub_ba(&pos, (Vec4_003AB448 *)(target+0x10), (Vec4_003AB448 *)(m+0x10));
  }
  qzero(rotation);
  *(f32 *)(m+0xf4)=-func_00388A28(func_003887A0(&pos),pos.v[2]);
  *(f32 *)(m+0xf8)=func_00388A28(pos.v[0],pos.v[1]);
  func_00388BD0(m+0xc0,rotation);
 }
 pos=*(Vec4_003AB448 *)(m+0x10);
 rot=*(Vec4_003AB448 *)(m+0xf0);
 rider_carrier_set_base_pose(s,pos,rot);
 { f32 amplitude=rider_carrier_look_ahead_min;
 *(s32 *)(s+0xd20)=0;
 *(s32 *)(s+0xd1c)=-1;
 *(s32 *)(s+0xd0c)=-1;
 *(f32 *)(s+0xd00)=func_0037E250(-amplitude,amplitude); }
 *(f32 *)(s+0xd04)=func_0037E250(0.0f,3.141592741f);
 { f32 phase=func_0037E250(0.0f,3.141592741f);
 f32 speed=rider_carrier_turn_speed_us*0.0166666675f;
 f32 scale;
 qzero(s+0xd50);
 scale=*(f32 *)(s+0xc64);
 *(f32 *)(s+0xd08)=phase;
 *(f32 *)(s+0xd18)=speed*scale;
 *(f32 *)(s+0xc44)=1.0f;
 *(f32 *)(s+0xc6c)=*(f32 *)(s+0xc64);
 *(s32 *)(s+0xc40)=0;
 *(f32 *)(s+0xcfc)=0.0f;
 *(s32 *)(s+0xc60)=0;
 *(s32 *)(s+0xcec)=-1;
 *(s32 *)(s+0x64)=0;
 *(s32 *)(s+0x68)=0;
 *(s32 *)(s+0xc48)=0; }
 if(*(s32 *)(s+0x50)>0) {
  s32 i;
  table=class_vtable_get_kind0(6625,108);
  *(s32 *)(s+0x50)=-*(s32 *)(s+0x50);
  for(i=0;i<4;i++) {
   if(((s32 *)(s+0xc80))[i]!=-1) break;
  }
  if(i<4) {
   u8 *target=map_path_table_veldin_us[*(s32 *)(s+(i<<2)+0xc70)];
   *(u128_t *)(s+0xd30)=*(u128_t *)(target+0x10);
   vec_sub_ab(&pos, (Vec4_003AB448 *)(target+0x20), (Vec4_003AB448 *)(target+0x10));
   qzero(s+0xd40);
   *(f32 *)(s+0xd44)=-func_00388A28(func_003887A0(&pos),pos.v[2]);
   *(f32 *)(s+0xd48)=func_00388A28(pos.v[0],pos.v[1]);
  } else {
   *(u128_t *)(s+0xd30)=*(u128_t *)(m+0x10);
   *(u128_t *)(s+0xd40)=*(u128_t *)(m+0xf0);
  }
  s[0x5e]=6;
  s[0x5f]=4;
  table->f0(m);
 } else if(*(s16 *)(s+0xd2e)) {
  rider_carrier_attach_from_group(m,(CarrierGroupVars *)s);
  *(s32 *)(s+0xcf4)=rider_carrier_start_delay_us;
  *(f32 *)(s+0xc44)=0.0f;
  moby_set_state((S_3A9AC0m *)m,2,1);
 } else {
  moby_set_state((S_3A9AC0m *)m,1,0);
 }
}
/* localdecomp:end func_L01_003A96F8 */
