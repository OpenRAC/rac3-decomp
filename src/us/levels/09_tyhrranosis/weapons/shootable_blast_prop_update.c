#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/weapons_types.h"
/* localdecomp:start func_L09_003EFBC8 */
extern void *damage_queue_get(void *,int,int);
extern void moby_play_sound_us(int,int,void *);
extern float rand_range_us(float,float);
extern int rand_int_us(int,int);
extern void crate_debris_spawn_us(void *,int,void *,int,int,int,int,int,int,int,float,float,float,float,float,float,float,float);
extern float D_L09_001D66B0_003EFBC8;
__asm__(".extern D_L09_001D66B0_003EFBC8, 16");

extern struct CameraTransform camera_transform_tyhrranosis_us;
__asm__(".extern D_L09_001E2C00, 0");
extern void moby_set_state(void *,int,int);
extern int ball_damage_us(void *,float,int,void *,void *);
extern int sphere_in_view(void *,int,float);
extern void spawn_dust_ring_us(void *);
extern void spawn_falling_debris_us(void *);
extern int timer_tick_us(int *);
extern void moby_remove_us(void *);


/* Steps a trap-like moby: state 0 initializes, state 1 waits for `damage_queue_get` to report a hit
 * by a class 0x1C0C moby and then deals ball_damage above and below it, state 2 runs effects until
 * its timer ends, state 3 removes it. */
void shootable_blast_prop_update_us(struct Moby *m) {
    struct ShootableBlastPropVars *t=m->pvar;
    struct Moby *hit;
    float rand;
    float frac;
    int timer;
    struct { vu0_v4 pos; void *owner; int flags; int pad18; float power; int zero; } __attribute__((aligned(16))) data;
    vu0_v4 v;
    switch(m->state) {
    case 0:
        t->timer=10;
        moby_set_state(m,1,-1);
        break;
    case 1:
        hit=damage_queue_get(m,-1,0);
        if(hit && *(u8 **)&hit->state && ((ShootableBlastPropUpdateState *)(*(u8 **)&hit->state))->unk_AA==0x1C0C) {
            moby_play_sound_us(0,0,m);
            rand=rand_range_us(10,20);
            timer=rand_int_us(90,150);
            crate_debris_spawn_us(m,255,&D_L09_001D66B0_003EFBC8,255,timer,0,0,35,0,3,0,1,0,1,2.5f,rand,1,1);
            camera_transform_tyhrranosis_us.shake=0.5f;
            camera_transform_tyhrranosis_us.timer=30;
            camera_transform_tyhrranosis_us.timer_2C=0;
            m->in_view=0;
            m->mode_flags|=1;
            moby_set_state(m,2,-1);
            data.owner=*(void **)&hit->state;
            data.power=100;
            data.flags=0x10000;
            data.zero=0;
            v=*(vu0_v4 *)&m->position;
            v.z+=4;
            ball_damage_us(&v,5,16,m,&data);
            v.z-=8;
            ball_damage_us(&v,5,16,m,&data);
        }
        break;
    case 2:
        frac=m->scale / m->pclass->scale;
        data.pos=*(vu0_v4 *)&m->position;
        data.pos.w=frac*8;
        if(sphere_in_view(&data,0,128)>=0) {
            spawn_dust_ring_us(m);
            spawn_falling_debris_us(m);
        }
        if(timer_tick_us((int *)t))moby_set_state(m,3,-1);
        break;
    case 3:
        moby_remove_us(m);
        return;
    }
    m->hit=255;
}
/* localdecomp:end func_L09_003EFBC8 */
