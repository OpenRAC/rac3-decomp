#include "common.h"

/* declared by functions of L39_005E6B08.c, which this file was cut from */
typedef struct { s32 f0; u8 f4; u8 pad5[3]; void (*f8)(void); s32 fC; } S_005E6B08;
extern S_005E6B08 D_001D8478_sda[] __attribute__((section(".sdata")));
extern s32 func_L01_00517688(void);
extern s32 func_003B9BD0(s32);

/* localdecomp:start func_L39_005E6D80 */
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
} S_005E6D80;

__asm__(".extern D_001D8478_sda, 4");
__asm__(".extern D_001D846C_sda, 4");
__asm__(".extern D_001D8468_sda, 4");
__asm__(".extern D_001D84BC_sda, 4");
__asm__(".extern D_001D84C0_sda, 4");
extern s32 D_001D846C_sda;
extern s32 D_001D8468_sda;
extern f32 D_001D84BC_sda;
extern f32 D_001D84C0_sda;
extern s32 *D_L39_00241120;
extern char D_L39_00243BD8[];

/* Sets up the option list of the menu for one to four players: lays out the list and its
   highlight according to the number of local players and writes each option's text and enabled
   state into its row. */
void func_L39_005E6D80(void) {
    extern void *func_L39_005E3A40(s32);
    extern s32 func_L39_005E7E30(void *, void *);
    extern void func_003BABB0(void *, f32, f32, f32, f32, f32, s32);
    extern void func_003BABD0(void *, f32, f32, f32, f32);
    extern void func_003BA4E0(void *, s32, f32, f32, f32);
    extern void func_L01_00498F18(void *, s32, s32);
    extern char *func_L39_005E7FF8(void *, s32, s32);
    extern s32 func_00381FF0(s32);
    extern s32 func_00120048(char *, char *, ...);
    extern void func_L39_005E8058(void *, s32, s32);
    extern void func_L39_005E8F98(void *, s32, s32, f32, f32);
    S_005E6D80 params;
    s32 context = 0;
    s32 option_count = 0;
    s32 row = 0;
    s32 player;
    s32 option;
    s32 disabled;
    f32 list_x;
    f32 list_y;
    f32 list_width;
    f32 list_height;
    char *cell_text;

    switch (func_L01_00517688()) {
    case 0:
        context = 0;
        break;
    case 1:
        context = 1;
        break;
    case 2:
        context = 2;
        break;
    case 3:
        context = 3;
        break;
    }
    D_001D8468_sda = -1;
    D_001D846C_sda = -1;
    while (D_001D8478_sda[option_count].f0 > 0) {
        switch (D_001D8478_sda[option_count].f0) {
        case 0x18E:
            D_001D8468_sda = option_count;
            break;
        case 0x148:
            D_001D846C_sda = option_count;
            break;
        }
        option_count++;
    }
    player = func_L01_00517688();
    list_x = 0.500369f;
    list_y = 0.499706f;
    list_width = 0.814818f;
    list_height = 0.709469f;
    if (*D_L39_00241120 >= 3) {
        list_y = 0.0f;
        list_width = 0.804818f;
        list_height = 10.0f;
        switch (player) {
        case 0:
        case 2:
            list_x = 0.5f;
            break;
        case 1:
        case 3:
            list_x = 1.5f;
            break;
        }
    } else if (*D_L39_00241120 >= 2) {
        list_y = 0.0f;
        list_width = 0.804818f;
        list_height = 10.0f;
        switch (player) {
        case 0:
            list_x = 0.5f;
            break;
        case 1:
            list_x = 1.0f;
            break;
        }
    }
    D_001D84C0_sda = 0.139494f;
    params.f0 = 0x200;
    D_001D84BC_sda = 0.5f - (f32)(option_count - 1) * D_001D84C0_sda * 0.5f;
    params.cells = func_L39_005E3A40(player);
    params.visible_rows = option_count > 6 ? 6 : option_count;
    params.top_y = D_001D84BC_sda;
    params.row_height = D_001D84C0_sda;
    params.f8 = 0x14;
    params.fC = option_count;
    params.column_count = 1;
    params.f18 = 1.0f;
    params.a24[0] = 0.5f;
    params.a24[1] = 1.0f;
    params.a24[2] = 1.0f;
    params.a24[3] = 1.0f;
    params.a34[0] = 0.795206f;
    params.a34[1] = 0.0f;
    params.a34[2] = 0.0f;
    params.a34[3] = 0.0f;
    params.a44[0] = 0.0f;
    params.a44[1] = 0.0f;
    params.a44[2] = 0.0f;
    params.a44[3] = 0.0f;
    func_L39_005E7E30((void *)func_003B9BD0(context), &params);
    func_003BABB0((void *)func_003B9BD0(context), list_x, list_width, 0.045f, 0.0425f, 0.35f, 0);
    func_003BABD0((void *)func_003B9BD0(context), list_x, list_y, list_width, list_height);
    func_003BA4E0((void *)func_003B9BD0(context), 1, 0.033f, 0.00666f, 0.03f);
    func_L01_00498F18((void *)func_003B9BD0(context), 0, 1);
    for (option = 0; option < option_count; option++) {
        cell_text = func_L39_005E7FF8((void *)func_003B9BD0(context), 0, row);
        func_00120048(cell_text, D_L39_00243BD8, func_00381FF0(D_001D8478_sda[option].f0));
        disabled = D_001D8478_sda[option].f4 == 0;
        func_L39_005E8058((void *)func_003B9BD0(0), option, disabled);
        if (*D_L39_00241120 >= 2) {
            func_L39_005E8F98((void *)func_003B9BD0(context), 0, row + 1, 1.0f, 2.0f);
        }
        func_003BABB0((void *)func_003B9BD0(context), 0.5f, list_width, 0.09f, 0.0425f, 0.35f, 0);
        row++;
    }
}
/* localdecomp:end func_L39_005E6D80 */
