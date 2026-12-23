#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/system/widget3d_measure.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AA060.c's earlier functions */
extern u8 widget3d_aspect_correction_on;

/* localdecomp:start func_003AA380 */
typedef struct { s16 vertex_count; u8 pad2[6]; s16 animated; u8 padA[2]; f32 scale; void *vertices; u8 pad14[0x10]; s32 packed; } A_003AA380;
typedef struct { long point; u8 pad8[8]; } WidgetModelPointBoot;
typedef struct { f32 x,y,z,w; } V_003AA380;
extern f32 widget3d_aspect_scale_y_boot;
__asm__(".extern D_001D8060, 4");
__asm__(".extern D_001D8064, 1");
extern s32 screen_width, screen_height;
typedef struct { u8 pad[0xB0]; f32 x,y; } C_003AA380;
extern C_003AA380 render_view_state;
extern void zero_qwords(void *,s32);
extern void mat4_identity(f32 *);
extern void widget3d_pose_bones(A_003AA380 *,void *,f32);
extern void vec4_from_s16(void *,long);
extern void vec4_transform(void *,void *,void *);
extern void vec4_min(void *,void *,void *);
extern void vec4_max(void *,void *,void *);
/* Measures how large a widget model appears on screen: projects every vertex, posed at animation
   time `time` with scale (`scale_x`, `scale_y`), and returns the width and height of the
   bounding box. */
