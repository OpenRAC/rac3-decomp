#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/splitter_small_init.h"
#include "pvars/aquatos.h"
#include "vu0.h"
#include "structs/moby.h"

/* types of `splitter_small_init`, from upstream's L08_0039F5E0.c */

/* declared by functions of L08_0039F5E0.c, which this file was cut from */
extern int splitter_small_init(struct Moby *m);
extern void moby_set_state(void *, s32, s32);

/* declarations `splitter_small_init`'s C had before it in L08_0039F5E0.c */
extern void moby_sounds_stop(u8 *, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void walker_set_params(f32, f32, f32, f32, u8 *);
/* localdecomp:start func_L08_003A0AC0 */
extern void mat3_from_euler_vu0(void*,void*);
extern float rand_angle(void);
extern float raycast_down_height_front(float,void*,int,int);
extern int level_current;
__asm__(".extern D_001D545C_sda_0039EEF0, 4");
/* Initializes the small splitting enemy's pvars. It starts hidden when it waits for another
   moby, or sunk into the ground to emerge. Always returns 0. */
int splitter_small_init(struct Moby *moby) {
struct SplitterSmallVars *pvars=moby->pvar;
float ground_z;
pvars->position=moby->position;
if(!*(short *)&moby->uid){pvars->moby_index=-1;pvars->moby_index2=-1;}
moby->parent=0;
*(int *)&moby->rotation.x=0;*(int *)&moby->rotation.y=0;
mat3_from_euler_vu0((u8 *)moby+0xc0,(u8 *)moby+0xf0);
pvars->phase=rand_angle();
pvars->walker.clearance=0.25f;pvars->walker.radius=0.4f;pvars->walker.step_up=1.25f;pvars->walker.step_down=1.5f;
pvars->walker.max_slope=1.39626336f;pvars->walker.turn_limit=0.34906584f;pvars->walker.gravity=0.00392f;
walker_set_params(0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f, (u8 *)moby);
pvars->damage.look_distance=20;pvars->damage.look_height=14;
if(!pvars->damage.max_health){pvars->damage.max_health=1;pvars->damage.health=1.0f;}
if(!pvars->damage.damage){pvars->damage.damage=3;pvars->damage.damage2=3;pvars->damage.damage3=3;}
pvars->damage.aim_height=0.25f;
pvars->damage.hit_sound=1;pvars->damage.suckable=1;pvars->damage.riftable=1;pvars->damage.life_state=1;
moby_set_state(moby,3,0);
if(moby->cur_seq!=1)moby_anim_blend((u8 *)moby,1,0,0);
if((pvars->moby_index!=-1 || pvars->moby_index2!=-1) && level_current!=8) {
moby_set_state(moby,10,4);
moby->mode_flags=(moby->mode_flags|0x41)&0xefff;
moby->collision=0;
moby_sounds_stop((u8 *)moby,1);
}else if(pvars->unk_1C4==1){
ground_z=raycast_down_height_front(0.5f,(u8 *)moby+0x10,0,0);
if(moby->position.z-ground_z>3.0f) ground_z=moby->position.z;
moby->position.z=ground_z-1.0f;
moby->mode_flags=(moby->mode_flags|0x41)&0xefff;
moby->collision=0;
moby_sounds_stop((u8 *)moby,1);
}
return 0;
}
/* localdecomp:end func_L08_003A0AC0 */
