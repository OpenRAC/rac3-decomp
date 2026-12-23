#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
/* localdecomp:start func_L01_00310DB8 */
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } RibbonVector;
typedef struct {
    RibbonVector pos[4];
    u32 color[4];
    f32 uv[4][2];
    u8 tail[0x20];
} RibbonPoly;
extern vu0_v4 camera_position;
/* Draws a ribbon trail from `start` through `count` points as two layers, a narrow one and one
   twice as wide, each segment turned to face the camera and narrowing by 0.7 per segment.
   `phase` and `step` set the texture coordinate along its length, and the texture is randomly
   flipped across it. */
void fx_ribbon_trail_draw(RibbonVector *start,RibbonVector *points,u32 color,s32 count,f32 phase,f32 width,f32 step)
{
    extern void fx_quad_setup(void *,s32,s32,s32);
    extern s32 func_0013D3E0(void);
    extern void vec_set_length(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern void vec_scale(f32 *,f32 *,f32);
    extern void vec4_transform(void *,void *,void *);
    extern void fx_quad_draw(void *,s32,s32);
    RibbonVector origin;
    RibbonPoly outer,inner;
    RibbonVector matrix[4];
    RibbonVector offset,offset2;
    s32 i,next;
    s32 bytes;
    f32 u,v,u2,v2;
    origin.q=start->q;
    start=&origin;
    fx_quad_setup(&outer,43,1,128);
    fx_quad_setup(&inner,43,1,128);
    offset2.q=offset.q=0;
    width*=0.25f;
    outer.color[0]=outer.color[1]=color;
    inner.color[0]=inner.color[1]=color;
    outer.color[2]=outer.color[3]=color;
    inner.color[2]=inner.color[3]=color;
    offset.f[3]=1.0f;
    offset2.f[3]=1.0f;
    offset.f[2]=width;
    offset2.f[2]=width+width;
    if ((func_0013D3E0()&1)==0) {
        outer.uv[0][0]=phase+0.0f;
        outer.uv[0][1]=0.0f;
        outer.uv[1][0]=phase+0.0f;
        outer.uv[1][1]=1.0f;
        outer.uv[2][0]=step+phase;
        outer.uv[2][1]=0.0f;
        outer.uv[3][0]=step+phase;
        outer.uv[3][1]=1.0f;
        inner.uv[0][0]=phase+0.0f;
        inner.uv[0][1]=0.0f;
        inner.uv[1][0]=phase+0.0f;
        inner.uv[1][1]=1.0f;
        inner.uv[2][0]=step+phase;
        inner.uv[2][1]=0.0f;
        inner.uv[3][0]=step+phase;
        inner.uv[3][1]=1.0f;
    } else {
        outer.uv[0][0]=phase+0.0f;
        outer.uv[0][1]=1.0f;
        outer.uv[1][0]=phase+0.0f;
        outer.uv[1][1]=0.0f;
        outer.uv[2][0]=step+phase;
        outer.uv[2][1]=1.0f;
        outer.uv[3][0]=step+phase;
        outer.uv[3][1]=0.0f;
        inner.uv[0][0]=phase+0.0f;
        inner.uv[0][1]=1.0f;
        inner.uv[1][0]=phase+0.0f;
        inner.uv[1][1]=0.0f;
        inner.uv[2][0]=step+phase;
        inner.uv[2][1]=1.0f;
        inner.uv[3][0]=step+phase;
        inner.uv[3][1]=0.0f;
    }
    vec_sub_ba(&matrix[0],points,start);
    vec_set_length(&matrix[0],&matrix[0],1.0f);
    vec_sub_ba(&matrix[1],&camera_position,start);
    vec3_cross(&matrix[2],&matrix[1],&matrix[0]);
    i=0;
    bytes=count<<4;
    vec_set_length(&matrix[2],&matrix[2],1.0f);
    vec3_cross(&matrix[1],&matrix[0],&matrix[2]);
    matrix[3].q=start->q;
    outer.pos[0].q=offset.q;
    inner.pos[0].q=offset2.q;
    vec_scale(outer.pos[1].f,outer.pos[0].f,-1.0f);
    vec_scale(inner.pos[1].f,inner.pos[0].f,-1.0f);
    vec4_transform(&outer.pos[0],&outer.pos[0],matrix);
    vec4_transform(&outer.pos[1],&outer.pos[1],matrix);
    vec4_transform(&inner.pos[0],&inner.pos[0],matrix);
    vec4_transform(&inner.pos[1],&inner.pos[1],matrix);
    while (i<count-1) {
        next=i+1;
        vec_sub_ab(&matrix[0],points+i+1,points+i);
        vec_set_length(&matrix[0],&matrix[0],1.0f);
        vec_sub_ab(&matrix[1],&camera_position,points+i);
        vec3_cross(&matrix[2],&matrix[1],&matrix[0]);
        vec_set_length(&matrix[2],&matrix[2],1.0f);
        vec3_cross(&matrix[1],&matrix[0],&matrix[2]);
        offset.f[2]*=0.7f;
        matrix[3].q=points[i].q;
        offset2.f[2]=offset.f[2]+offset.f[2];
        outer.pos[2].q=offset.q;
        inner.pos[2].q=offset2.q;
        vec_scale(outer.pos[3].f,outer.pos[2].f,-1.0f);
        vec_scale(inner.pos[3].f,inner.pos[2].f,-1.0f);
        vec4_transform(&outer.pos[2],&outer.pos[2],matrix);
        vec4_transform(&outer.pos[3],&outer.pos[3],matrix);
        vec4_transform(&inner.pos[2],&inner.pos[2],matrix);
        vec4_transform(&inner.pos[3],&inner.pos[3],matrix);
        u=step*(f32)next; v=u+step;
        if (u>=1.0f) {u-=1.0f;v-=1.0f;}
                outer.uv[0][0]=u+phase;outer.uv[1][0]=u+phase;
        outer.uv[2][0]=v+phase;outer.uv[3][0]=v+phase;
        inner.uv[0][0]=u+phase;inner.uv[1][0]=u+phase;
        inner.uv[2][0]=v+phase;inner.uv[3][0]=v+phase;
        fx_quad_draw(&outer,0,0);
        fx_quad_draw(&inner,0,0);
        if (i!=0) {
            outer.color[0]=outer.color[1]=color|0x7F000000;
            inner.color[0]=inner.color[1]=color|0x3F000000;
        }
        i=next;
        outer.pos[0].q=outer.pos[2].q;
        outer.pos[1].q=outer.pos[3].q;
        inner.pos[0].q=inner.pos[2].q;
        inner.pos[1].q=inner.pos[3].q;
        outer.color[2]=outer.color[3]=color|0x7F000000;
        inner.color[2]=inner.color[3]=color|0x3F000000;
    }
    matrix[3].q=((RibbonVector *)(bytes+(s32)points))[-1].q;
    offset.f[2]*=0.7f;
    offset2.f[2]=offset.f[2]+offset.f[2];
    inner.pos[2].q=offset2.q;
    outer.pos[2].q=offset.q;
    vec_scale(outer.pos[3].f,outer.pos[2].f,-1.0f);
    vec_scale(inner.pos[3].f,inner.pos[2].f,-1.0f);
    vec4_transform(&outer.pos[2],&outer.pos[2],matrix);
    vec4_transform(&outer.pos[3],&outer.pos[3],matrix);
    vec4_transform(&inner.pos[2],&inner.pos[2],matrix);
    vec4_transform(&inner.pos[3],&inner.pos[3],matrix);
    u2=step*(f32)(i+1);v2=u2+step;
    outer.color[2]=outer.color[3]=color;
    inner.color[2]=inner.color[3]=color;
    if (u2>=1.0f) {u2-=1.0f;v2-=1.0f;}
    outer.uv[0][0]=u2+phase;outer.uv[1][0]=u2+phase;
    outer.uv[2][0]=v2+phase;outer.uv[3][0]=v2+phase;
    inner.uv[0][0]=u2+phase;inner.uv[1][0]=u2+phase;
    inner.uv[2][0]=v2+phase;inner.uv[3][0]=v2+phase;
    fx_quad_draw(&outer,0,0);
    fx_quad_draw(&inner,0,0);
}
/* localdecomp:end func_L01_00310DB8 */
