#include "common.h"

/* declared by functions of L39_005E9FA0.c, which this file was cut from */
extern s32 func_L01_00517688(void);
extern s32 *func_003B9BD0(s32);

/* localdecomp:start func_L39_005EA240 */
typedef struct {
    s32 f0;
    void *cells;
    s32 f8;
    s32 fC;
    s32 visible_rows;
    s32 column_count;
    f32 f18;
    f32 top_y;
    f32 row_height;
    f32 a24[4];
    f32 a34[4];
    f32 a44[4];
} S_005EA240;

__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
extern s32 D_L39_002B6940[];
extern char D_L39_00243D48[];
extern char D_L39_00243D50[];
extern char D_L39_00243D58[];
__asm__(".extern D_001D858C_sda, 4");
__asm__(".extern D_001D8590_sda, 4");
__asm__(".extern D_001D8594_sda, 4");
__asm__(".extern D_001D8598_sda, 4");
__asm__(".extern D_001D859C_sda, 4");
extern f32 D_001D858C_sda;
extern f32 D_001D8590_sda;
extern f32 D_001D8594_sda;
extern f32 D_001D8598_sda;
extern f32 D_001D859C_sda;

extern s32 func_L01_00517688(void);
extern void *func_L39_005E3A40(s32);
extern s32 *func_003B9BD0(s32);
extern s32 func_L39_005E7E30(void *, void *);
extern s32 func_L39_005E7FF8(void *, s32, s32);
extern void func_003BABB0(void *, f32, f32, f32, f32, f32, s32);
extern void func_003BA4E0(void *, s32, f32, f32, f32);
extern void func_003BABD0(void *, f32, f32, f32, f32);
extern void func_003BA358(void *, s32, s32, s32);
extern void func_L01_00498F18(void *, s32, s32);
extern s32 func_00381FF0(s32);
extern s32 func_00120048(s32, char *, ...);
extern void func_0011D534(void *, s32, s32);
extern void func_0038E150(s32);
extern s32 func_0038E548(s32, s32, f32);
extern void func_L39_005E9138(f32, s32, s32, f32 *, f32 *);
extern void func_L39_005E8F98(void *, s32, s32, f32, f32);

/* Sets a list widget's highlight layout (center x, width, height, end image offset) with end
   image angle 0. */
static __inline__ void setFrame_005EA240(void *list, f32 x, f32 y, f32 width, f32 height, f32 end_offset) {
    func_003BABB0(list, x, y, width, height, end_offset, 0);
}

/* Builds the five-row, two-column option list of the camera options screen and writes its
   labels. In split screen it also widens column 0 to the longest label, fits the text to the
   width and rebuilds the list with the new scale. */
