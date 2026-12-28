#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"

/*
 * NTSC-U version of `message_box_update` in src/frontbin/ui/draw_box_frame.c: (frontbin): 9 -> 8;
 * -9 -> -8.
 */
#include "common.h"
#include "structs/ui_types.h"
#include "structs/network_types.h"


void assert_fail(void *, s32, void *);
void assert_fail(void *, s32, void *);
extern void widget3d_set_anim_time(void *, f32);
extern s32 widget_get_color(void *);
extern f32 D_U_001D8434_003AC948;
extern f32 D_U_001D8438_003AC948;
/* localdecomp:start func_U_003A73A0 */
__asm__(".extern D_U_001D8434_003AC948, 4");
__asm__(".extern D_U_001D8438_003AC948, 4");
/* Per-frame update of a message box: fades its alpha in while frames remain and out otherwise,
   applies it to all its colors, and for styles 0 and 1 recomputes the box size and stretches the
   frame pieces to match. */
s32 message_box_update(void *box) {
    MessageBoxUs *o = box;
    s32 cnt = o->show_frames;
    s32 v = o->fill_color[3];
    u8 *p;
    u8 *q;
    s32 hi;
    if (cnt > 0) {
        v = v + 8;
        v = (v >= 0x81) ? 0x80 : v;
        o->show_frames = cnt - 1;
    } else {
        v = v - 8;
        v = (v <= -1) ? 0 : v;
    }
    if (v == 0) {
        *o->visibility = 0;
    } else {
        f32 k14 = 14.0f;
        f32 k23 = 23.5f;
        f32 g = 0.0f;
        f32 zero;
#ifdef VERSION_KR
        s32 line_step;
#endif
        hi = v << 24;
        p = o->bracket;
        q = o->unk_4C;
        { s32 *r = (s32 *)o->fill_color; *r = (*r & 0xFFFFFF) | hi; }
        { s32 *r = o->text_color; *r = (*r & 0xFFFFFF) | hi; }
        { s32 *r = (s32 *)widget_get_color(p); *r = (*r & 0xFFFFFF) | hi; }
        { s32 *r = (s32 *)widget_get_color(q); *r = (*r & 0xFFFFFF) | hi; }
#ifdef VERSION_KR
        line_step = 0x15;
#endif
        switch (o->state) {
        case 0: {
            s32 x;
            f32 f;
            zero = g;
            x = (o->text_width >> 1) + 8;
            o->unk_19C = 8;
            o->unk_1A0 = 6;
            o->half_height = ((o->line_count * BY_VERSION(0x10, 0x10, line_step)) >> 1) + 6;
            o->half_width = x;
            { f32 k; f32 t = ((f32)x - 40.0f) / 202.0f; k = 0.5675f; k *= t; widget3d_set_anim_time(q, k + 0.005f); }
            f = D_U_001D8434_003AC948;
            if (zero < f) {
                widget3d_set_anim_time(q, f);
            }
#ifdef VERSION_KR
            {
                f32 range = 152.0f;
                g = ((f32)o->half_height - k14) / range;
            }
#else
            g = ((f32)o->half_height - k14) / 152.0f;
#endif
            widget3d_set_anim_time(p, g * 0.85f + 0.03f);
            f = D_U_001D8438_003AC948;
            if (zero <= f) {
                widget3d_set_anim_time(p, f);
            }
            o->unk_1B0 = g * 306.0f + k23;
            break;
        }
        case 1: {
            s32 x;
            f32 f;
            zero = g;
            x = (o->text_width >> 1) + 8;
            o->unk_19C = 8;
            o->unk_1A0 = 6;
            o->half_height = ((o->line_count * BY_VERSION(0x10, 0x10, line_step)) >> 1) + 6;
            o->half_width = x;
            { f32 k; f32 t = ((f32)x - 40.0f) / 202.0f; k = 0.5675f; k *= t; widget3d_set_anim_time(q, k + 0.005f); }
            f = D_U_001D8434_003AC948;
            if (zero < f) {
                widget3d_set_anim_time(q, f);
            }
#ifdef VERSION_KR
            {
                f32 range = 152.0f;
                g = ((f32)o->half_height - k14) / range;
            }
#else
            g = ((f32)o->half_height - k14) / 152.0f;
#endif
            widget3d_set_anim_time(p, g * 0.85f + 0.03f);
            f = D_U_001D8438_003AC948;
            if (zero <= f) {
                widget3d_set_anim_time(p, f);
            }
            o->unk_1B0 = g * 306.0f + k23;
            break;
        }
        case 2:
            break;
        }
    }
}
/* localdecomp:end func_U_003A73A0 */
