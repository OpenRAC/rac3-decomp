#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/system_types.h"

/* NTSC-U version of `widget3d_draw` in src/frontbin/system/widget3d_measure.c: (frontbin). */
extern u8 widget3d_aspect_correction_on_us;
extern void mat4_multiply();
extern u32 *D_U_001DA0D0_g;
extern void gif_reference_prepared_packet(void);
extern s32 screen_width_us;
extern s32 screen_height_us;
extern void mat4_identity(void *);
__asm__(".extern D_U_001D8060, 1");
extern void mat4_identity();
extern void draw_native_quads_us(WidgetModelHeaderUs *, f32, f32, s32, f32, struct DrawNativeQuadsTransform *);

/* localdecomp:start func_U_003A4E70 */
#include "vu0.h"
__asm__(".extern D_U_001D8060, 1");
__asm__(".extern D_U_001D8070, 4");
__asm__(".extern D_U_001D8020, 8");
__asm__(".extern D_U_001DA0D0_g, 4");
extern f32 widget3d_projection_matrix_us;
extern long native_quad_gif_tag_us;
extern u8 *D_U_001DA0D0_003A4E70;
extern struct TextureUploadQueue texture_upload_queue_us[];
extern s32 vram_alloc_ptr_us;
extern s32 texture_upload_count_us;
extern s32 screen_offset_x_us;
extern s32 screen_offset_y_us;
extern WidgetCameraExtents D_U_00225980_003A4E70;
extern u8 widget3d_wide_correction_on;
__asm__(".extern widget3d_wide_correction_on, 1");
extern struct D00143950B D_00143950_b_003AA3C8;
extern void func_U_003886E8_003A4E70(f32 *, f32 *, f32);
extern void func_U_003A4860_003A4E70(Widget3dModelDraw *, void *, f32);
extern void func_U_0039B4E8_003A4E70(void *, f32 *, s32, s32);
extern void func_U_0039B628_003A4E70(void *, f32 *, s32, s32, s32);
/* Draws a widget model at screen position (x, y): reserves VRAM and queues its textures,
   transforms the vertices with the matrix m and appends one quad packet per face. */
