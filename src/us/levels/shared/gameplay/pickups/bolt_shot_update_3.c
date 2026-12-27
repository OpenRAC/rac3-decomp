#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
/* localdecomp:start func_L01_003CC9F0 */
typedef struct {
    /* 0x00 */ char unk_00[16];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 c2c;
    /* 0x30 */ char unk_30[0x90];
    /* 0xC0 */ s32 c0;
    /* 0xC4 */ void *c4;
    /* 0xC8 */ s32 c8;
    /* 0xCC */ s32 cc;
    /* 0xD0 */ s32 d0;
} CutsceneHiddenMoby;
extern s32 D_L01_001DF0E0,D_L01_001DF0E4,D_L01_001DF0E8;
__asm__(".extern D_L01_001DF0E0, 4");
__asm__(".extern D_L01_001DF0E4, 4");
__asm__(".extern D_L01_001DF0E8, 4");
extern void moby_point_position_us(void *,s32,void *);
extern s32 colour_lerp_us(s32,s32,f32);
extern void curve_handles_wobble(void *,s32);

/* Updates an effect object: reads its target point with moby_point_position, copies its position,
 * then sets four colour fields with colour_lerp by a timer ratio and calls `curve_handles_wobble`. */
void arc_shot_update_curve_us(struct Moby *obj){
 CutsceneHiddenMoby *d=obj->pvar;
 f32 t;
 if(d->c4){
  moby_point_position_us(d->c4,d->c8,d);
  *(vu0_q *)&d->pos=*(vu0_q *)&obj->position;
  t=(f32)d->d0/(f32)D_L01_001DF0E8;
  d->unk_24=colour_lerp_us(0,D_L01_001DF0E0,t);
  d->c2c=colour_lerp_us(0,D_L01_001DF0E4,t);
  d->unk_20=colour_lerp_us(0,D_L01_001DF0E0,t);
  d->unk_28=colour_lerp_us(0,D_L01_001DF0E4,t);
  curve_handles_wobble(d,d->c0);
 }
}
/* localdecomp:end func_L01_003CC9F0 */
