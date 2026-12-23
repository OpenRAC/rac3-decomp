#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004C9030 (src/levels/shared/L01_004C6618.c). */
#include "common.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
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

/* localdecomp:start func_L01_004C5480 */
#include "vu0.h"
extern s32 open_rifts_us[] __attribute__((section(".sdata")));  /* six moby slots */
extern u8 zero_vector_us_l01[8];
typedef struct { u8 pad[0x164]; u8 *color; } Info_004C9030;  /* not .sdata: retail keeps its address in a register */
extern Info_004C9030 particle_type_textures_us;
/* Keeps the six mobys of `open_rifts_us` apart: one within 50 (squared dist_sq, dist2) is pushed
   away by a fifth of the gap, scaled by 1/d up to 0.75; one closer than 0.01 merges into the
   other (two bursts of sparks, half its +0x68 added up to 1.5) and its moby gets state 4. */
void open_rifts_repel_merge_us(void) {
    extern f32 vec_distance_squared(void *, void *);
    extern void func_00388830(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void func_003886E8(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    Vec4_004C4AD8 delta;
    s32 i, j, k;
    u8 *vars, *other, *effect;
    f32 dist_sq, scale;
    for(i=0;i<6;i++) {
        if(!open_rifts_us[i]) continue;
        for(j=0;j<6;j++) {
            if(i==j || !open_rifts_us[j]) continue;
            dist_sq=vec_distance_squared((u8 *)open_rifts_us[i]+0x10,(u8 *)open_rifts_us[j]+0x10);
            if(dist_sq>0.01f && dist_sq<50.0f) {
                vec_sub_ab(&delta, (u8 *)open_rifts_us[i]+0x10, (u8 *)open_rifts_us[j]+0x10);
                func_00388830(&delta,&delta,0.2f);
                scale=1.0f/dist_sq;
                if(scale>0.75f) scale=0.75f;
                func_003886E8(&delta,&delta,scale);
                vec_add_ba((u8 *)open_rifts_us[j]+0x10, (u8 *)open_rifts_us[j]+0x10, &delta);
            }
            if(dist_sq<0.01f) {
                u8 *mine=(u8 *)open_rifts_us[i];
                u8 *theirs=(u8 *)open_rifts_us[j];
                other=*(u8 **)(theirs+0x68);
                vars=*(u8 **)(mine+0x68);
                if(*(s32 *)(other+0x54)) continue;
                for(k=0;k<3;k++) {
                    effect=particle_spawn_sprite((u8 *)open_rifts_us[i]+0x10,zero_vector_us_l01,20,0xFF1020,5,0,127,1050000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=particle_type_textures_us.color[0];
                }
                for(k=0;k<2;k++) {
                    effect=particle_spawn_sprite((u8 *)open_rifts_us[i]+0x10,zero_vector_us_l01,20,0x7F7F7F,5,0,127,840000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=particle_type_textures_us.color[0];
                }
                *(f32 *)(vars+0x68)+=*(f32 *)(other+0x68)*0.5f;
                *(s32 *)(vars+0x34)=0;
                if(*(f32 *)(vars+0x68)>1.5f) *(f32 *)(vars+0x68)=1.5f;
                ((u8 *)open_rifts_us[j])[0x20]=4;
                open_rifts_us[j]=0;
            }
        }
    }
}
/* localdecomp:end func_L01_004C5480 */
