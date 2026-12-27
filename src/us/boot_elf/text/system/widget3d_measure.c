#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/vector.h"
#include "structs/globals_render.h"
#include "structs/system_types.h"

/* NTSC-U version of `widget3d_measure`: (boot_elf). */
extern u8 widget3d_aspect_correction_on_us;

/* localdecomp:start func_U_003AA238 */
typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ u8 pad2[6];
    /* 0x08 */ s16 animated;
    /* 0x0A */ u8 padA[2];
    /* 0x0C */ f32 scale;
    /* 0x10 */ void *vertices;
    /* 0x14 */ u8 pad14[0x10];
    /* 0x24 */ s32 packed;
} WidgetModelMeasureUs;
__asm__(".extern D_U_001D8060, 1");
extern s32 screen_width_us, screen_height_us;
extern struct RenderViewState render_view_state_us;
extern void zero_qwords(void *,s32);
extern void mat4_identity(f32 *);
extern void widget3d_pose_bones(WidgetModelMeasureUs *,void *,f32);
extern void vec4_from_s16(void *,long);
extern void vec4_transform(void *,void *,void *);
extern void vec4_min(void *,void *,void *);
extern void vec4_max(void *,void *,void *);


/* Measures how large a widget model appears on screen: projects every vertex, posed at animation
   time `time` with scale (`scale_x`, `scale_y`), and returns the width and height of the bounding
   box. */
void widget3d_measure_us(WidgetModelMeasureUs *a,f32 *outx,f32 *outy,f32 x,f32 y,f32 time) {
    f32 matrix[16];
    Vec4f minimum,maximum;
    union { long q; s32 xy[2]; Vec4f v; } temp;
    Vec4f point;
    WidgetModelPointBoot *v;
    s32 *packed;
    s32 i,j,bone;
    /* The EE scratchpad holds the animation matrices and identity matrix. */
    f32 (*scratch)[16];
    if(widget3d_aspect_correction_on_us) {
        x *= a->scale*1.18f;
        y *= a->scale*1.126f;
    } else {
        x *= a->scale;
        y *= a->scale;
    }
    zero_qwords(matrix,0x40);
    scratch=(f32 (*)[16])0x70002000;
    matrix[0]=((f32)(screen_width_us>>1)/render_view_state_us.fov)*x;
    matrix[9]=-((f32)(screen_height_us>>1)/render_view_state_us.unk_B4)*y;
    mat4_identity((f32 *)0x70001FC0);
    if(a->animated) widget3d_pose_bones(a,scratch,time);
    minimum.x=100000.0f;
    minimum.y=1000000.0f;
    maximum.x=-100000.0f;
    maximum.y=-1000000.0f;
    if(!a->packed) {
        v=a->vertices;
        for(i=0;i<a->count;i++) {
            vec4_from_s16(&temp,v->point);
            temp.v.w=1.0f;
            vec4_transform(&temp,&temp,scratch[((Widget3dMeasureVertex *)v)->scratch_index]);
            v++;
            vec4_transform(&temp,&temp,matrix);
            vec4_min(&minimum,&minimum,&temp);
            vec4_max(&maximum,&maximum,&temp);
        }
    } else {
        packed=a->vertices;
        for(j=0;j<a->count;j++) {
            temp.xy[0]=(*packed<<18)>>16;
            temp.xy[1]=(*packed<<4)>>16;
            bone=*packed>>28;
            packed++;
            vec4_from_s16(&point,temp.q);
            point.w=1.0f;
            vec4_transform(&point,&point,scratch[bone]);
            vec4_transform(&point,&point,matrix);
            vec4_min(&minimum,&minimum,&point);
            vec4_max(&maximum,&maximum,&point);
        }
    }
    *outx=(maximum.x-minimum.x)*0.0625f;
    *outy=(maximum.y-minimum.y)*0.0625f;
}
/* localdecomp:end func_U_003AA238 */
