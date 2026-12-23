#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/widget3d_measure.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3A9CA8.c's earlier functions */
extern u8 front_widget3d_aspect_correction_on;
extern void mat4_multiply();
extern int front_dma_cursor[];
extern u32 *front_dma_cursor_g;
extern void gif_reference_prepared_packet(void);

/* localdecomp:start func_003A9FC8 */
/* from the NTSC decomp's (OpenRAC games/rac3/ntsc) func_003A4A78 */
typedef struct { s16 n; u8 p2[4]; s16 bone; u8 p8[8]; } Widget3dVertex;
typedef struct { s16 vertex_count; u8 p2[6]; s16 h8; u8 pA[2]; f32 fC; void *e10; u8 p14[0x10]; s32 f24; } Widget3dModelMeasure;
typedef struct { u8 p0[0xB0]; f32 fB0; f32 fB4; } S_003A9FC8;
__asm__(".extern D_001D8064, 1");
__asm__(".extern D_001D8060, 4");
extern u8 front_widget3d_aspect_correction_on;
extern f32 front_widget3d_vertical_scale;
extern s32 front_screen_width;
extern s32 front_screen_height;
extern S_003A9FC8 front_render_view_003A9FC8;
extern void zero_qwords(void *, s32);
extern void mat4_identity(void *);
extern void widget3d_pose_bones(Widget3dModelMeasure *, void *, f32);
extern void vec4_from_s16(void *, long);
extern void vec4_transform(void *, void *, void *);
extern void vec4_min(void *, void *, void *);
extern void vec4_max(void *, void *, void *);

/* Measures how large a widget model appears on screen: projects every vertex, posed at animation
   time `time` with scale (`scale_x`, `scale_y`), and returns the width and height of the
   bounding box. */
void widget3d_measure(Widget3dModelMeasure *model, f32 *out_width, f32 *out_height, f32 scale_x, f32 scale_y, f32 time) {
    f32 projection[16];
    f32 box_min[4];
    f32 box_max[4];
    f32 vertex[4];
    f32 unpacked_vertex[4];
    u8 *bones;

    if (front_widget3d_aspect_correction_on != 0) {
        scale_x *= model->fC * 1.18f;
        scale_y *= model->fC * 1.126f * front_widget3d_vertical_scale;
    } else {
        scale_x *= model->fC;
        scale_y *= model->fC;
    }
    zero_qwords(projection, 0x40);
    bones = (u8 *)0x70002000;
    projection[0] = ((f32)(front_screen_width >> 1) / front_render_view_003A9FC8.fB0) * scale_x;
    projection[9] = -((f32)(front_screen_height >> 1) / front_render_view_003A9FC8.fB4) * scale_y;
    mat4_identity((void *)0x70001FC0);
    if (model->h8 != 0) {
        widget3d_pose_bones(model, (void *)0x70002000, time);
    }
    box_min[0] = 100000.0f;
    box_min[1] = 1000000.0f;
    box_max[0] = -100000.0f;
    box_max[1] = -1000000.0f;
    /* Vertices are stored either as full points with a bone index, or packed into one word each. */
    if (model->f24 == 0) {
        Widget3dVertex *p = model->e10;
        s32 i;
        for (i = 0; i < model->vertex_count; i++) {
            vec4_from_s16(vertex, *(long *)p);
            vertex[3] = 1.0f;
            vec4_transform(vertex, vertex, bones + p->bone * 64);
            vec4_transform(vertex, vertex, projection);
            vec4_min(box_min, box_min, vertex);
            vec4_max(box_max, box_max, vertex);
            p++;
        }
    } else {
        s32 *p = model->e10;
        s32 i;
        for (i = 0; i < model->vertex_count; i++) {
            s32 j;
            ((s32 *)vertex)[0] = (*p << 18) >> 16;
            ((s32 *)vertex)[1] = (*p << 4) >> 16;
            j = *p >> 28;
            vec4_from_s16(unpacked_vertex, *(long *)vertex);
            unpacked_vertex[3] = 1.0f;
            vec4_transform(unpacked_vertex, unpacked_vertex, bones + j * 64);
            vec4_transform(unpacked_vertex, unpacked_vertex, projection);
            vec4_min(box_min, box_min, unpacked_vertex);
            vec4_max(box_max, box_max, unpacked_vertex);
            p++;
        }
    }
    *out_width = (box_max[0] - box_min[0]) * 0.0625f;
    *out_height = (box_max[1] - box_min[1]) * 0.0625f;
}
/* localdecomp:end func_003A9FC8 */

/* PAL draft of `widget3d_draw_scaled` (rac3-uya-decomp func_003A4DC8, commit 13cf5c5), names moved to PAL addresses
   where known. The US callee func_003A4E70 is `widget3d_draw` in PAL. */


/* localdecomp:start func_003AA320 */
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
/* localdecomp:end func_003AA320 */

