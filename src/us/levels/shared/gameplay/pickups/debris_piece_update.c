#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L01_002FB7B0 */
#include "vu0.h"
extern DebrisSmokeColors debris_smoke_colors_us;
extern vu0_v4 coll_hit_normal_us;
/* Update of a debris piece: may leave smoke, tumbles, moves (bouncing off the world if set to),
   falls, shrinks over the last quarter of its life and is removed when it expires or leaves the
   map. */
void debris_piece_update_us(struct Moby *self)
{
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 colour_swap_channels(s32,s32);
    extern void particle_spawn_smoke_puff(void *,void *,s32,s32,s32,s32,s32,s32);
    extern f32 angle_add_us(f32,f32);
    extern s32 coll_line_us(void *,void *,s32,void *,s32);
    extern void vec_reflect(void *,void *,void *);
    extern f32 vec_length_us(void *);
    extern void moby_offset_along_gravity(void *,void *,void *,f32);
    extern void moby_remove_us(void *);
    extern s32 timer_tick_short_us(void *);
    struct DebrisPieceVars *vars=self->pvar;
    s32 spawn=1;
    s32 quarter;
    union { DebrisSmokeColors colors; vu0_v4 old; } temporary;
    if(vars->mode!=0) {
        if(rand_below_us(2)) spawn=0;
    }
    if((self->class_byte&1) && spawn) {
        vu0_v4 direction;
        temporary.colors=debris_smoke_colors_us;
        {
            vu0_v4 random={0};
            random.x=rand_range_us(-1.0f,1.0f);
            random.y=rand_range_us(-1.0f,1.0f);
            random.z=rand_range_us(-1.0f,1.0f);
            direction=random;
        }
        vec_set_length_us(&direction,&direction,0.0166666675f);
        if(self->class_byte&0xfe) {
            s32 color=colour_swap_channels(temporary.colors.a[rand_below_us(4)],self->class_byte>>1);
            s32 other=colour_swap_channels(0x4fff,self->class_byte>>1);
            particle_spawn_smoke_puff(&self->position,&direction,color,other,45,50,120,1);
        } else {
            particle_spawn_smoke_puff(&self->position,&direction,temporary.colors.a[rand_below_us(4)],0x4fff,45,50,120,1);
        }
    }
    self->rotation.x=angle_add_us(self->rotation.x,vars->angle);
    self->rotation.y=angle_add_us(self->rotation.y,vars->angle2);
    if(vars->bounces) {
        temporary.old=self->position;
        vec_add_ab(&self->position,&self->position,vars);
        if(coll_line_us(&temporary.old,&self->position,16,self,0)) {
            vec_reflect(vars,vars,&coll_hit_normal_us);
            vec_set_length_us(vars,vars,vec_length_us(vars)*0.800000012f);
        }
    } else {
        vec_add_ab(&self->position,&self->position,vars);
    }
    moby_offset_along_gravity(self,vars,vars,0.00405555591f);
    if(self->position.x<0.0f || self->position.y<0.0f || self->position.z<0.0f) {
        moby_remove_us(self);
        return;
    }
    quarter=vars->life_1A/4;
    if(vars->life_18<quarter) {
        self->scale=vars->scale*(f32)vars->life_18/(f32)quarter;
    }
    if(timer_tick_short_us(&vars->life_18)) moby_remove_us(self);
}
/* localdecomp:end func_L01_002FB7B0 */
