#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/09_tyhrranosis/weapons/shootable_blast_prop_update.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/weapons_types.h"

/* types of `shootable_blast_prop_update`, from upstream's L09_003F1600.c */

/* localdecomp:start func_L09_003F1A50 */
extern void *damage_queue_get(void *,int,int);
extern void moby_play_sound(int,int,void *);
extern float rand_range(float,float);
extern int rand_int(int,int);
extern void crate_debris_spawn(void *,int,void *,int,int,int,int,int,int,int,float,float,float,float,float,float,float,float);

extern float zero_vector;
__asm__(".extern D_L09_001D66B0_003EFBC8, 16");

extern struct CameraTransform camera_transform_tyhrranosis;
__asm__(".extern D_L09_001E2B80, 0");
extern void moby_set_state(void *,int,int);
extern int ball_damage(void *,float,int,void *,void *);
extern int sphere_in_view(void *,int,float);
extern void spawn_dust_ring(void *);
extern void spawn_falling_debris(void *);
extern int timer_tick(int *);
extern void moby_remove(void *);


/* Update for an object that a shot (class 0x1C0C) blows up: it throws debris, shakes the camera
   (probably), hides, damages everything around it, emits dust and debris for 8 frames and is
   removed. */
void shootable_blast_prop_update(struct Moby *moby) {
    struct ShootableBlastPropVars *pvars=moby->pvar;
    struct Moby *hit;
    float random_value;
    float size_ratio;
    int debris_value;
    struct { vu0_v4 pos; void *owner; int flags; int pad18; float power; int zero; } __attribute__((aligned(16))) damage_info;
    vu0_v4 blast_position;
    switch(moby->state) {
    case 0:
        pvars->timer=8;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        hit=damage_queue_get(moby,-1,0);
        if(hit && *(u8 **)&hit->state && ((ShootableBlastPropUpdateState *)(*(u8 **)&hit->state))->oclass==0x1C0C) {
            moby_play_sound(0,0,moby);
            random_value=rand_range(10,20);
            debris_value=rand_int(90,150);
            crate_debris_spawn(moby,255,&zero_vector,255,debris_value,0,0,35,0,3,0,1,0,1,2.5f,random_value,1,1);
            camera_transform_tyhrranosis.shake=0.5f;
            camera_transform_tyhrranosis.timer=25;
            camera_transform_tyhrranosis.timer_2C=0;
            moby->in_view=0;
            moby->mode_flags|=1;
            moby_set_state(moby,2,-1);
            damage_info.owner=*(void **)&hit->state;
            damage_info.power=100;
            damage_info.flags=0x10000;
            damage_info.zero=0;
            blast_position=*(vu0_v4 *)&moby->position;
            blast_position.z+=4;
            ball_damage(&blast_position,5,16,moby,&damage_info);
            blast_position.z-=8;
            ball_damage(&blast_position,5,16,moby,&damage_info);
        }
        break;
    case 2:
        size_ratio=moby->scale / moby->pclass->scale;
        damage_info.pos=*(vu0_v4 *)&moby->position;
        damage_info.pos.w=size_ratio*8;
        if(sphere_in_view(&damage_info,0,128)>=0) {
            spawn_dust_ring(moby);
            spawn_falling_debris(moby);
        }
        if(timer_tick((int *)pvars))moby_set_state(moby,3,-1);
        break;
    case 3:
        moby_remove(moby);
        return;
    }
    moby->hit=255;
}
/* localdecomp:end func_L09_003F1A50 */