void draw_native_quads_us(WidgetModelHeaderUs *oa, f32 x, f32 y, s32 flag, f32 z, struct DrawNativeQuadsTransform *m) {
    Widget3dModelDraw *o = (Widget3dModelDraw *)oa;
    f32 s[16];
    s32 i;
    s32 base;
    unsigned long tex;
    unsigned long prim;
    u8 *q;
    Widget3dTexture *e;
    if ((flag >> 24) != 0) {
        for (i = 0; i < o->unk_06; i++) {
            s32 w, b0, b1, n, sz;
            unsigned long t;
            e = &o->unk_18[i];
            base = vram_alloc_ptr_us;
            sz = 1 << ((s16)e->width + (s16)e->height);
            w = (s16)e->width - 6;
            if (w < 0) w = 0;
            w = 1 << w;
            b0 = base >> 8;
            base += 0x400;
            b1 = base >> 8;
            n = texture_upload_count_us;
            t = ((unsigned long)b1 | ((unsigned long)w << 14) | ((unsigned long)0x13 << 20) | (((long)e->width << 48) >> 22) |
                (((long)e->height << 48) >> 18) | ((unsigned long)1 << 34) | ((unsigned long)b0 << 37) | ((unsigned long)4 << 61));
            vram_alloc_ptr_us = base + sz;
            e->tex = t;
            if (n < 0x40) {
                texture_upload_queue_us[n].data = (s32)o->unk_1C + (e->unk_0A << 4);
                texture_upload_queue_us[n].zero = 0;
                texture_upload_queue_us[n].clut_address = b0;
                texture_upload_queue_us[n].clut = (s32)o->unk_1C + (e->unk_08 << 4);
                texture_upload_queue_us[n].width = e->width;
                texture_upload_queue_us[n].height = e->height;
                texture_upload_queue_us[n].address = b1;
                texture_upload_count_us = n + 1;
            }
        }
        gif_reference_prepared_packet();
        if (widget3d_aspect_correction_on_us != 0) {
            m->unk_00 *= 1.18f;
            m->unk_28 *= 1.126f;
        }
        func_U_003886E8_003A4E70(&m->unk_30.x, &m->unk_30.x, 166.666f);
        {
            f32 a, b;
            f32 *p = &widget3d_projection_matrix_us;
            a = (f32)(screen_width_us >> 1) / D_U_00225980_003A4E70.unk_B0;
            b = -((f32)(screen_height_us >> 1) / D_U_00225980_003A4E70.unk_B4);
            widget3d_projection_matrix_us = a;
            (&widget3d_projection_matrix_us)[9] = b;
#ifdef VERSION_ASIA
            if (widget3d_wide_correction_on != 0 && D_00143950_b_003AA3C8.unk_AD != 0) (&widget3d_projection_matrix_us)[9] = b * 0.75000006f;
#else
            if (D_00143950_b_003AA3C8.unk_AD != 0) (&widget3d_projection_matrix_us)[9] = b * 0.75000006f;
#endif
            mat4_multiply(s, p, m);
        }
        s[12] += (f32)screen_offset_x_us + x * 16.0f;
        s[13] += (f32)screen_offset_y_us + y * 16.0f;
        mat4_identity((void *)0x70001FC0);
        if (o->unk_08 != 0) func_U_003A4860_003A4E70(o, (void *)0x70002000, z);
        if (o->unk_24 == 0) func_U_0039B4E8_003A4E70(o->unk_10, s, o->unk_00, flag);
        else func_U_0039B628_003A4E70(o->unk_10, s, o->unk_00, o->unk_28, flag);
        tex = 0x80000004CC007FFBUL;
        e = (Widget3dTexture *)0x70000000;
        if (o->unk_06 != 0) { q = o->unk_14; prim = 0x5C; }
        else { q = o->unk_14 + 4; prim = 0x4C; }
        for (base = 0; base < o->unk_02; base++, q += 4) {
            unsigned long *d, *v;
            if (o->unk_06 != 0 && (*(s32 *)q >> 8) == -1) {
                if (q[0] < o->unk_06) tex = o->unk_18[q[0]].tex;
                else tex = 0x80000004CC007FFBUL;
                base--;
                continue;
            }
            D_U_001DA0D0_g[0] = 0x10000008;
            ((u32 *)D_U_001DA0D0_003A4E70)[1] = 0;
            ((u32 *)D_U_001DA0D0_003A4E70)[2] = 0;
            ((u32 *)D_U_001DA0D0_003A4E70)[3] = 0x50000008;
            D_U_001DA0D0_003A4E70 += 0x10;
            *(vu0_q *)D_U_001DA0D0_003A4E70 = *(vu0_q *)&native_quad_gif_tag_us;
            D_U_001DA0D0_003A4E70 += 0x10;
            d = (unsigned long *)D_U_001DA0D0_003A4E70;
            d[0] = tex;
            d[1] = prim;
            v = (unsigned long *)((u8 *)e + q[0] * 32);
            d[2] = *v++; d[3] = v[0]; d[4] = v[1];
            v = (unsigned long *)((u8 *)e + q[1] * 32);
            d[5] = *v++; d[6] = v[0]; d[7] = v[1];
            v = (unsigned long *)((u8 *)e + q[3] * 32);
            d[8] = *v++; d[9] = v[0]; d[10] = v[1];
            v = (unsigned long *)((u8 *)e + q[2] * 32);
            d[11] = *v++; d[12] = v[0]; d[13] = v[1];
            D_U_001DA0D0_003A4E70 += 0x70;
        }
    }
}
/* localdecomp:end func_U_003A4E70 */
