#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_003C0398 */
extern vu0_v4 D_L03_001E24C0_003C0398;
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* Spawns `count` pairs of sparkles with particle_spawn_sparkle near the given position, with random
 * size, spin and velocity heading toward a fixed point, jittering the position each time and
 * setting byte 9 of each to 0x74. */
void phoenix_collectible_b2_sparkle_burst_us(f32 *position, s32 count) {
    vu0_v4 velocity, at, delta, axis, base;
    f32 size, angle;
    s32 spin, i;
    u8 *p;
    vec_sub_ab(&delta, &D_L03_001E24C0_003C0398, position);
    vec_set_length_us(&base, &delta, 0.3f);
    delta.z=0.0f;
    axis.x=0.0f;
    axis.y=0.0f;
    axis.z=1.0f;
    axis.w=1.0f;
    for(i=0;i<count;i++) {
        size=rand_range_us(0.5f, 2.0f);
        spin=rand_below_us(2);
        if(spin==0) spin--;
        angle=rand_range_us(-DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f));
        vec_rotate_axis_us(&velocity, &delta, &axis, angle);
        vec_set_length_us(&velocity, &velocity, rand_range_us(0.05f, 3.0f)*NTSC_FRAME_TIME);
        velocity.z=rand_range_us(1.0f,5.0f)*NTSC_FRAME_TIME;
        vec_add_ab(&at, position, &base);
        position[0]+=rand_range_signed_us(0.0f,0.15f);
        position[1]+=rand_range_signed_us(0.0f,0.15f);
        position[2]+=rand_range_signed_us(0.0f,0.15f);
        p=particle_spawn_sparkle(&at,60,size*0.1f,size,0xDD10FFFF,0,spin,&velocity,0.002f,0);
        if(p) p[9]=0x74;
        p=particle_spawn_sparkle(&at,60,size*0.07f,size*0.7f,0xDD10FFFF,1,-spin,&velocity,0.002f,0);
        if(p) p[9]=0x74;
    }
}
/* localdecomp:end func_L03_003C0398 */