void func_L39_005EA240(void) {
    S_005EA240 params;
    f32 column_widths[4];
    f32 text_scale;
    f32 text_height;
    s32 context = 0;
    s32 player;
    s32 i;
    s32 widest;
    f32 list_y;
    f32 list_height;
    f32 list_x;

    switch (func_L01_00517688()) {
    case 0: context = 0; break;
    case 1: context = 1; break;
    case 2: context = 2; break;
    case 3: context = 3; break;
    }
    player = func_L01_00517688();
    list_y = 0.5f;
    list_height = 0.72764f;
    list_x = 0.5f;
    if (*D_L39_00241120 >= 3) {
        list_y = 0.0f;
        list_height = 10.0f;
        switch (player) {
        case 0: case 2: list_x = 0.5f; break;
        case 1: case 3: list_x = 1.5f; break;
        }
    } else if (*D_L39_00241120 >= 2) {
        list_y = 0.0f;
        list_height = 10.0f;
        switch (player) {
        case 0: list_x = 0.5f; break;
        case 1: list_x = 1.0f; break;
        }
    }
    D_001D8590_sda = 0.139494f;
    D_001D858C_sda = 0.221012f;
    params.f0 = 0x200;
    params.cells = func_L39_005E3A40(player);
    params.f8 = 20;
    params.fC = 5;
    params.visible_rows = 5;
    params.column_count = 2;
    params.f18 = 1.0f;
    params.top_y = D_001D858C_sda;
    params.row_height = D_001D8590_sda;
    params.a24[0] = D_001D8594_sda;
    params.a24[1] = D_001D8598_sda;
    params.a24[2] = 1.0f;
    params.a24[3] = 1.0f;
    params.a34[0] = D_001D859C_sda;
    params.a34[1] = D_001D8598_sda - D_001D8594_sda - D_001D859C_sda;
    params.a34[2] = 0.0f;
    params.a34[3] = 0.0f;
    params.a44[0] = 0.0f;
    params.a44[1] = 0.0f;
    params.a44[2] = 0.0f;
    params.a44[3] = 0.0f;
    func_L39_005E7E30(func_003B9BD0(context), &params);
    setFrame_005EA240(func_003B9BD0(context), list_x, 0.815506f, 0.045f, 0.0425f, 0.35f);
    func_003BA4E0(func_003B9BD0(context), 1, 0.023f, 0.00666f, 0.03f);
    func_003BABD0(func_003B9BD0(context), list_x, list_y, 0.815506f, list_height);
    func_003BA358(func_003B9BD0(context), 0, 1, 3);
    func_003BA358(func_003B9BD0(context), 1, 2, 3);
    func_L01_00498F18(func_003B9BD0(context), 0, 1);
    func_L01_00498F18(func_003B9BD0(context), 1, 1);
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 0), D_L39_00243D48, func_00381FF0(0x15E3));
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 1), D_L39_00243D50, func_00381FF0(0x191));
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 2), D_L39_00243D50, func_00381FF0(0x190));
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 3), D_L39_00243D50, func_00381FF0(0x23C));
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 4), D_L39_00243D50, func_00381FF0(0x18F));
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 0), D_L39_00243D48, func_00381FF0(0x1359));
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 1), D_L39_00243D48, func_00381FF0(0x192));
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 2), D_L39_00243D48, func_00381FF0(0x192));
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 3), D_L39_00243D58);
    func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 4), D_L39_00243D48, func_00381FF0(0x176));
    if (*D_L39_00241120 >= 2) {
                text_scale = 1.0f;
        func_0011D534(column_widths, 0, 8);
        widest = 0;
        func_0038E150(1);
        for (i = 0; i < 3; i++) {
            s32 t = func_0038E548(D_L39_002B6940[i], -1, 1.0f);
            if (widest < t) {
                widest = t;
                func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 0), D_L39_00243D48, D_L39_002B6940[i]);
            }
        }
        func_L39_005E9138(D_001D8598_sda - D_001D8594_sda, params.visible_rows, params.column_count, &text_scale, column_widths);
        D_001D859C_sda = 0.53f;
        if (text_scale > 1.0f) {
            text_scale = 1.0f;
        }
                text_height = text_scale;
        params.f18 = text_height;
        params.a34[0] = column_widths[0];
        params.a34[1] = column_widths[1];
        func_L39_005E7E30(func_003B9BD0(context), &params);
        setFrame_005EA240(func_003B9BD0(context), 0.5f, 0.815506f, 0.09f, 0.0425f, 0.35f);
        func_003BA4E0(func_003B9BD0(context), 1, 0.023f, 0.00666f, 0.03f);
        func_003BABD0(func_003B9BD0(context), list_x, list_y, 0.815506f, list_height);
        func_003BA358(func_003B9BD0(context), 0, 1, 3);
        func_003BA358(func_003B9BD0(context), 1, 2, 3);
        func_L01_00498F18(func_003B9BD0(context), 0, 1);
        func_L01_00498F18(func_003B9BD0(context), 1, 1);
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 0), D_L39_00243D48, func_00381FF0(0x15E3));
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 1), D_L39_00243D50, func_00381FF0(0x191));
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 2), D_L39_00243D50, func_00381FF0(0x190));
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 3), D_L39_00243D50, func_00381FF0(0x23C));
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 0, 4), D_L39_00243D50, func_00381FF0(0x18F));
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 0), D_L39_00243D48, func_00381FF0(0x1359));
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 1), D_L39_00243D48, func_00381FF0(0x192));
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 2), D_L39_00243D48, func_00381FF0(0x192));
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 3), D_L39_00243D58);
        func_00120048(func_L39_005E7FF8(func_003B9BD0(context), 1, 4), D_L39_00243D48, func_00381FF0(0x176));
        if (*D_L39_00241120 >= 2) {
            text_height += text_height;
        }
        func_L39_005E8F98(func_003B9BD0(context), 0, 1, text_scale, text_height);
        func_L39_005E8F98(func_003B9BD0(context), 0, 2, text_scale, text_height);
        func_L39_005E8F98(func_003B9BD0(context), 0, 3, text_scale, text_height);
        func_L39_005E8F98(func_003B9BD0(context), 0, 4, text_scale, text_height);
        func_L39_005E8F98(func_003B9BD0(context), 0, 5, text_scale, text_height);
        func_L39_005E8F98(func_003B9BD0(context), 1, 1, text_scale, text_height);
        func_L39_005E8F98(func_003B9BD0(context), 1, 2, text_scale, text_height);
        func_L39_005E8F98(func_003B9BD0(context), 1, 3, text_scale, text_height);
        func_L39_005E8F98(func_003B9BD0(context), 1, 4, text_scale, text_height);
        func_L39_005E8F98(func_003B9BD0(context), 1, 5, text_scale, text_height);
    }
}
/* localdecomp:end func_L39_005EA240 */
