#include "common.h"

/* localdecomp:start func_L39_005E7598 */
/* from the US draft of func_003B9298 (nonmatching/frontbin/func_003B9298.c) */
extern f32 D_001D8538_sda, D_001D853C_sda, D_001D8540_sda, D_001D8544_sda, D_001D8548_sda, D_001D854C_sda;
__asm__(".extern D_001D8538_sda, 4");
__asm__(".extern D_001D853C_sda, 4");
__asm__(".extern D_001D8540_sda, 4");
__asm__(".extern D_001D8544_sda, 4");
__asm__(".extern D_001D8548_sda, 4");
__asm__(".extern D_001D854C_sda, 4");
extern f32 D_001D84F8_sda[2];
__asm__(".extern D_001D84F8_sda, 8");
__asm__(".extern D_L39_00243C0C, 16");
extern f32 D_L39_00243C0C[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243C10, 16");
extern f32 D_L39_00243C10[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243C14, 16");
extern f32 D_L39_00243C14[] __attribute__((section(".sdata")));
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241130, 16");
extern f32 D_L39_00241130[4] __attribute__((section(".sdata")));
extern void func_0038E150(s32);
extern s32 func_00381FF0(s32);
extern void func_003BAF90(s32, void *, void *);
extern s32 func_003B5060(s32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8B98(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8630(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_003E8348(s32, s32);
/* Multiplayer copy of the GUI frame builder: creates four models, a panel, a title, a border, up
   to two footer texts and four small decoration panels under root_id, and puts the root in a GUI
   slot. The title string overrides the default angle and the title scale. Returns 1 if every
   step succeeded. */
s32 func_L39_005E7598(s32 slot, f32 default_angle, s32 root_id, s32 model33_id, s32 model34_id, s32 model35_id, s32 model36_id, s32 panel_id, s32 title_id, s32 border_id, s32 title,
                      s32 left_id, s32 left_text_id, s32 right_id, s32 right_text_id) {
    f32 title_scale;
    f32 angle;
    f32 aspect_scale;
    s32 ok, i;
    long base; s32 id;
    angle = default_angle;
    func_0038E150(0);
    title_scale = 1.0f;
    func_003BAF90(title, &title_scale, &angle);
    ok = func_003B5060(root_id) != 0;
    aspect_scale = D_L39_00241130[0] / D_L39_00241130[*D_L39_00241120 - 1];
    { s32 t = func_003E8EF0(model35_id, 0x35, 0x331465B7, D_001D8538_sda, D_001D853C_sda, 1.0f, aspect_scale, angle) != 0; ok = ok & t; }
    { s32 t = func_003E8EF0(model36_id, 0x36, 0x802299DE, D_001D8538_sda, D_001D853C_sda, 1.0f, aspect_scale, angle) != 0; ok = ok & t; }
    { s32 t = func_003E8EF0(model33_id, 0x33, 0x332299DE, D_001D8538_sda, D_001D853C_sda, 1.0f, aspect_scale, angle) != 0; ok = ok & t; }
    { s32 t = func_003E8EF0(model34_id, 0x34, 0x332299DE, D_001D8538_sda, D_001D853C_sda, 1.0f, aspect_scale, angle) != 0; ok = ok & t; }
    { s32 t = func_003E9138(panel_id, 0x331465B7, 0, D_001D8538_sda, D_001D853C_sda, D_001D8540_sda, D_001D8544_sda) != 0; ok = ok & t; }
    { s32 t = func_003E9270(border_id, 0x332299DE, D_001D8538_sda, D_001D853C_sda, D_001D8540_sda, D_001D8544_sda, D_001D8548_sda, D_001D854C_sda) != 0; ok = ok & t; }
    { s32 t = func_003E8B98(root_id, model33_id, model34_id, model35_id, model36_id, panel_id, border_id) != 0; ok = ok & t; }
    { s32 t = func_003E8FE8(title_id, title, 0x8066CCFF, 0.5f, 0.0745f, title_scale, title_scale) != 0; ok = ok & t; }
    { s32 t = func_003E8630(root_id, title_id) != 0; ok = ok & t; }
    { s32 t = func_L01_00516AA0(title_id, 0x2040, 1) != 0; ok = ok & t; }
    if (left_id != 0) {
        { s32 t = func_003E8FE8(left_id, left_text_id ? func_00381FF0(left_text_id) : 0, 0x8066CCFF, 0.1675f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = func_L01_00516AA0(left_id, 0x2040, 1) != 0; ok = ok & t; }
        { s32 t = func_003E8630(root_id, left_id) != 0; ok = ok & t; }
    }
    if (right_id != 0) {
        { s32 t = func_003E8FE8(right_id, right_text_id ? func_00381FF0(right_text_id) : 0, 0x8066CCFF, 0.8325f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = func_L01_00516AA0(right_id, 0x2040, 1) != 0; ok = ok & t; }
        { s32 t = func_003E8630(root_id, right_id) != 0; ok = ok & t; }
    }
    base = 0x590000;
    for (i = 0; i < 4; i++) {
        id = i + (s32)base;
        { s32 t = func_003E9138(id, 0x332299DE, 0, D_001D84F8_sda[i * 4], D_L39_00243C0C[i * 4], D_L39_00243C10[i * 4], D_L39_00243C14[i * 4]) != 0; ok = ok & t; }
        { s32 t = func_L01_00517190(id, 0xED5A) != 0; ok = ok & t; }
        { s32 t = func_003E8630(root_id, id) != 0; ok = ok & t; }
    }
    {
        s32 t = func_003E8348(slot, root_id) != 0;
        return ok & t;
    }
}
/* localdecomp:end func_L39_005E7598 */
