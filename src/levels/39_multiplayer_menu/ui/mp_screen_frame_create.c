#include "common.h"

typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067BC58.c, which this file was cut from */
extern char *func_00381FF0(s32);

/* localdecomp:start func_L39_0067BE08 */
/*
 * mp_screen_frame_create: Builds the frame that every multiplayer screen is drawn in, as GUI
 * elements, under the container p4. p0 is the screen's GUI slot. p1, p2 and p3 are the
 * background panels (two sliding gradient strips and a tinted box, 0x331465B7); the lobby
 * artwork is unpacked into a texture picked at random (func_L39_005B43C8, 0x41 to 0x46 from the
 * table at D_001F0A00) and set on the strips. p5 to p8 are the four corner pieces (types 0x33
 * to 0x36, tinted 0x332299DE or 0x802299DE, all scaled by `scale`), p10 the title bar. p9 is
 * the title text: it is shrunk (never beyond D_L39_00247A78 wide) and the corners get a frame
 * blend value from its width. p12/p13 and p14/p15 are two optional footer texts (element id and
 * text number). Every call's result is ANDed; returns 1 when all elements were made and
 * attached.
 */
typedef struct { s32 offset, size; } E_0067BE08;
typedef struct {
    u8 pad[0x4954];
    s32 base;
    E_0067BE08 images[1];
} S_0067BE08;

extern S_0067BE08 D_001F0A00;
extern s32 D_L39_00247520;
extern f32 D_L39_00247A70;
extern f32 D_L39_00247A74;
extern f32 D_L39_00247A78;
extern f32 D_L39_00247A7C;
__asm__(".extern D_001DB0D4_sda, 4");
extern f32 D_001DB0D4_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0D8_sda, 4");
extern f32 D_001DB0D8_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0DC_sda, 4");
extern f32 D_001DB0DC_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0E0_sda, 4");
extern f32 D_001DB0E0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0E4_sda, 4");
extern f32 D_001DB0E4_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0E8_sda, 4");
extern f32 D_001DB0E8_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0EC_sda, 4");
extern f32 D_001DB0EC_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0F0_sda, 4");
extern f32 D_001DB0F0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0F4_sda, 4");
extern f32 D_001DB0F4_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DB0F8_sda, 4");
extern f32 D_001DB0F8_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DC364_sda, 4");
extern f32 D_001DC364_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DC36C_sda, 4");
extern f32 D_001DC36C_sda __attribute__((section(".sdata")));