/* localdecomp:start func_003AA3C8 */
#include "vu0.h"
typedef struct { unsigned long v; u16 h8; u16 hA; u16 hC; u16 hE; } Widget3dTexture;
typedef struct { s32 w0; s16 h4; s16 h6; s32 w8; u8 bC; u8 bD; s16 hE; } FrontTextureUpload;
typedef struct {
    s16 h0; s16 h2; u8 p4[2]; s16 h6; s16 h8; u8 pA[2]; f32 fC;
    void *p10; u8 *p14; Widget3dTexture *p18; u8 *p1C; u8 p20[4]; s32 w24; s32 w28;
} Widget3dModelDraw;
typedef struct { u8 p0[0xB0]; f32 fB0; f32 fB4; } S_003AA3C8;
typedef struct { u8 p0[0xAD]; u8 bAD; } G_003AA3C8;
__asm__(".extern D_001D8064, 1");
__asm__(".extern D_001D8060, 4");
__asm__(".extern D_001D8070, 4");
__asm__(".extern D_001D8020, 8");
__asm__(".extern D_001DA050_g, 4");
extern u8 front_widget3d_aspect_correction_on;
extern f32 front_widget3d_vertical_scale;
extern f32 front_widget3d_projection_matrix;
extern long front_widget3d_quad_gif_tag;
extern int front_dma_cursor[];
extern u8 *front_dma_cursor_003AA3C8;
extern u32 *front_dma_cursor_g;
extern FrontTextureUpload texture_upload_queue[];
extern s32 front_vram_next_free;
extern s32 texture_upload_count;
extern s32 front_screen_width;
extern s32 front_screen_height;
extern s32 front_screen_offset_x;
extern s32 front_screen_offset_y;
extern S_003AA3C8 front_render_view_003AA3C8;
extern G_003AA3C8 game_settings;
extern void gif_reference_prepared_packet(void);
extern void mat4_identity();
extern void mat4_multiply();
extern void vec_scale(f32 *, f32 *, f32);
extern void widget3d_pose_bones_003AA3C8(Widget3dModelDraw *, void *, f32);
extern void native_quads_transform_verts(void *, f32 *, s32, s32);
extern void native_quads_transform_packed_verts(void *, f32 *, s32, s32, s32);
/* Draws a widget model: registers its textures, builds the screen transform from matrix
   `transform` and position (`x`, `y`), poses it at animation time `time`, transforms the
   vertices into the scratchpad and emits one textured quad per face. Nothing is drawn when the
   alpha byte of `color` is zero. */
void widget3d_draw(O_A4DC8 *model, f32 x, f32 y, s32 color, f32 time, f32 *transform) {
    Widget3dModelDraw *view = (Widget3dModelDraw *)model;
    f32 screen_matrix[16];
    s32 i;
    s32 base;
    unsigned long tex;
    unsigned long prim_bits;
    u8 *q;
    Widget3dTexture *texture;
    if ((color >> 24) != 0) {
        for (i = 0; i < view->h6; i++) {
            s32 w, b0, b1, n, sz;
            unsigned long t;
            texture = &view->p18[i];
            base = front_vram_next_free;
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
            front_vram_next_free = base + sz;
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
        if (front_widget3d_aspect_correction_on != 0) {
            f32 k = front_widget3d_vertical_scale * 1.126f;
            transform[0] *= 1.18f;
            transform[10] *= k;
        }
        vec_scale(transform + 12, transform + 12, 166.666f);
        {
            f32 a, b;
            f32 *p = &front_widget3d_projection_matrix;
            a = (f32)(front_screen_width >> 1) / front_render_view_003AA3C8.fB0;
            b = -((f32)(front_screen_height >> 1) / front_render_view_003AA3C8.fB4);
            front_widget3d_projection_matrix = a;
            (&front_widget3d_projection_matrix)[9] = b;
            if (game_settings.bAD != 0) (&front_widget3d_projection_matrix)[9] = b * 0.75000006f;
            mat4_multiply(screen_matrix, p, transform);
        }
        screen_matrix[12] += (f32)front_screen_offset_x + x * 16.0f;
        screen_matrix[13] += (f32)front_screen_offset_y + y * 16.0f;
        mat4_identity((void *)0x70001FC0);
        if (view->h8 != 0) widget3d_pose_bones_003AA3C8(view, (void *)0x70002000, time);
        if (view->w24 == 0) native_quads_transform_verts(view->p10, screen_matrix, view->h0, color);
        else native_quads_transform_packed_verts(view->p10, screen_matrix, view->h0, view->w28, color);
        tex = 0x80000004CC007FFBUL;
        texture = (Widget3dTexture *)0x70000000;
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
            front_dma_cursor_g[0] = 0x10000008;
            ((u32 *)front_dma_cursor_003AA3C8)[1] = 0;
            ((u32 *)front_dma_cursor_003AA3C8)[2] = 0;
            ((u32 *)front_dma_cursor_003AA3C8)[3] = 0x50000008;
            front_dma_cursor_003AA3C8 += 0x10;
            *(vu0_q *)front_dma_cursor_003AA3C8 = *(vu0_q *)&front_widget3d_quad_gif_tag;
            front_dma_cursor_003AA3C8 += 0x10;
            d = (unsigned long *)front_dma_cursor_003AA3C8;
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
            front_dma_cursor_003AA3C8 += 0x70;
        }
    }
}
/* localdecomp:end func_003AA3C8 */
