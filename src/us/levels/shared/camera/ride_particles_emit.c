#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"


/* localdecomp:start func_L01_003D0100 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ f32 life;
} Particle_003D1A50;
extern s32 ride_particle_batch_count_us;
extern f32 D_L01_001DF340;
extern s32 D_L01_001DFBC0_003D0100;

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 angle;
} RideParticlesEmitObj;

__asm__(".extern D_L01_001DF31C, 4");
__asm__(".extern D_L01_001DF340, 4");
/* Emits a batch of particles in an arc ahead of the moby's yaw around the path point, already
   faded in. Before the end of the path the batch is pushed back and down; then the next emission
   time is set. */
void ride_particles_emit_us(u8 *obj,struct RideParticlesRecord *state) {
    extern void vec_scale_us(void *,void *,f32);
    extern f32 rand_range_us(f32,f32);
    extern f32 angle_add_us(f32,f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern u8 *ride_particle_spawn_us(u8 *,struct RideParticlesRecord *,f32 *,f32);
    vu0_v4 point,offset;
    f32 r,angle;
    s32 i;
    Particle_003D1A50 *p;
    s32 delay;
    if(state->unk_10<0) return;
    if(state->progress<1.0f) {
        qzero(&offset);
        vec_scale_us(&offset,obj+0xC0,-5.0f);
        offset.z-=5.0f;
    }
    for(i=0;i<ride_particle_batch_count_us;) {
        r=rand_range_us(0.0f,1.0f);
        r=(1.0f-r*r*r)* state->unk_54*2.0f+5.0f;
        angle=angle_add_us(((RideParticlesEmitObj *)obj)->angle,rand_range_us(-DEG_TO_RAD(55.0f),DEG_TO_RAD(55.0f)));
        point.x=fast_cos_us(angle)*r;
        point.y=fast_sin_us(angle)*r;
        point.z=0.0f;
        vec_add_ba(&point,&point,&state->unk_140);
        point.z+=rand_range_us(-12.0f,2.0f);
        if(state->progress<1.0f) vec_add_ab(&point,&point,&offset);
        p=(Particle_003D1A50 *)ride_particle_spawn_us(obj,state,(f32 *)&point,1.0f);
        if(!p) break;
        i++;
        p->life=1.0f;
    }
    delay=D_L01_001DFBC0_003D0100+((s32)D_L01_001DF340);
    state->unk_20=12.0f;
    state->next_frame=delay;
}
/* localdecomp:end func_L01_003D0100 */