extern s32 func_003B5060(s32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_003E9138(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_003A26F0(s32, s32, s32);
extern s32 func_003B43B0(s32);
extern s32 func_L39_005DBEE8(s32, s32, s32);
extern s32 func_003E8710(s32, s32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_L01_00518110(s32, s32, s32, s32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8AE8(s32, s32, s32, s32, s32, s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8630(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern void func_L39_00611628(s32, f32 *);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_L01_005169C8(s32, f32);

extern s32 func_L01_00516C78(s32, s32, s32);
extern s32 func_003E8348(s32, s32);

s32 func_L39_0067BE08(s32 slot, s32 panel_a, s32 panel_b, s32 panel_tint, s32 container, s32 corner_a, s32 corner_b, s32 corner_c,
                      f32 scale, s32 corner_d, s32 title_id, s32 title_bar, s32 title_text, s32 footer_a_id, s32 footer_a_text,
                      s32 footer_b_id, s32 footer_b_text) {
    f32 title_box[4];
    s32 all_ok;
    f32 scroll;
    f32 title_width;
    f32 blend;
    s32 image_offset;

    all_ok = func_003B5060(container) != 0;
    scroll = func_L39_005B4410(0.0f, 1.0f);
    scroll = scroll + scroll;
    { s32 ok = func_003E9138(panel_a, 0, scroll + 0.0f, 0.5f, 1.999f, 1.0f, 0) != 0; all_ok &= ok; }
    { s32 ok = func_003E9138(panel_b, 0, scroll + -2.0f, 0.5f, 1.999f, 1.0f, 0) != 0; all_ok &= ok; }
    { s32 ok = func_003E9138(panel_tint, 0x331465B7, D_001DB0E4_sda, D_001DB0E8_sda, D_001DB0EC_sda, D_001DB0F0_sda, 0) != 0; all_ok &= ok; }
    image_offset = D_001F0A00.images[func_L39_005B43C8(0x41, 0x46)].offset + D_001F0A00.base;
    func_003A26F0(D_L39_00247520, image_offset, D_001F0A00.images[func_L39_005B43C8(0x41, 0x46)].size);
    func_L39_005DBEE8(func_003B43B0(0), D_L39_00247520, 0);
    { s32 ok = func_003E8710(panel_a, func_003B43B0(0)) != 0; all_ok &= ok; }
    { s32 ok = func_003E8710(panel_b, func_003B43B0(0)) != 0; all_ok &= ok; }
    { s32 ok = func_L01_00517190(panel_a, 1) != 0; all_ok &= ok; }
    { s32 ok = func_L01_00517190(panel_b, 1) != 0; all_ok &= ok; }
    { s32 ok = func_L01_00518110(container, panel_a, panel_b, panel_tint) != 0; all_ok &= ok; }
    { s32 ok = func_003E8EF0(corner_c, 0x35, 0x331465B7, D_001DB0E4_sda, D_001DB0E8_sda, 1.0f, 1.0f, scale) != 0; all_ok &= ok; }
    { s32 ok = func_003E8EF0(corner_d, 0x36, 0x802299DE, D_001DB0E4_sda, D_001DB0E8_sda, 1.0f, 1.0f, scale) != 0; all_ok &= ok; }
    { s32 ok = func_003E8EF0(corner_a, 0x33, 0x332299DE, D_001DB0E4_sda, D_001DB0E8_sda, 1.0f, 1.0f, scale) != 0; all_ok &= ok; }
    { s32 ok = func_003E8EF0(corner_b, 0x34, 0x332299DE, D_001DB0E4_sda, D_001DB0E8_sda, 1.0f, 1.0f, scale) != 0; all_ok &= ok; }
    { s32 ok = func_003E9270(title_bar, 0x332299DE, D_001DB0E4_sda, D_001DB0E8_sda, D_001DB0EC_sda, D_001DB0F0_sda, D_001DB0F4_sda, D_001DB0F8_sda) != 0; all_ok &= ok; }
    { s32 ok = func_003E8AE8(container, corner_a, corner_b, corner_c, corner_d, title_bar) != 0; all_ok &= ok; }
    { s32 ok = func_003E8FE8(title_id, title_text, 0x8066CCFF, 0.5f, 0.07f, 1.2f, 1.2f) != 0; all_ok &= ok; }
    { s32 ok = func_003E8630(container, title_id) != 0; all_ok &= ok; }
    { s32 ok = func_L01_00516AA0(title_id, 0x40, 1) != 0; all_ok &= ok; }
    func_L01_00517538(title_id, 1.2f, 1.2f);
    func_L39_00611628(title_id, title_box);
    title_width = title_box[2] - title_box[0];
    if (D_L39_00247A78 < title_width) {
        f32 fit_scale = D_L39_00247A78 * 1.2f / title_width;
        func_L01_00517538(title_id, fit_scale, fit_scale);
        title_width = D_L39_00247A78;
    }
    blend = func_003C4088(D_L39_00247A74, D_001DC36C_sda,
                      (title_width - D_L39_00247A70) / (D_L39_00247A78 - D_L39_00247A70));
    if (D_L39_00247A7C < blend) {
        blend = D_L39_00247A7C;
    } else if (blend < D_001DC364_sda) {
        blend = D_001DC364_sda;
    }
    func_L01_005169C8(corner_a, blend);
    func_L01_005169C8(corner_b, blend);
    func_L01_005169C8(corner_c, blend);
    func_L01_005169C8(corner_d, blend);
    if (footer_a_id != 0) {
        { s32 ok = func_003E8FE8(footer_a_id, (s32)func_00381FF0(footer_a_text), 0x8066CCFF, D_001DB0D4_sda, D_001DB0D8_sda, 1.0f, 1.0f) != 0; all_ok &= ok; }
        { s32 ok = func_L01_00516AA0(footer_a_id, 0x40, 1) != 0; all_ok &= ok; }
        { s32 ok = func_L01_00516C78(footer_a_id, 3, 3) != 0; all_ok &= ok; }
        { s32 ok = func_003E8630(container, footer_a_id) != 0; all_ok &= ok; }
    }
    if (footer_b_id != 0) {
        { s32 ok = func_003E8FE8(footer_b_id, (s32)func_00381FF0(footer_b_text), 0x8066CCFF, D_001DB0DC_sda, D_001DB0E0_sda, 1.0f, 1.0f) != 0; all_ok &= ok; }
        { s32 ok = func_L01_00516AA0(footer_b_id, 0x40, 1) != 0; all_ok &= ok; }
        { s32 ok = func_L01_00516C78(footer_b_id, 3, 3) != 0; all_ok &= ok; }
        { s32 ok = func_003E8630(container, footer_b_id) != 0; all_ok &= ok; }
    }
    {
        s32 ok = func_003E8348(slot, container) != 0;
        return all_ok & ok;
    }
}
/* localdecomp:end func_L39_0067BE08 */
