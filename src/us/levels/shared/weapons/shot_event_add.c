#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* localdecomp:start func_L39_0066B7F8 */
extern u8 *shot_event_alloc(void);
extern u8 *guber_find_player(u32);
extern void *vehicle_find(u32);
extern void *guber_find_unit(u32);
extern s32 D_L39_002412E0;
extern s32 mp_app_channel_1_us;
extern u8 mp_network_state_us[];
extern s32 func_00197588(s32);
extern void func_0014AD08(s32,s32,s32,s32,s32,void *);
typedef struct { float xyz[3]; s32 tick; u32 a,b; s32 id; u8 type; } Packet;

/* Allocates a record via `shot_event_alloc` and fills it with the type (5 or more), position, two id
 * words and their resolved targets; when net is set also builds a packet from it. Returns the
 * result of that setup (details not traced). */
s32 shot_event_add(u32 a,u32 b,s32 type,s32 net,s32 id,s32 tick,s32 value,float *pos) {
 Packet packet;
 u8 *p;
 if(type>=5) {
 p=shot_event_alloc();
 if(p) {
 *(short *)(p+0x34)=type;
 *(s32 *)(p+0x64)=net;
 if(pos) {
  float *dst=(float *)(p+0x10);
  dst[0]=pos[0]; dst[1]=pos[1]; dst[2]=pos[2]; dst[3]=0;
 } else qzero(p+0x10);
 *(u32 *)(p+0x54)=a;
 if(((a>>24)&15)==0) {
  u8 *o=guber_find_player(a);
  *(void **)(p+0x4c)=o;
  if(o) *(s32 *)(p+0x2c)=*(s32 *)(o+0x2524);
  else *(s32 *)(p+0x2c)=0;
 }
 *(u32 *)(p+0x50)=b;
 *(s32 *)(p+0x40)=0; *(s32 *)(p+0x44)=0; *(s32 *)(p+0x48)=0;
 if(((b>>24)&15)==0) *(void **)(p+0x40)=guber_find_player(b);
 else if(((b>>24)&15)==3) *(void **)(p+0x44)=vehicle_find(b);
 else if(((b>>24)&15)==2) *(void **)(p+0x48)=guber_find_unit(b);
 *(s32 *)(p+0x60)=0; *(s32 *)(p+0x5c)=0x106d;
 if(net) {
  u8 *g=mp_network_state_us;
  *(s32 *)(p+0x38)=D_L39_002412E0;
  *(s32 *)(p+0x28)=value;
  *(short *)(p+0x36)=0;
  *(s32 *)(p+0x3c)=*(s32 *)(g+0x128);
  *(s32 *)(p+0x58)=func_00197588(1);
  { float *src=(float *)(p+0x10);
  packet.type=type;
  packet.id=*(s32 *)(p+0x58); packet.a=a; packet.b=b;
  packet.xyz[0]=src[0];
  packet.xyz[1]=src[1];
  packet.xyz[2]=src[2];
  packet.tick=*(s32 *)(g+0x128);
  if(!*(s32 *)(g+0x170)) func_0014AD08(g[0x7d4],*(s32 *)(g+4),-1,mp_app_channel_1_us,32,&packet);
  }
 } else {
  *(s32 *)(p+0x3c)=tick;
  *(short *)(p+0x36)=1;
  *(s32 *)(p+0x58)=id;
  *(s32 *)(p+0x38)=0;
 }
 return *(s32 *)(p+0x58);
 }
 }
 return -1;
}
/* localdecomp:end func_L39_0066B7F8 */
