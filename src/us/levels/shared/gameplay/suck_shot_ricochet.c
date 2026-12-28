#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L01_00382620 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00382620;
/* Throws twenty grey sparks from the point where a Suck Cannon shot ricochets, sprayed to the
   side facing the camera. */
void suck_shot_ricochet_us(f32 *position) {
    extern f32 fast_atan2_us(f32,f32);
    extern f32 rand_range_us(f32,f32);
    extern f32 rand_range_signed_us(f32,f32);
    extern f32 angle_add_us(f32,f32);
    extern void dir_from_angles_us(void *,f32,f32,f32);
    extern void particle_spawn_ember_us(void *,void *,s32,s32,s32,s32,f32,f32,f32,f32,f32);
    vu0_v4 delta,velocity,spawn;
    f32 angle;
    s32 i;
    vec_sub_ab(&delta, &D_L01_001E2A40_00382620, position);
    angle=fast_atan2_us(delta.x,delta.y);
    for(i=19;i>=0;i--) {
        f32 speed=rand_range_us(0.5f,1.0f);
        s32 kind=(s32)rand_range_signed_us(1.0f,2.0f);
        f32 pitch, yaw;
        f32 scale=210000.0f;
        rand_range_us(0.1f,0.3f);
        pitch=rand_range_us(0.0f,DEG_TO_RAD(80.0f));
        yaw=rand_range_signed_us(0.0f,DEG_TO_RAD(80.0f));
        yaw=angle_add_us(angle,yaw);
        dir_from_angles_us(&velocity,speed*NTSC_FRAME_TIME,yaw,pitch);
        spawn.x=position[0]+rand_range_signed_us(0.0f,0.2f);
        spawn.y=position[1]+rand_range_signed_us(0.0f,0.2f);
        spawn.z=position[2]+rand_range_signed_us(0.0f,0.2f);
        particle_spawn_ember_us(&spawn,&velocity,30,127,0x7f7f7f,kind,rand_range_us(0.05f,0.2f)*scale,500.0f,1.0f,0.0f,1.0f);
    }
}
/* localdecomp:end func_L01_00382620 */
