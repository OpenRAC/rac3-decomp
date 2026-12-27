#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/globals_network.h"
/* localdecomp:start func_L39_0066B7F8 */
extern struct ShotEventAddRecord *shot_event_alloc(void);
extern u8 *guber_find_player(u32);
extern void *vehicle_find(u32);
extern void *guber_find_unit(u32);
extern s32 D_L39_002412E0;
extern s32 mp_app_channel_1_us;
extern u8 mp_network_state_us[];
extern s32 net_next_object_id_us(s32);
extern void dme_send_app_us(s32,s32,s32,s32,s32,void *);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2524];
    /* 0x2524 */ s32 unk_2524;
} ShotEventAddData;

typedef struct {
    /* 0x00 */ float xyz[3];
    /* 0x0C */ s32 tick;
    /* 0x10 */ u32 a,b;
    /* 0x18 */ s32 id;
    /* 0x1C */ u8 type;
} Packet;

/* Allocates a record via `shot_event_alloc` and fills it with the type (5 or more), position, two id
 * words and their resolved targets; when net is set also builds a packet from it. Returns the
 * result of that setup (details not traced). */
s32 shot_event_add_us(u32 a,u32 b,s32 type,s32 net,s32 id,s32 tick,s32 value,float *pos) {
 Packet packet;
 struct ShotEventAddRecord *p;
 if(type>=5) {
 p=shot_event_alloc();
 if(p) {
 p->type=type;
 p->net=net;
 if(pos) {
  float *dst=&p->unk_10.x;
  dst[0]=pos[0]; dst[1]=pos[1]; dst[2]=pos[2]; dst[3]=0;
 } else qzero(&p->unk_10);
 p->shooter_id=a;
 if(((a>>24)&15)==0) {
  ShotEventAddData *o=guber_find_player(a);
  p->unk_4C=o;
  if(o) p->unk_2C=o->unk_2524;
  else p->unk_2C=0;
 }
 p->target_id=b;
 p->unk_40=0; p->unk_44=0; p->unk_48=0;
 if(((b>>24)&15)==0) *(void * *)&p->unk_40=guber_find_player(b);
 else if(((b>>24)&15)==3) *(void * *)&p->unk_44=vehicle_find(b);
 else if(((b>>24)&15)==2) *(void * *)&p->unk_48=guber_find_unit(b);
 p->unk_60=0; p->unk_5C=0x106d;
 if(net) {
  struct MpNetworkState *g=mp_network_state_us;
  p->unk_38=D_L39_002412E0;
  p->shot_moby=value;
  p->unk_36=0;
  p->tick=g->time;
  p->remote_id=net_next_object_id_us(1);
  { float *src=&p->unk_10.x;
  packet.type=type;
  packet.id=p->remote_id; packet.a=a; packet.b=b;
  packet.xyz[0]=src[0];
  packet.xyz[1]=src[1];
  packet.xyz[2]=src[2];
  packet.tick=g->time;
  if(!g->offline) dme_send_app_us(g->reliable,g->connection,-1,mp_app_channel_1_us,32,&packet);
  }
 } else {
  p->tick=tick;
  p->unk_36=1;
  p->remote_id=id;
  p->unk_38=0;
 }
 return p->remote_id;
 }
 }
 return -1;
}
/* localdecomp:end func_L39_0066B7F8 */
