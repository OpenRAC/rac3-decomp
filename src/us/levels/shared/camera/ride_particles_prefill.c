#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"

#include "vu0.h"
extern s32 level_cuboids_l01_us;

/* localdecomp:start func_L01_003D02F8 */
#include "vu0.h"
__asm__(".extern D_L01_001DF374, 4");
__asm__(".extern D_L01_001DF36C, 4");
__asm__(".extern D_L01_001DF370, 4");
__asm__(".extern D_L01_001DF378, 4");
__asm__(".extern D_L01_001DF37C, 4");
__asm__(".extern D_L01_001DF340, 4");
extern f32 ride_prefill_side_offset_us;
extern f32 ride_prefill_angle_min_us;
extern f32 ride_prefill_angle_max_us;
extern f32 ride_prefill_height_min_us;
extern f32 ride_prefill_height_max_us;
extern f32 D_L01_001DF340;
extern s32 D_L01_001DFBC0_003D02F8;

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
} RideParticlesPrefillData;

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 angle;
} RideParticlesPrefillObj;


/*
 * Fills the air at the cuboid named with up to 160 fully faded-in particles, spread around the
 * moby's yaw and offset along its right axis.
 */
void ride_particles_prefill_us(u8 *obj, struct RideParticlesRecord *state)
{
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern u8 *ride_particle_spawn_us(u8 *, struct RideParticlesRecord *, f32 *, f32);
    f32 pos[4], base[4];
    f32 r, radius, angle;
    s32 i;
    RideParticlesPrefillData *p;
    if(state->unk_10<0) return;
    vec_scale_us(base,(f32 *)(obj+0xD0),ride_prefill_side_offset_us);
    vec_add_ab(base,base,(void *)((state->unk_64<<7)+level_cuboids_l01_us+0x30));
    for(i=0;i<160;i++) {
        r=rand_range_us(0.05f,1.0f);
        radius=(1.0f-r*r*r)*state->unk_54*2.0f+5.0f;
        r=rand_range_us(ride_prefill_angle_min_us*DEG_TO_RAD(1.0f),ride_prefill_angle_max_us*DEG_TO_RAD(1.0f));
        angle=angle_add_us(((RideParticlesPrefillObj *)obj)->angle,r);
        pos[0]=fast_cos_us(angle)*radius;
        pos[1]=fast_sin_us(angle)*radius;
        pos[2]=0.0f;
        pos[2]+=rand_range_us(ride_prefill_height_min_us,ride_prefill_height_max_us);
        vec_add_ab(pos,pos,base);
        p=ride_particle_spawn_us(obj,state,pos,1.0f);
        if(p==0) break;
        p->unk_14=1.0f;
    }
    state->next_frame=D_L01_001DFBC0_003D02F8+(s32)D_L01_001DF340;
    state->unk_20=12.0f;
}
/* localdecomp:end func_L01_003D02F8 */
