#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/draw_native_quads.h"
#include "structs/shared_render_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_render.h"
#include "structs/system_types.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_006005E8 */
#include "vu0.h"
__asm__(".extern D_L39_002450C4, 1");
__asm__(".extern D_L39_002450C0, 4");
__asm__(".extern D_L39_002450D0, 4");
__asm__(".extern D_L39_00245080, 8");
__asm__(".extern D_L39_0024CAD0_g, 4");
extern u8 D_L39_002450C4;
extern f32 D_L39_002450C0;
extern f32 widget3d_projection_mp;
extern long widget3d_gif_tag_mp;
extern u8 *draw_chain_next_mp_006005E8;
extern u32 *draw_chain_next_mp_g;
extern struct TextureUploadQueue texture_upload_queue_mp[];
extern s32 vram_alloc_next_mp;
extern s32 texture_upload_count_mp;
extern s32 screen_width_l39;
extern s32 screen_height_l39;
extern s32 screen_left_fixed;
extern s32 screen_top_fixed;
extern struct MpViewContext mp_view_context;
extern struct VideoPalFlagMp video_pal_flag_mp;
extern void gif_reference_prepared_packet(void);
extern void mat4_identity();
extern void mat4_multiply();
extern void vec_scale(f32 *, f32 *, f32);
extern void widget3d_pose_bones(Widget3dModelDraw *, void *, f32);
extern void native_quads_transform_verts(void *, f32 *, s32, s32);
extern void native_quads_transform_packed_verts(void *, f32 *, s32, s32, s32);
/* Draws a widget model at screen position (x, y): reserves VRAM and queues its textures,
   transforms the vertices with the matrix m and appends one quad packet per face. Nothing is
   drawn when the top byte of flag (the color's alpha) is zero; z is the animation time. */
void draw_native_quads(WidgetModelHeaderUs *model, f32 x, f32 y, s32 color, f32 anim_time, struct ClassL39_005fde40Matrix *matrix) {
    Widget3dModelDraw *o = (Widget3dModelDraw *)model;
    f32 transform[16];
    s32 i;
    s32 base;
    unsigned long tex0;
    unsigned long prim_value;
    u8 *q;
    Widget3dTexture *e;
    if ((color >> 24) != 0) {
        for (i = 0; i < o->unk_06; i++) {
            s32 w, b0, b1, n, sz;
            unsigned long t;
            e = &o->unk_18[i];
            base = vram_alloc_next_mp;
            sz = 1 << ((s16)e->width + (s16)e->height);
            w = (s16)e->width - 6;
            if (w < 0) w = 0;
            w = 1 << w;
            b0 = base >> 8;
            base += 0x400;
            b1 = base >> 8;
            n = texture_upload_count_mp;
            t = ((unsigned long)b1 | ((unsigned long)w << 14) | ((unsigned long)0x13 << 20) | (((long)e->width << 48) >> 22) |
                (((long)e->height << 48) >> 18) | ((unsigned long)1 << 34) | ((unsigned long)b0 << 37) | ((unsigned long)4 << 61));
            vram_alloc_next_mp = base + sz;
            e->tex = t;
            if (n < 0x40) {
                *(u32 *)&texture_upload_queue_mp[n].data = (s32)o->unk_1C + (e->unk_0A << 4);
                texture_upload_queue_mp[n].zero = 0;
                texture_upload_queue_mp[n].clut_address = b0;
                texture_upload_queue_mp[n].clut = (s32)o->unk_1C + (e->unk_08 << 4);
                texture_upload_queue_mp[n].width = e->width;
                texture_upload_queue_mp[n].height = e->height;
                texture_upload_queue_mp[n].address = b1;
                texture_upload_count_mp = n + 1;
            }
        }
        gif_reference_prepared_packet();
        if (D_L39_002450C4 != 0) {
            f32 k = D_L39_002450C0 * 1.126f;
            matrix->unk_00 *= 1.18f;
            matrix->unk_28 *= k;
        }
        vec_scale(&matrix->unk_30.x, &matrix->unk_30.x, 166.666f);
        {
            f32 a, b;
            f32 *p = &widget3d_projection_mp;
            a = (f32)(screen_width_l39 >> 1) / mp_view_context.unk_B0;
            b = -((f32)(screen_height_l39 >> 1) / mp_view_context.unk_B4);
            widget3d_projection_mp = a;
            (&widget3d_projection_mp)[9] = b;
            if (video_pal_flag_mp.unk_AD != 0) (&widget3d_projection_mp)[9] = b * 0.75000006f;
            mat4_multiply(transform, p, matrix);
        }
        transform[12] += (f32)screen_left_fixed + x * 16.0f;
        transform[13] += (f32)screen_top_fixed + y * 16.0f;
        mat4_identity((void *)0x70001FC0);
        if (o->unk_08 != 0) widget3d_pose_bones(o, (void *)0x70002000, anim_time);
        if (o->unk_24 == 0) native_quads_transform_verts(o->unk_10, transform, o->unk_00, color);
        else native_quads_transform_packed_verts(o->unk_10, transform, o->unk_00, o->unk_28, color);
        tex0 = 0x80000004CC007FFBUL;
        e = (Widget3dTexture *)0x70000000;
        if (o->unk_06 != 0) { q = o->unk_14; prim_value = 0x5C; }
        else { q = o->unk_14 + 4; prim_value = 0x4C; }
        for (base = 0; base < o->unk_02; base++, q += 4) {
            unsigned long *d, *v;
            if (o->unk_06 != 0 && (*(s32 *)q >> 8) == -1) {
                if (q[0] < o->unk_06) tex0 = o->unk_18[q[0]].tex;
                else tex0 = 0x80000004CC007FFBUL;
                base--;
                continue;
            }
            draw_chain_next_mp_g[0] = 0x10000008;
            ((u32 *)draw_chain_next_mp_006005E8)[1] = 0;
            ((u32 *)draw_chain_next_mp_006005E8)[2] = 0;
            ((u32 *)draw_chain_next_mp_006005E8)[3] = 0x50000008;
            draw_chain_next_mp_006005E8 += 0x10;
            *(vu0_q *)draw_chain_next_mp_006005E8 = *(vu0_q *)&widget3d_gif_tag_mp;
            draw_chain_next_mp_006005E8 += 0x10;
            d = (unsigned long *)draw_chain_next_mp_006005E8;
            d[0] = tex0;
            d[1] = prim_value;
            v = (unsigned long *)((u8 *)e + q[0] * 32);
            d[2] = *v++; d[3] = v[0]; d[4] = v[1];
            v = (unsigned long *)((u8 *)e + q[1] * 32);
            d[5] = *v++; d[6] = v[0]; d[7] = v[1];
            v = (unsigned long *)((u8 *)e + q[3] * 32);
            d[8] = *v++; d[9] = v[0]; d[10] = v[1];
            v = (unsigned long *)((u8 *)e + q[2] * 32);
            d[11] = *v++; d[12] = v[0]; d[13] = v[1];
            draw_chain_next_mp_006005E8 += 0x70;
        }
    }
}
/* localdecomp:end func_L39_006005E8 */
