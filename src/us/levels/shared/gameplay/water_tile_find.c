#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 open_rifts_us[] __attribute__((section(".sdata")));
extern void open_rifts_repel_merge_us(void);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_004C5480 */
#include "vu0.h"
extern s32 open_rifts_us[] __attribute__((section(".sdata")));  /* six moby slots */
extern u8 zero_vector_us_l01[8];
extern WaterTileFindInfo particle_type_textures_us;
/* Keeps the six mobys of `open_rifts_us` apart: one within 50 (squared dist_sq, dist2) is pushed
   away by a fifth of the gap, scaled by 1/d up to 0.75; one closer than 0.01 merges into the
   other (two bursts of sparks, half its +0x68 added up to 1.5) and its moby gets state 4. */
void open_rifts_repel_merge_us(void) {
    extern f32 vec_distance_squared(void *, void *);
    extern void vec_set_length_us(vu0_v4 *, vu0_v4 *, f32);
    extern void vec_scale_us(vu0_v4 *, vu0_v4 *, f32);
    extern u8 *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    vu0_v4 delta;
    s32 i, j, k;
    struct OpenRiftsRepelRecord *vars;
    struct OpenRiftsRepelRecord *other;
    u8 *effect;
    f32 dist_sq, scale;
    for(i=0;i<6;i++) {
        if(!open_rifts_us[i]) continue;
        for(j=0;j<6;j++) {
            if(i==j || !open_rifts_us[j]) continue;
            dist_sq=vec_distance_squared((u8 *)open_rifts_us[i]+0x10,(u8 *)open_rifts_us[j]+0x10);
            if(dist_sq>0.01f && dist_sq<50.0f) {
                vec_sub_ab(&delta, (u8 *)open_rifts_us[i]+0x10, (u8 *)open_rifts_us[j]+0x10);
                vec_set_length_us(&delta,&delta,0.2f);
                scale=1.0f/dist_sq;
                if(scale>0.75f) scale=0.75f;
                vec_scale_us(&delta,&delta,scale);
                vec_add_ba((u8 *)open_rifts_us[j]+0x10, (u8 *)open_rifts_us[j]+0x10, &delta);
            }
            if(dist_sq<0.01f) {
                struct Moby *mine=(struct Moby *)open_rifts_us[i];
                struct Moby *theirs=(struct Moby *)open_rifts_us[j];
                other=theirs->pvar;
                vars=mine->pvar;
                if(other->unk_54) continue;
                for(k=0;k<3;k++) {
                    effect=particle_spawn_sprite_us((u8 *)open_rifts_us[i]+0x10,zero_vector_us_l01,20,0xFF1020,5,0,127,1050000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=particle_type_textures_us.color[0];
                }
                for(k=0;k<2;k++) {
                    effect=particle_spawn_sprite_us((u8 *)open_rifts_us[i]+0x10,zero_vector_us_l01,20,0x7F7F7F,5,0,127,840000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=particle_type_textures_us.color[0];
                }
                vars->unk_68+=other->unk_68*0.5f;
                vars->unk_34=0;
                if(vars->unk_68>1.5f) vars->unk_68=1.5f;
                ((u8 *)open_rifts_us[j])[0x20]=4;
                open_rifts_us[j]=0;
            }
        }
    }
}
/* localdecomp:end func_L01_004C5480 */
