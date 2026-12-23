#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006005E8 (src/levels/shared/L39_006005E8.c): the 1.126 scale is applied in place */
typedef struct { u8 p0[0xC]; f32 fC; } WidgetModelHeaderUs;
/* localdecomp:start func_L39_005FDE40 */
#include "vu0.h"
typedef struct { unsigned long v; u16 h8; u16 hA; u16 hC; u16 hE; } Widget3dTexture;
typedef struct { s32 w0; s16 h4; s16 h6; s32 w8; u8 bC; u8 bD; s16 hE; } FrontTextureUpload;
typedef struct {
    s16 h0; s16 h2; u8 p4[2]; s16 h6; s16 h8; u8 pA[2]; f32 fC;
    void *p10; u8 *p14; Widget3dTexture *p18; u8 *p1C; u8 p20[4]; s32 w24; s32 w28;
} Widget3dModelDraw;
typedef struct { u8 p0[0xB0]; f32 fB0; f32 fB4; } WidgetCameraExtents;
typedef struct { u8 p0[0xAD]; u8 bAD; } ScreenAspectFlag;
__asm__(".extern D_L39_00245240, 1");
__asm__(".extern D_L39_002450C0_005FDE40, 4");
__asm__(".extern D_L39_00245250, 4");
__asm__(".extern D_L39_00245200, 8");
__asm__(".extern D_L39_0024CAD0_g, 4");
extern u8 D_L39_00245240;
extern f32 D_L39_002450C0_005FDE40;
extern f32 widget3d_projection_mp_us;
extern long widget3d_gif_tag_mp_us;
extern u8 *D_L39_0024CAD0_006005E8;
extern u32 *D_L39_0024CAD0_g;
extern FrontTextureUpload texture_upload_queue_mp_us[];
extern s32 vram_alloc_next_mp_us;
extern s32 texture_upload_count_mp_us;
extern s32 D_L39_00240480;
extern s32 D_L39_00240484;
extern s32 screen_left_fixed_us;
extern s32 screen_top_fixed_us;
extern WidgetCameraExtents mp_view_context_us;
extern ScreenAspectFlag D_L39_001A5810_006005E8;
extern void fe_func_003A9F70(void);
extern void fe_func_0038D2A0();
extern void fe_func_0038D640();
extern void fe_func_0038CE20(f32 *, f32 *, f32);
extern void fe_func_003A9DB0(Widget3dModelDraw *, void *, f32);
extern void fe_func_003A04E8(void *, f32 *, s32, s32);
extern void fe_func_003A0628(void *, f32 *, s32, s32, s32);
void func_L39_005FDE40(WidgetModelHeaderUs *oa, f32 x, f32 y, s32 flag, f32 z, f32 *m) {
    Widget3dModelDraw *o = (Widget3dModelDraw *)oa;
    f32 s[16];
    s32 i;
    s32 base;
    unsigned long tex;
    unsigned long prim;
    u8 *q;
    Widget3dTexture *e;
    if ((flag >> 24) != 0) {
        for (i = 0; i < o->h6; i++) {
            s32 w, b0, b1, n, sz;
            unsigned long t;
            e = &o->p18[i];
            base = vram_alloc_next_mp_us;
            sz = 1 << ((s16)e->hC + (s16)e->hE);
            w = (s16)e->hC - 6;
            if (w < 0) w = 0;
            w = 1 << w;
            b0 = base >> 8;
            base += 0x400;
            b1 = base >> 8;
            n = texture_upload_count_mp_us;
            t = ((unsigned long)b1 | ((unsigned long)w << 14) | ((unsigned long)0x13 << 20) | (((long)e->hC << 48) >> 22) |
                (((long)e->hE << 48) >> 18) | ((unsigned long)1 << 34) | ((unsigned long)b0 << 37) | ((unsigned long)4 << 61));
            vram_alloc_next_mp_us = base + sz;
            e->v = t;
            if (n < 0x40) {
                texture_upload_queue_mp_us[n].w0 = (s32)o->p1C + (e->hA << 4);
                texture_upload_queue_mp_us[n].h4 = 0;
                texture_upload_queue_mp_us[n].h6 = b0;
                texture_upload_queue_mp_us[n].w8 = (s32)o->p1C + (e->h8 << 4);
                texture_upload_queue_mp_us[n].bC = e->hC;
                texture_upload_queue_mp_us[n].bD = e->hE;
                texture_upload_queue_mp_us[n].hE = b1;
                texture_upload_count_mp_us = n + 1;
            }
        }
        fe_func_003A9F70();
        if (D_L39_00245240 != 0) {
            m[0] *= 1.18f;
            m[10] *= 1.126f;
        }
        fe_func_0038CE20(m + 12, m + 12, 166.666f);
        {
            f32 a, b;
            f32 *p = &widget3d_projection_mp_us;
            a = (f32)(D_L39_00240480 >> 1) / mp_view_context_us.fB0;
            b = -((f32)(D_L39_00240484 >> 1) / mp_view_context_us.fB4);
            widget3d_projection_mp_us = a;
            (&widget3d_projection_mp_us)[9] = b;
            if (D_L39_001A5810_006005E8.bAD != 0) (&widget3d_projection_mp_us)[9] = b * 0.75000006f;
            fe_func_0038D640(s, p, m);
        }
        s[12] += (f32)screen_left_fixed_us + x * 16.0f;
        s[13] += (f32)screen_top_fixed_us + y * 16.0f;
        fe_func_0038D2A0((void *)0x70001FC0);
        if (o->h8 != 0) fe_func_003A9DB0(o, (void *)0x70002000, z);
        if (o->w24 == 0) fe_func_003A04E8(o->p10, s, o->h0, flag);
        else fe_func_003A0628(o->p10, s, o->h0, o->w28, flag);
        tex = 0x80000004CC007FFBUL;
        e = (Widget3dTexture *)0x70000000;
        if (o->h6 != 0) { q = o->p14; prim = 0x5C; }
        else { q = o->p14 + 4; prim = 0x4C; }
        for (base = 0; base < o->h2; base++, q += 4) {
            unsigned long *d, *v;
            if (o->h6 != 0 && (*(s32 *)q >> 8) == -1) {
                if (q[0] < o->h6) tex = o->p18[q[0]].v;
                else tex = 0x80000004CC007FFBUL;
                base--;
                continue;
            }
            D_L39_0024CAD0_g[0] = 0x10000008;
            ((u32 *)D_L39_0024CAD0_006005E8)[1] = 0;
            ((u32 *)D_L39_0024CAD0_006005E8)[2] = 0;
            ((u32 *)D_L39_0024CAD0_006005E8)[3] = 0x50000008;
            D_L39_0024CAD0_006005E8 += 0x10;
            *(vu0_q *)D_L39_0024CAD0_006005E8 = *(vu0_q *)&widget3d_gif_tag_mp_us;
            D_L39_0024CAD0_006005E8 += 0x10;
            d = (unsigned long *)D_L39_0024CAD0_006005E8;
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
            D_L39_0024CAD0_006005E8 += 0x70;
        }
    }
}
/* localdecomp:end func_L39_005FDE40 */
