#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B8DF0.c's earlier functions */
extern s32 func_003A5748(s32, s32, s32);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E8700(s32, s32);
extern s32 func_003823D0();
extern s32 func_003B9650(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
extern void func_00382490(void);
extern void func_003AF7C0(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);

extern f32 D_001D8BA0, D_001D8BA4, D_001D8BA8, D_001D8BAC, D_001D8BB0, D_001D8BB4;
extern f32 D_001D8B60[2];
extern f32 D_001D8B64[];
extern f32 D_001D8B68[];
extern f32 D_001D8B6C[];
extern void func_003BB348(s32, void *, void *);
extern s32 func_003B5418(s32);
extern s32 func_003E92A8(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E94F0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8F50(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E8700(s32, s32);
/* localdecomp:start func_003B9650 */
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
extern void func_0038E530(s32);
extern void func_003BB348(s32, void *, void *);
extern s32 func_003B5418(s32);
extern s32 func_003E92A8(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E94F0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8F50(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E8700(s32, s32);
/* Builds a framed panel under parent: four frame images, a backing box, a title string (its
   scale fitted to the text width), optional left and right button labels and four more boxes
   from the table at D_001D8B60, all added to panel. Returns nonzero only if every widget call
   succeeded. */
s32 func_003B9650(s32 parent_id, s32 panel_id, s32 image2_id, s32 image3_id, s32 image0_id, s32 image1_id, s32 box_id, s32 title_id, f32 f, s32 rect_id, s32 title_text,
                  s32 left_label_id, s32 left_string, s32 right_label_id, s32 right_string) {
    f32 title_scale;
    f32 image_value;
    s32 ok, i;
    long base; s32 id;
    image_value = f;
    func_0038E530(0);
    title_scale = 1.0f;
    func_003BB348(title_text, &title_scale, &image_value);
    ok = func_003B5418(panel_id) != 0;
    { s32 t = func_003E92A8(image0_id, 0x35, 0x331465B7, D_001D8BA0, D_001D8BA4, 1.0f, 1.0f, image_value) != 0; ok = ok & t; }
    { s32 t = func_003E92A8(image1_id, 0x36, 0x802299DE, D_001D8BA0, D_001D8BA4, 1.0f, 1.0f, image_value) != 0; ok = ok & t; }
    { s32 t = func_003E92A8(image2_id, 0x33, 0x332299DE, D_001D8BA0, D_001D8BA4, 1.0f, 1.0f, image_value) != 0; ok = ok & t; }
    { s32 t = func_003E92A8(image3_id, 0x34, 0x332299DE, D_001D8BA0, D_001D8BA4, 1.0f, 1.0f, image_value) != 0; ok = ok & t; }
    { s32 t = func_003E94F0(box_id, 0x331465B7, 0, D_001D8BA0, D_001D8BA4, D_001D8BA8, D_001D8BAC) != 0; ok = ok & t; }
    { s32 t = func_003E9628(rect_id, 0x332299DE, D_001D8BA0, D_001D8BA4, D_001D8BA8, D_001D8BAC, D_001D8BB0, D_001D8BB4) != 0; ok = ok & t; }
    { s32 t = func_003E8F50(panel_id, image2_id, image3_id, image0_id, image1_id, box_id, rect_id) != 0; ok = ok & t; }
    { s32 t = func_003E93A0(title_id, title_text, 0x8066CCFF, 0.5f, 0.0745f, title_scale, title_scale) != 0; ok = ok & t; }
    { s32 t = func_003E89E8(panel_id, title_id) != 0; ok = ok & t; }
    { s32 t = func_003E7BF0(title_id, 0x40, 1) != 0; ok = ok & t; }
    if (left_label_id != 0) {
        { s32 t = func_003E93A0(left_label_id, left_string ? func_003823D0(left_string) : 0, 0x8066CCFF, 0.1675f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = func_003E7BF0(left_label_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = func_003E89E8(panel_id, left_label_id) != 0; ok = ok & t; }
    }
    if (right_label_id != 0) {
        { s32 t = func_003E93A0(right_label_id, right_string ? func_003823D0(right_string) : 0, 0x8066CCFF, 0.8325f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = func_003E7BF0(right_label_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = func_003E89E8(panel_id, right_label_id) != 0; ok = ok & t; }
    }
    base = 0x590000;
    for (i = 0; i < 4; i++) {
        id = i + (s32)base;
        { s32 t = func_003E94F0(id, 0x332299DE, 0, D_001D8B60[i * 4], D_001D8B64[i * 4], D_001D8B68[i * 4], D_001D8B6C[i * 4]) != 0; ok = ok & t; }
        { s32 t = func_003E8200(id, 0xED5A) != 0; ok = ok & t; }
        { s32 t = func_003E89E8(panel_id, id) != 0; ok = ok & t; }
    }
    {
        s32 t = func_003E8700(parent_id, panel_id) != 0;
        return ok & t;
    }
}
/* localdecomp:end func_003B9650 */
