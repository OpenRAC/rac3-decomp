#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/09_tyhrranosis/weapons/shootable_blast_prop_update.h"

/* types of `shootable_blast_prop_update`, from upstream's L09_003F1600.c */
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) V87e;
typedef struct { char pad[32]; float rate; int pad24, timer, count; } G87e;

/* localdecomp:start func_L09_003F1A50 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_003EFBC8.c */

extern void *damage_queue_get(void *,int,int);
extern void moby_play_sound(int,int,void *);
extern float rand_range(float,float);
extern int rand_int(int,int);
extern void func_L01_00451FE0(void *,int,void *,int,int,int,int,int,int,int,float,float,float,float,float,float,float,float);

extern float zero_vector;
__asm__(".extern D_L09_001D66B0_003EFBC8, 16");

extern G87e camera_transform_tyhrranosis;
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
void shootable_blast_prop_update(u8 *moby) {
    u8 *pvars=*(u8 **)(moby+0x68);
    u8 *hit;
    float random_value;
    float size_ratio;
    int debris_value;
    struct { V87e pos; void *owner; int flags; int pad18; float power; int zero; } __attribute__((aligned(16))) damage_info;
    V87e blast_position;
    switch(moby[0x20]) {
    case 0:
        *(int *)pvars=8;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        hit=damage_queue_get(moby,-1,0);
        if(hit && *(u8 **)(hit+0x20) && *(short *)(*(u8 **)(hit+0x20)+0xAA)==0x1C0C) {
            moby_play_sound(0,0,moby);
            random_value=rand_range(10,20);
            debris_value=rand_int(90,150);
            func_L01_00451FE0(moby,255,&zero_vector,255,debris_value,0,0,35,0,3,0,1,0,1,2.5f,random_value,1,1);
            camera_transform_tyhrranosis.rate=0.5f;
            camera_transform_tyhrranosis.timer=25;
            camera_transform_tyhrranosis.count=0;
            moby[0x31]=0;
            *(unsigned short *)(moby+0x34)|=1;
            moby_set_state(moby,2,-1);
            damage_info.owner=*(void **)(hit+0x20);
            damage_info.power=100;
            damage_info.flags=0x10000;
            damage_info.zero=0;
            blast_position=*(V87e *)(moby+0x10);
            blast_position.z+=4;
            ball_damage(&blast_position,5,16,moby,&damage_info);
            blast_position.z-=8;
            ball_damage(&blast_position,5,16,moby,&damage_info);
        }
        break;
    case 2:
        size_ratio=*(float *)(moby+0x2C) / *(float *)(*(u8 **)(moby+0x24)+0x24);
        damage_info.pos=*(V87e *)(moby+0x10);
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
    moby[0xA8]=255;
}
/* localdecomp:end func_L09_003F1A50 */
