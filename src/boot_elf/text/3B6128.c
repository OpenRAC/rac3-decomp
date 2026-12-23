#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B6128();
extern void *func_003B5400(s32);
typedef struct { s32 a, b, c, d; } E_37B870;
extern E_37B870 D_0037F830[];
/* --- end of declarations from other files --- */


extern void func_0011B2E8();

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } S_3B07B8;
extern s32 D_001D89C0;
extern s32 D_001D89C4;
extern s32 D_001D89C8;
extern s32 D_001D89CC;
extern f32 D_001D89D8;
extern f32 D_001D89DC;
extern f32 D_001D89E0;
extern char D_001D8A08[];
extern s32 *func_003B9F88(s32);
extern s32 func_003BA020();
extern void func_003BAF68(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void func_003BAF88(void *, f32, f32, f32, f32);
extern void func_003BA898(void *, s32, f32, f32, f32);
extern void func_003BA710();
extern s32 func_003BA1E8_003B6128(void *, s32, s32);
extern s32 func_003823D0();
extern void func_11B2E8();
/* localdecomp:start func_003B6128 */
/* the copy of func_003B5D70 */
__asm__(".extern D_001D89C0, 4");
__asm__(".extern D_001D89C4, 4");
__asm__(".extern D_001D89C8, 4");
__asm__(".extern D_001D89CC, 4");
__asm__(".extern D_001D89D8, 4");
__asm__(".extern D_001D89DC, 4");
__asm__(".extern D_001D89E0, 4");
/* Sets up the two-column option list widget: up to six visible rows, its layout, colors and
   column alignment, and the label of each row from the D_0037F830 table. */
void func_003B6128(void) {
    S_3B07B8 layout;
    s32 row_count, i, row;
    f32 c1 = 0.572f;
    f32 c2 = 0.08474667f;
    i = 0;
    D_001D89C8 = -1;
    D_001D89CC = -1;
    D_001D89C0 = -1;
    D_001D89C4 = -1;
    for (row_count = 0; D_0037F830[row_count].a > 0; row_count++);
    layout.f0 = 0x9000;
    layout.f4 = (s32)func_003B5400(4);
    layout.f8 = 0x14;
    layout.fC = row_count;
    layout.f10 = row_count < 7 ? row_count : 6;
    layout.f14 = 2;
    layout.f18 = 1.0f;
    layout.f1C = c1;
    layout.f20 = c2;
    layout.a24[0] = D_001D89D8;
    layout.a24[1] = D_001D89DC;
    layout.a24[2] = 1.0f;
    layout.a24[3] = 1.0f;
    layout.a34[0] = D_001D89E0;
    layout.a34[1] = D_001D89DC - D_001D89D8 - D_001D89E0;
    layout.a34[2] = 0.0f;
    layout.a34[3] = 0.0f;
    layout.a44[0] = 0.0f;
    layout.a44[1] = 0.0f;
    layout.a44[2] = 0.0f;
    layout.a44[3] = 0.0f;
    func_003BA020(func_003B9F88(0), &layout);
    ((void (*)(void *, s32, f32, f32, f32, f32, f32))func_003BAF68)(func_003B9F88(0), 0, 0.500369f, 0.816536f, 0.045f, 0.0425f, 0.35f);
    func_003BAF88(func_003B9F88(0), 0.500369f, 0.698703f, 0.816536f, 0.314706f);
    func_003BA898(func_003B9F88(0), 1, 0.033f, 0.00666f, 0.03f);
    func_003BA710(func_003B9F88(0), 0, 1, 3);
    func_003BA710(func_003B9F88(0), 1, 2, 3);
    for (row = 0; row < row_count; row++) {
        func_0011B2E8(func_003BA1E8_003B6128(func_003B9F88(0), 0, i++), D_001D8A08, func_003823D0(D_0037F830[row].a));
    }
}
/* localdecomp:end func_003B6128 */

/* localdecomp:start func_003B63D0 */
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003B63D0(void);
typedef struct { s32 a, b, c, d; } E_37B870_xr003B63D0;
extern E_37B870_xr003B63D0 D_0037F830_xr003B63D0[];
extern s32 func_003B6860(void);
extern s32 func_003BA1E8(void *, s32, s32);
extern s32 func_003E8048(s32, s32);
extern u8 D_0037F790[];
extern char D_001D8A10[];
extern s32 D_00143950_xr003B63D0[];

/* Refreshes the option list: formats the four current settings as text, writes each row's label
   and value into the list cells and sets the hint text. */
void func_003B63D0(void) {
    s32 i = 0;
    u8 *value_texts = D_0037F790;
    u8 *options = (u8 *)D_00143950_xr003B63D0;
    char *format = D_001D8A08;
    s32 on_text_id = 0x175;
    s32 off_text_id;
    u8 *value1 = value_texts + 0x20;
    u8 *value2 = value_texts + 0x40;
    u8 *value3 = value_texts + 0x60;
    E_37B870_xr003B63D0 *row;
    u8 *value;
    void *cell;
    func_0011B2E8(value_texts, format, func_003823D0(options[0xAD] == 0 ? 0x176 : on_text_id));
    off_text_id = 0x176;
    func_0011B2E8(value1, format, func_003823D0(options[6] ? on_text_id : off_text_id));
    func_0011B2E8(value2, format, func_003823D0(*(s32 *)(options + 8) ? 0x237 : 0x236));
    ((s32 (*)())func_0011B2E8)(value3, format, func_003823D0(func_003B6860()));
    row = D_0037F830_xr003B63D0;
    if (row->a) {
      value = value_texts;
      do {
        cell = (void *)func_003BA1E8(func_003B9F88(0), 0, i);
        func_0011B2E8(cell, D_001D8A10, func_003823D0(row->a));
        row++;
        cell = (void *)func_003BA1E8(func_003B9F88(0), 1, i);
        i++;
        ((s32 (*)())func_0011B2E8)(cell, D_001D8A08, value);
        value += 0x20;
      } while (row->a);
    }
    func_003E8048(0x1C0004, func_003823D0(0x1EBD));
}
/* localdecomp:end func_003B63D0 */

extern u8 D_0037F830_003B6220[];
extern s32 *func_003B9F88(s32);
extern u8 D_0037F790[];
extern u8 D_0037F810[1];
extern char D_001D8A08[];
extern char D_001D8A10[];
extern s32 D_00143950_b[];
extern s32 func_003823D0();
extern void func_11B2E8();
extern s32 func_003B6860();
extern void func_003E8048_003B6220();
extern void *func_003BA1E8_003B6220();

/* localdecomp:start func_003B6588 */
extern s32 D_00143950_b[];
extern void func_003877A0();
 
/* Toggles the widescreen option and rebuilds the view projection. */
void func_003B6588(void) {
    u8 *options = (u8 *)D_00143950_b;
    options[0xAD] = options[0xAD] == 0;
    func_003877A0();
}
/* localdecomp:end func_003B6588 */

/* localdecomp:start func_003B65B8 */
extern void func_003B6638_003B65B8(void);

/* Steps the text language to the next of six values (0 counts as 1) and reloads the strings. */
void func_003B65B8(void) {
    u8 *options = (u8 *)D_00143950_b;
    if (options[0xB7] == 0) {
        options[0xB7] = 1;
    }
    options[0xB7] = (options[0xB7] + 1) % 6;
    func_003B6638_003B65B8();
}
/* localdecomp:end func_003B65B8 */

extern s32 D_001D5520_003B6430;
extern s32 D_001D89B0;
extern s32 D_001D89E4;
extern u8 D_0037F690[];
extern s32 func_003823D0();
extern void func_11B2E8();
extern void func_003B67F0(void);
extern s32 func_003B9AB8();
extern void func_003B9A90();
extern s32 D_00143950_b[];
extern void func_003B6638(void);

/* localdecomp:start func_003B6608 */
extern u8 D_00143950[];
/* Toggles the on/off option byte at D_00143950 + 6 and returns the new value. */
s32 func_003B6608(void) {
    u8 *options = &D_00143950[0];
    s32 enabled = options[6] == 0;
    options[6] = enabled;
    return enabled;
}
/* localdecomp:end func_003B6608 */

/* localdecomp:start func_003B6620 */
extern s32 D_00143950_b[];

/* Toggles the option word at D_00143950 + 8, probably mono or stereo sound, and returns the new
   value. */
s32 func_003B6620(void) {
    s32 new_value = !D_00143950_b[2];
    D_00143950_b[2] = new_value;
    return new_value;
}
/* localdecomp:end func_003B6620 */
