#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00381FF0(s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_00381FF0();
extern s32 func_003B9298(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B9298 */
__asm__(".extern D_001D8BA0, 4");
__asm__(".extern D_001D8BA4, 4");
__asm__(".extern D_001D8BA8, 4");
__asm__(".extern D_001D8BAC, 4");
__asm__(".extern D_001D8BB0, 4");
__asm__(".extern D_001D8BB4, 4");
__asm__(".extern D_001D8B60, 8");
extern f32 D_001D8BA0, D_001D8BA4, D_001D8BA8, D_001D8BAC, D_001D8BB0, D_001D8BB4;
extern f32 D_001D8B60[2];
extern f32 D_001D8B64[];
extern f32 D_001D8B68[];
extern f32 D_001D8B6C[];
extern void func_0038E150(s32);
extern void func_003BAF90(s32, void *, void *);
extern s32 func_003B5060(s32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8B98(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E7838(s32, s32, s32);
extern s32 func_003E7E48(s32, s32);
extern s32 func_003E8348(s32, s32);
/* Builds a GUI frame on a layer: four images, a panel, a title, a border, up to two footer texts
   and four small decoration panels, all under root_id. A title string overrides default_angle
   and the title scale. Returns 1 if every step succeeded. */
s32 func_003B9298(s32 layer, s32 root_id, s32 image33_id, s32 image34_id, s32 image35_id, s32 image36_id, s32 panel_id, s32 title_id, f32 default_angle, s32 border_id, s32 title,
                  s32 left_id, s32 left_text_id, s32 right_id, s32 right_text_id) {
    f32 title_scale;
    f32 angle;
    s32 ok, i;
    long base; s32 id;
    angle = default_angle;
    func_0038E150(0);
    title_scale = 1.0f;
    func_003BAF90(title, &title_scale, &angle);
    ok = func_003B5060(root_id) != 0;
    { s32 t = func_003E8EF0(image35_id, 0x35, 0x331465B7, D_001D8BA0, D_001D8BA4, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = func_003E8EF0(image36_id, 0x36, 0x802299DE, D_001D8BA0, D_001D8BA4, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = func_003E8EF0(image33_id, 0x33, 0x332299DE, D_001D8BA0, D_001D8BA4, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = func_003E8EF0(image34_id, 0x34, 0x332299DE, D_001D8BA0, D_001D8BA4, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = func_003E9138(panel_id, 0x331465B7, 0, D_001D8BA0, D_001D8BA4, D_001D8BA8, D_001D8BAC) != 0; ok = ok & t; }
    { s32 t = func_003E9270(border_id, 0x332299DE, D_001D8BA0, D_001D8BA4, D_001D8BA8, D_001D8BAC, D_001D8BB0, D_001D8BB4) != 0; ok = ok & t; }
    { s32 t = func_003E8B98(root_id, image33_id, image34_id, image35_id, image36_id, panel_id, border_id) != 0; ok = ok & t; }
    { s32 t = func_003E8FE8(title_id, title, 0x8066CCFF, 0.5f, 0.0745f, title_scale, title_scale) != 0; ok = ok & t; }
    { s32 t = func_003E8630(root_id, title_id) != 0; ok = ok & t; }
    { s32 t = func_003E7838(title_id, 0x40, 1) != 0; ok = ok & t; }
    if (left_id != 0) {
        { s32 t = func_003E8FE8(left_id, left_text_id ? func_00381FF0(left_text_id) : 0, 0x8066CCFF, 0.1675f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = func_003E7838(left_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = func_003E8630(root_id, left_id) != 0; ok = ok & t; }
    }
    if (right_id != 0) {
        { s32 t = func_003E8FE8(right_id, right_text_id ? func_00381FF0(right_text_id) : 0, 0x8066CCFF, 0.8325f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = func_003E7838(right_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = func_003E8630(root_id, right_id) != 0; ok = ok & t; }
    }
    base = 0x590000;
    for (i = 0; i < 4; i++) {
        id = i + (s32)base;
        { s32 t = func_003E9138(id, 0x332299DE, 0, D_001D8B60[i * 4], D_001D8B64[i * 4], D_001D8B68[i * 4], D_001D8B6C[i * 4]) != 0; ok = ok & t; }
        { s32 t = func_003E7E48(id, 0xED5A) != 0; ok = ok & t; }
        { s32 t = func_003E8630(root_id, id) != 0; ok = ok & t; }
    }
    {
        s32 t = func_003E8348(layer, root_id) != 0;
        return ok & t;
    }
}
/* localdecomp:end func_003B9298 */