void widget3d_measure(A_003AA380 *model,f32 *out_width,f32 *out_height,f32 scale_x,f32 scale_y,f32 time) {
    f32 matrix[16];
    V_003AA380 minimum,maximum;
    union { long q; s32 xy[2]; V_003AA380 v; } temp;
    V_003AA380 point;
    WidgetModelPointBoot *vertex;
    s32 *packed;
    s32 i,j,bone;
    /* The EE scratchpad holds the animation matrices and identity matrix. */
    f32 (*scratch)[16];
    if(widget3d_aspect_correction_on) {
        scale_x *= model->scale*1.18f;
        scale_y *= (model->scale*1.126f)*widget3d_aspect_scale_y_boot;
    } else {
        scale_x *= model->scale;
        scale_y *= model->scale;
    }
    zero_qwords(matrix,0x40);
    scratch=(f32 (*)[16])0x70002000;
    matrix[0]=((f32)(screen_width>>1)/render_view_state.x)*scale_x;
    matrix[9]=-((f32)(screen_height>>1)/render_view_state.y)*scale_y;
    mat4_identity((f32 *)0x70001FC0);
    if(model->animated) widget3d_pose_bones(model,scratch,time);
    minimum.x=100000.0f;
    minimum.y=1000000.0f;
    maximum.x=-100000.0f;
    maximum.y=-1000000.0f;
    /* Vertices are stored either as full points with a bone index, or packed into one word each. */
    if(!model->packed) {
        vertex=model->vertices;
        for(i=0;i<model->vertex_count;i++) {
            vec4_from_s16(&temp,vertex->point);
            temp.v.w=1.0f;
            vec4_transform(&temp,&temp,scratch[*(s16 *)((u8 *)vertex+6)]);
            vertex++;
            vec4_transform(&temp,&temp,matrix);
            vec4_min(&minimum,&minimum,&temp);
            vec4_max(&maximum,&maximum,&temp);
        }
    } else {
        packed=model->vertices;
        for(j=0;j<model->vertex_count;j++) {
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
    *out_width=(maximum.x-minimum.x)*0.0625f;
    *out_height=(maximum.y-minimum.y)*0.0625f;
}
/* localdecomp:end func_003AA380 */

/* US draft of `widget3d_draw_scaled` (rac3-uya-decomp func_003AA588, commit 13cf5c5), names moved to PAL addresses
   where known. The called helper is `widget3d_draw` in PAL (func_003AA630 in the US build). */


/* localdecomp:start func_003AA6D8 */
typedef struct { u8 p0[0xC]; f32 scale; } O_A4DC8;
extern void mat4_identity();
extern void widget3d_draw(O_A4DC8 *, f32, f32, s32, f32, f32 *);
/* Draws a widget model at screen position (x, y) with the given scale and animation time;
   `color` is the tint, and nothing is drawn when its alpha byte is zero. */
void widget3d_draw_scaled(O_A4DC8 *model, s32 color, f32 x, f32 y, f32 scale_x, f32 scale_y, f32 time) {
    f32 m[16];
    if ((color >> 24) != 0) {
        mat4_identity(m);
        m[0] = scale_x * model->scale;
        m[10] = scale_y * model->scale;
        widget3d_draw(model, x, y, color, time, m);
    }
}
/* localdecomp:end func_003AA6D8 */

/* PAL front-end twin of func_003AA3C8 in src/frontbin/3A9FC8.c. */
/* localdecomp:start func_003AA780 */
#include "vu0.h"
typedef struct { unsigned long v; u16 h8; u16 hA; u16 hC; u16 hE; } WidgetTextureBoot;
typedef struct { s32 w0; s16 h4; s16 h6; s32 w8; u8 bC; u8 bD; s16 hE; } WidgetTextureUploadEntry;
typedef struct {
    s16 h0; s16 h2; u8 p4[2]; s16 h6; s16 h8; u8 pA[2]; f32 fC;
    void *p10; u8 *p14; WidgetTextureBoot *p18; u8 *p1C; u8 p20[4]; s32 w24; s32 w28;
} WidgetModelBoot;
typedef struct { u8 p0[0xB0]; f32 fB0; f32 fB4; } S_003AA780;
typedef struct { u8 p0[0xAD]; u8 bAD; } G_003AA780;
__asm__(".extern D_001D8064, 1");
__asm__(".extern D_001D8060, 4");
__asm__(".extern D_001D8070, 4");
__asm__(".extern D_001D8020, 8");
__asm__(".extern D_001DA050_g, 4");
extern u8 widget3d_aspect_correction_on;
extern f32 widget3d_aspect_scale_y_boot;
extern f32 widget3d_projection_matrix_boot;
extern long widget3d_quad_gif_tag_boot;
extern int packet_write_ptr[];
extern u8 *packet_write_ptr_003AA780;
extern u32 *packet_write_ptr_g;
extern WidgetTextureUploadEntry texture_upload_queue[];
extern s32 vram_alloc_ptr;
extern s32 texture_upload_count;
extern s32 screen_width;
extern s32 screen_height;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern S_003AA780 render_view_state_003AA780;
extern G_003AA780 display_is_50hz;
extern void gif_reference_prepared_packet(void);
extern void mat4_identity();
extern void mat4_multiply();
extern void vec_scale(f32 *, f32 *, f32);
extern void widget3d_pose_bones_003AA780(WidgetModelBoot *, void *, f32);
extern void native_quads_transform_verts(void *, f32 *, s32, s32);
extern void native_quads_transform_packed_verts(void *, f32 *, s32, s32, s32);
/* Draws a widget model: registers its textures, builds the screen transform from matrix
   `transform` and position (`x`, `y`), poses it at animation time `time`, transforms the
   vertices into the scratchpad and emits one textured quad per face. Nothing is drawn when the
   alpha byte of `color` is zero. */
void widget3d_draw(O_A4DC8 *model, f32 x, f32 y, s32 color, f32 time, f32 *transform) {
    WidgetModelBoot *view = (WidgetModelBoot *)model;
    f32 screen_matrix[16];
    s32 i;
    s32 base;
    unsigned long tex;
    unsigned long prim_bits;
    u8 *q;
    WidgetTextureBoot *texture;
    if ((color >> 24) != 0) {
        for (i = 0; i < view->h6; i++) {
            s32 w, b0, b1, n, sz;
            unsigned long t;
            texture = &view->p18[i];
            base = vram_alloc_ptr;
            sz = 1 << ((s16)texture->hC + (s16)texture->hE);
            w = (s16)texture->hC - 6;
            if (w < 0) w = 0;
            w = 1 << w;
            b0 = base >> 8;
            base += 0x400;
            b1 = base >> 8;
            n = texture_upload_count;
            t = ((unsigned long)b1 | ((unsigned long)w << 14) | ((unsigned long)0x13 << 20) | (((long)texture->hC << 48) >> 22) |
                (((long)texture->hE << 48) >> 18) | ((unsigned long)1 << 34) | ((unsigned long)b0 << 37) | ((unsigned long)4 << 61));
            vram_alloc_ptr = base + sz;
            texture->v = t;
            if (n < 0x40) {
                texture_upload_queue[n].w0 = (s32)view->p1C + (texture->hA << 4);
                texture_upload_queue[n].h4 = 0;
                texture_upload_queue[n].h6 = b0;
                texture_upload_queue[n].w8 = (s32)view->p1C + (texture->h8 << 4);
                texture_upload_queue[n].bC = texture->hC;
                texture_upload_queue[n].bD = texture->hE;
                texture_upload_queue[n].hE = b1;
                texture_upload_count = n + 1;
            }
        }
        gif_reference_prepared_packet();
        if (widget3d_aspect_correction_on != 0) {
            f32 k = widget3d_aspect_scale_y_boot * 1.126f;
            transform[0] *= 1.18f;
            transform[10] *= k;
        }
        vec_scale(transform + 12, transform + 12, 166.666f);
        {
            f32 a, b;
            f32 *p = &widget3d_projection_matrix_boot;
            a = (f32)(screen_width >> 1) / render_view_state_003AA780.fB0;
            b = -((f32)(screen_height >> 1) / render_view_state_003AA780.fB4);
            widget3d_projection_matrix_boot = a;
            (&widget3d_projection_matrix_boot)[9] = b;
            if (display_is_50hz.bAD != 0) (&widget3d_projection_matrix_boot)[9] = b * 0.75000006f;
            mat4_multiply(screen_matrix, p, transform);
        }
        screen_matrix[12] += (f32)screen_offset_x + x * 16.0f;
        screen_matrix[13] += (f32)screen_offset_y + y * 16.0f;
        mat4_identity((void *)0x70001FC0);
        if (view->h8 != 0) widget3d_pose_bones_003AA780(view, (void *)0x70002000, time);
        if (view->w24 == 0) native_quads_transform_verts(view->p10, screen_matrix, view->h0, color);
        else native_quads_transform_packed_verts(view->p10, screen_matrix, view->h0, view->w28, color);
        tex = 0x80000004CC007FFBUL;
        texture = (WidgetTextureBoot *)0x70000000;
        if (view->h6 != 0) { q = view->p14; prim_bits = 0x5C; }
        else { q = view->p14 + 4; prim_bits = 0x4C; }
        for (base = 0; base < view->h2; base++, q += 4) {
            unsigned long *d, *v;
            /* An entry whose upper three bytes are all ones only selects the texture for the
               quads that follow. */
            if (view->h6 != 0 && (*(s32 *)q >> 8) == -1) {
                if (q[0] < view->h6) tex = view->p18[q[0]].v;
                else tex = 0x80000004CC007FFBUL;
                base--;
                continue;
            }
            packet_write_ptr_g[0] = 0x10000008;
            ((u32 *)packet_write_ptr_003AA780)[1] = 0;
            ((u32 *)packet_write_ptr_003AA780)[2] = 0;
            ((u32 *)packet_write_ptr_003AA780)[3] = 0x50000008;
            packet_write_ptr_003AA780 += 0x10;
            *(vu0_q *)packet_write_ptr_003AA780 = *(vu0_q *)&widget3d_quad_gif_tag_boot;
            packet_write_ptr_003AA780 += 0x10;
            d = (unsigned long *)packet_write_ptr_003AA780;
            d[0] = tex;
            d[1] = prim_bits;
            v = (unsigned long *)((u8 *)texture + q[0] * 32);
            d[2] = *v++; d[3] = v[0]; d[4] = v[1];
            v = (unsigned long *)((u8 *)texture + q[1] * 32);
            d[5] = *v++; d[6] = v[0]; d[7] = v[1];
            v = (unsigned long *)((u8 *)texture + q[3] * 32);
            d[8] = *v++; d[9] = v[0]; d[10] = v[1];
            v = (unsigned long *)((u8 *)texture + q[2] * 32);
            d[11] = *v++; d[12] = v[0]; d[13] = v[1];
            packet_write_ptr_003AA780 += 0x70;
        }
    }
}
/* localdecomp:end func_003AA780 */
