#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_0045FB90 */
#include "vu0.h"
extern s32 D_001D545C_0045FB90;
__asm__(".extern D_001D545C_0045FB90, 16");
extern f32 D_L01_001E0320;
__asm__(".extern D_L01_001E0320, 16");
extern f32 D_L01_001E0330_0045FB90;
__asm__(".extern D_L01_001E0330_0045FB90, 16");
extern f32 D_L01_001E0328_0045FB90;
__asm__(".extern D_L01_001E0328_0045FB90, 16");
/* Update for particle type 0, a two-ended particle (probably a falling streak): moves both ends
   by its velocity, applies gravity, and frees it below the ground or outside the level. */
void particle_update_falling_streak_us(Particle *particle) {
    extern void particle_free_us(Particle *);
    extern f32 height_map_at(void *);
    vu0_v4 *vars=&particle->data.falling_streak.velocity;
    vu0_v4 delta;
    s32 x,y;
    f32 oldx,oldy;
    f32 floor=vars->w;
    if(D_001D545C_0045FB90==15) {
        if(particle->position.z<floor) {particle_free_us(particle);return;}
    } else if(particle->position.z<floor || particle->position.x<0.0f || particle->position.y<0.0f || particle->position.x>1024.0f || particle->position.y>1024.0f) goto kill;
    vec_add_ab(&delta, vars, &D_L01_001E0320);
    oldx=particle->data.falling_streak.tail.x;
    oldy=particle->data.falling_streak.tail.y;
    x=(s32)oldx;
    y=(s32)oldy;
    vec_add_ab(&particle->data.falling_streak.tail, &particle->data.falling_streak.tail, &delta);
    vec_add_ab(&particle->position, &particle->position, &delta);
    if(particle->timer!=2 && (x!=(s32)particle->data.falling_streak.tail.x || y!=(s32)particle->data.falling_streak.tail.y)) {
        vu0_v4 first,second;
        first=particle->data.falling_streak.tail;
        if (!(height_map_at(&first)<D_L01_001E0330_0045FB90)) {second=particle->data.falling_streak.tail;floor=height_map_at(&second);} else {
            floor=D_L01_001E0330_0045FB90;
        }
        if(particle->data.falling_streak.tail.z<floor) {
kill:
            particle_free_us(particle);
            return;
        }
    }
    ((f32 *)vars)[2]-=0.00272222236f;
    ((vu0_v4 *) vars)->w=floor+D_L01_001E0328_0045FB90;
    return;
}
/* localdecomp:end func_L01_0045FB90 */
