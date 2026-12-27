#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero_types.h"
#include "structs/vehicles_types.h"
/* localdecomp:start func_L39_00545088 */
extern u8 mp_game_cameras_us[];
extern u8 *D_001D5A54_sda_00545088,*D_001D5F30_sda_00545088;
extern int D_001DF738_sda;
extern void vec_scale_us(void *,void *,float);
extern void reticle_marker_add(int,void *,u32,void *,int,int,int,float,float,float,float,float,float,float);
extern int rumble_start_id(int,int);
extern void hover_vehicle_fire_missile_us(void *,void *,u32);
extern int timer_tick_short_us(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D8];
    /* 0x2D8 */ u8 *unk_2D8;
} HoverVehicleDriverWeaponData;

typedef struct {
    /* 0x000 */ u8 pad_00[0x1A0];
    /* 0x1A0 */ int unk_1A0;
} HoverVehicleDriverWeaponPad;


/* Per-frame update of a weapon-holder moby: draws a reticle with reticle_marker_add, counts a
 * charge, and when the pad button is pressed with a charge available uses one and fires via
 * `hover_vehicle_fire_missile_us`. */
void hover_vehicle_driver_weapon_us(struct Moby *m) {
 vu0_v4 pos;
 struct HoverVehicleVars *v=m->pvar;
 u8 *g=mp_game_cameras_us;
 HoverVehicleDriverWeaponPad *pad=D_001D5A54_sda_00545088;
 HoverVehicleDriverWeaponData *o;
 int player=0;
 o=v->unk_384;
 if(o && o->unk_2D8) {
  struct VehicleRecord *p=o->unk_2D8;
  pad=p->unk_2534;g=p->camera;player=p->player;
 }
 m->collision=0;
 vec_scale_us(&pos,g+0x380,250.0f);
 vec_add_ab(&pos,&pos,(u8 *)m+0x10);
 reticle_marker_add(player,m,0xff0fff0f,&pos,35,-1,4,1.0f,0.0f,90.0f,0.5f,0.5f,40.0f,40.0f);
 if(v->timer>0) {
  (v->counter)++;
  if(v->counter>10) v->counter=10;
 } else v->counter=0;
 if((pad->unk_1A0&0x28) && (u8 *)v->unk_384 && ((struct HoverVehicleDropBombRecord2 *)v->unk_384)->unk_2D8
    && ((HoverVehicleDropBombRecord2Unk2D8 *)((struct HoverVehicleDropBombRecord2 *)v->unk_384)->unk_2D8)->unk_320==0 && v->timer_37E==0
    && v->timer>0 && v->counter>=3) {
  if(!((SdaDataView *)D_001D5F30_sda_00545088)->unk_19B) (v->timer)--;
  v->timer2=25;
  if((u8 *)v->unk_384 && ((struct HoverVehicleDropBombRecord2 *)v->unk_384)->unk_2D8) {
   struct VehicleRecord *p=((struct HoverVehicleDropBombRecord2 *)v->unk_384)->unk_2D8;
   if(p->unk_1A14) rumble_start_id(D_001DF738_sda,(int)p->unk_2534);
  }
  hover_vehicle_fire_missile_us(m,&pos,0xffffffff);
 }
 timer_tick_short_us(&v->timer_37E);
 if(--v->timer2<=0 && v->timer<8) {
  v->timer2=25;(v->timer)++;
 }
 m->collision=((struct MobyClass *)m->pclass)->collision;
}
/* localdecomp:end func_L39_00545088 */
