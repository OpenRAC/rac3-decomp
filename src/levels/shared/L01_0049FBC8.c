#include "common.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} Type_004A3A90;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} S_func_0049A930;
typedef struct O_49A988 O_49A988;
typedef struct { u8 p0[0xC]; void (*fn)(O_49A988 *); } VT_49A988;
struct O_49A988 { s32 w0; VT_49A988 *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
typedef struct { u8 b[16]; } V16_48DCD8;
typedef struct {
    s32 v[12][3];
} S_236B80;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} E_49E5B8;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} Entry_4A0270;
typedef struct {
    s32 count;
    Entry_4A0270 entries[1];
} Table_4A0270;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} S_2EC760_0049E648;

/* localdecomp:start func_L01_0049FBC8 */
typedef struct {
    u8 pad0[0x14];
    s32 a[3][4];
    s32 b[3][4];
    s32 c[3][4];
} S_143950_0049FBC8;

extern s32 *func_003B9BD0(s32);
extern s32 func_003B9C58(s32 *);
extern s32 func_003A5348(s32, s32, s32);
extern void func_L01_004A0300_0049FBC8(void);
extern u8 D_001A71C4[];
extern s32 D_L01_002ED730_0049FBC8[][4][3];
extern s32 D_L01_001E0CD0_0049FBC8[2];
extern s32 D_L01_001D9570_0049FBC8;
__asm__(".extern D_L01_001D9570_0049FBC8, 4");
extern S_143950_0049FBC8 D_00143950;
extern s32 D_00143A10[][8];
extern s32 D_00143A70[][8];
extern s32 D_00143AD0[][8];

/* Changes the selected options row: steps its value forward, wrapping within its range (not for
   row 3, nor row 0 while D_001A71C4 is 1), then writes all values back to the settings (camera
   setting, camera invert and speed, and the two other toggles). */
void func_L01_0049FBC8(void) {
    s32 i;
    s32 row;
    s32 camera_setting;

    i = 0;
    row = func_003B9C58(func_003B9BD0(0));
    func_003A5348(3, 0, 0);
    if ((D_001A71C4[0] != 1 || row != 0) && row != 3) {
        D_L01_002ED730_0049FBC8[row][0][0]++;
        if (D_L01_002ED730_0049FBC8[row][0][2] < D_L01_002ED730_0049FBC8[row][0][0]) {
            D_L01_002ED730_0049FBC8[row][0][0] = D_L01_002ED730_0049FBC8[row][0][1];
        }
    }
    /* Rows store {value, first value, last value}; control scheme values 1 and 2 map to camera
       settings 2 and 1. */
    switch (D_L01_002ED730_0049FBC8[0][i][0]) {
    case 0:
        D_L01_001E0CD0_0049FBC8[i] = 0;
        break;
    case 1:
        D_L01_001E0CD0_0049FBC8[i] = 2;
        break;
    case 2:
        D_L01_001E0CD0_0049FBC8[i] = 1;
        break;
    }
    if (row == 0) {
        func_L01_004A0300_0049FBC8();
    }
    camera_setting = D_L01_001E0CD0_0049FBC8[i];
    D_00143950.a[camera_setting][i] = D_L01_002ED730_0049FBC8[1][i][0];
    D_00143950.b[camera_setting][i] = D_L01_002ED730_0049FBC8[2][i][0];
    ((u8 *)&D_00143950)[D_L01_001D9570_0049FBC8 + 0xAE] = D_L01_002ED730_0049FBC8[4][i][0];
    ((u8 *)&D_00143950)[0xB6] = D_L01_002ED730_0049FBC8[5][i][0];
    D_00143A10[camera_setting][0] = D_00143950.a[camera_setting][i];
    D_00143A70[camera_setting][0] = D_00143950.b[camera_setting][i];
    D_00143AD0[camera_setting][0] = D_00143950.c[camera_setting][i];
}
/* localdecomp:end func_L01_0049FBC8 */

/* localdecomp:start func_L01_0049FDF0 */
typedef struct { s32 buffer_size; s32 cell_buffer; s32 parent_id; s32 row_count; s32 visible_rows; s32 column_count; f32 text_scale; f32 top_y; f32 row_spacing; f32 column_x[4]; f32 a34[4]; f32 a44[4]; } S_L01_0049FDF0;
extern f32 D_L01_001D9578;
extern f32 D_L01_001D957C;
extern f32 D_L01_001D9580;
extern f32 D_L01_001D9584;
extern f32 D_L01_001D9588;
__asm__(".extern D_L01_001D9578, 4");
__asm__(".extern D_L01_001D957C, 4");
__asm__(".extern D_L01_001D9580, 4");
__asm__(".extern D_L01_001D9584, 4");
__asm__(".extern D_L01_001D9588, 4");
extern char D_L01_001D9638[];
extern char D_L01_001D9640[];
extern char D_L01_001D9648[];
extern u8 D_001A71C4[];
extern s32 func_L01_0047DAE0(void);
extern s32 func_003BB118(s32);
extern s32 *func_003B9BD0(s32);
extern s32 func_003B9C68();
extern void func_003BABB0(void *, f32, f32, f32, f32, f32, s32);
extern void func_003BABD0(void *, f32, f32, f32, f32);
extern void func_003BA4E0(void *, s32, f32, f32, f32);
extern void func_003BA358();
extern void func_L01_00498F18(void *, s32, s32);
extern void func_L01_00498948(void *, s32, s32);
extern s32 func_003B9E30(void *, s32, s32);
extern s32 func_00381FF0(s32);
extern void func_11B2E8();

/* Creates the options list widget: six rows in two columns, with option names in the first
   column and initial values in the second. */
void func_L01_0049FDF0(void) {
    S_L01_0049FDF0 desc;
    desc.buffer_size = func_L01_0047DAE0();
    desc.cell_buffer = func_003BB118(1);
    desc.parent_id = 0x14;
    desc.row_count = 6;
    desc.visible_rows = 6;
    desc.column_count = 2;
    desc.text_scale = 1.0f;
    desc.top_y = D_L01_001D9578;
    desc.row_spacing = D_L01_001D957C;
    desc.column_x[0] = D_L01_001D9580;
    desc.column_x[1] = D_L01_001D9584;
    desc.column_x[2] = 1.0f;
    desc.column_x[3] = 1.0f;
    desc.a34[0] = D_L01_001D9588;
    desc.a34[1] = D_L01_001D9584 - D_L01_001D9580 - D_L01_001D9588;
    desc.a34[2] = 0.0f;
    desc.a34[3] = 0.0f;
    desc.a44[0] = 0.0f;
    desc.a44[1] = 0.0f;
    desc.a44[2] = 0.0f;
    desc.a44[3] = 0.0f;
    func_003B9C68(func_003B9BD0(0), &desc);
    func_003BABB0(func_003B9BD0(0), 0.5f, 0.815505981f, 0.0450000018f, 0.0425000004f, 0.349999994f, 0);
    func_003BA4E0(func_003B9BD0(0), 1, 0.023f, 0.00665999996f, 0.0299999993f);
    func_003BABD0(func_003B9BD0(0), 0.5f, 0.712166011f, 0.815505981f, 0.292499006f);
    func_003BA358(func_003B9BD0(0), 0, 1, 3);
    func_003BA358(func_003B9BD0(0), 1, 2, 3);
    func_L01_00498F18(func_003B9BD0(0), 0, 1);
    func_L01_00498F18(func_003B9BD0(0), 1, 1);
    if (D_001A71C4[0] == 1) {
        func_L01_00498948(func_003B9BD0(0), 0, 1);
    } else {
        func_L01_00498948(func_003B9BD0(0), 0, 0);
    }
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 0, 0), D_L01_001D9638, func_00381FF0(0x15E3));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 0, 1), D_L01_001D9640, func_00381FF0(0x191));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 0, 2), D_L01_001D9640, func_00381FF0(0x190));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 0, 3), D_L01_001D9640, func_00381FF0(0x23C));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 0, 4), D_L01_001D9640, func_00381FF0(0x18F));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 0, 5), D_L01_001D9638, func_00381FF0(0x507));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 1, 0), D_L01_001D9638, func_00381FF0(0x1359));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 1, 1), D_L01_001D9638, func_00381FF0(0x192));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 1, 2), D_L01_001D9638, func_00381FF0(0x192));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 1, 3), D_L01_001D9648);
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 1, 4), D_L01_001D9638, func_00381FF0(0x176));
    func_11B2E8(func_003B9E30(func_003B9BD0(0), 1, 5), D_L01_001D9638, func_00381FF0(0x176));
}
/* localdecomp:end func_L01_0049FDF0 */

/* localdecomp:start func_L01_004A02B8 */
extern S_func_0049A930 D_00160C40[];
extern s32 D_L01_001D9590;
__asm__(".extern D_L01_001D9590, 4");
extern void *func_003BB3A8(s32);
extern void *func_003B42F8(s32);
extern s32 func_003B4528(void *, s32, s32, s32, s32);

/* Takes a pooled buffer and gives it, with the level's disc table, to image loader 0. */
void func_L01_004A02B8(void) {
    D_L01_001D9590 = (s32)func_003BB3A8(0);
    func_003B4528(func_003B42F8(0), D_L01_001D9590, 0, D_00160C40->f4954, (s32)D_00160C40->f4B90);
}
/* localdecomp:end func_L01_004A02B8 */

/* localdecomp:start func_L01_004A0300 */
__asm__(".extern D_L01_001D9570_0049FBC8, 4");
typedef struct {
    u8 pad0[0x14];
    s32 a[3][4];
    s32 b[3][4];
    s32 c[3][4];
    u8 padA4[0xAE - 0xA4];
    u8 fAE[8];
    u8 fB6;
} S_143950_004A0300;
extern S_143950_004A0300 D_00143950_004A0300;

/* Loads the current settings for the active camera setting into the option rows' values; camera
   speed is banded into low (below 50), middle (below 88) and high. */
void func_L01_004A0300(void) {
    s32 i = 0;
    s32 camera_setting = D_L01_001E0CD0_0049FBC8[i];

    D_L01_002ED730_0049FBC8[1][i][0] = D_00143950_004A0300.a[camera_setting][i];
    D_L01_002ED730_0049FBC8[2][i][0] = D_00143950_004A0300.b[camera_setting][i];
    D_L01_001D9570_0049FBC8 = 0;
    if (D_00143950_004A0300.c[camera_setting][i] < 50) {
        D_L01_002ED730_0049FBC8[3][i][0] = 0;
    } else if (D_00143950_004A0300.c[camera_setting][i] < 88) {
        D_L01_002ED730_0049FBC8[3][i][0] = 1;
    } else {
        D_L01_002ED730_0049FBC8[3][i][0] = 2;
    }
    D_L01_002ED730_0049FBC8[4][i][0] = D_00143950_004A0300.fAE[D_L01_001D9570_0049FBC8];
    D_L01_002ED730_0049FBC8[5][i][0] = D_00143950_004A0300.fB6;
}
/* localdecomp:end func_L01_004A0300 */

/* localdecomp:start func_L01_004A03A8 */
extern s32 D_L01_001E0CC0[2];
extern u8 D_001439F4[];
extern void func_L01_00514508(s32);
extern void func_003BB468(s32);

/* Exit cleanup of the options menu: if the camera setting changed, stores and applies it; then
   shuts down image loader 0 and returns its buffer. */
void func_L01_004A03A8(void) {
    s32 camera_setting;
    O_49A988 *loader;

    if (D_L01_001E0CD0_0049FBC8[0] != D_L01_001E0CC0[0]) {
        camera_setting = 0;
        switch (D_L01_001E0CD0_0049FBC8[0]) {
        case 2: camera_setting = 2; break;
        case 1: camera_setting = 1; break;
        case 0: camera_setting = 0; break;
        }
        D_001439F4[0] = camera_setting;
        func_L01_00514508(camera_setting);
    }
    loader = (O_49A988 *)func_003B42F8(0);
    loader->vt->fn(loader);
    func_003BB468(D_L01_001D9590);
}
/* localdecomp:end func_L01_004A03A8 */

/* localdecomp:start func_L01_004A0430 */
extern u8 *D_001D52FC;
extern void func_L01_004A0F28(s32);
extern void func_L01_0049FBC8_004A0430(void *);
extern void func_L01_004AAD58(s32, s32, s32);
extern void *func_L01_004914D0_004A0430(s32);
extern void func_L01_00517748_004A0430(void *);
extern void func_L01_00516090_004A0430(void *);
/* Input handling of the options menu: left and right adjust the camera speed row, left, right or
   cross change the selected value, and triangle, select or start leaves the menu. */
void func_L01_004A0430(void *screen) {
    s32 pressed = *(s32 *)(D_001D52FC + 0x1C4);
    func_L01_004A0F28(pressed);
    if (pressed & 0xA040) {
        func_L01_0049FBC8_004A0430(screen);
    } else if (pressed & 0x910) {
        func_L01_004AAD58(4, 0, 0);
        func_L01_00517748_004A0430(func_L01_004914D0_004A0430(0));
        func_L01_00516090_004A0430(screen);
    }
}
/* localdecomp:end func_L01_004A0430 */

/* localdecomp:start func_L01_004A04B8 */
extern s32 D_L01_001D9574;
__asm__(".extern D_L01_001D9574, 4");
extern s32 D_L01_00236AB8_004A04B8[6][3];
extern s32 func_0011B2E8(char *, char *, ...);

/* Writes each option row's current value label into the list's second column; row 3, the camera
   speed slider, is skipped. */
void func_L01_004A04B8(void) {
    s32 row;
    s32 i = 0;

    for (row = 0; row < D_L01_001D9574; row++) {
        if (row == 2 && D_L01_001E0CD0_0049FBC8 == 0) {
            func_0011B2E8((char *)func_003B9E30(func_003B9BD0(0), 1, row), D_L01_001D9638, D_L01_00236AB8_004A04B8[row][D_L01_002ED730_0049FBC8[row][i][0] ? 0 : 1]);
        } else if (row != 3) {
            func_0011B2E8((char *)func_003B9E30(func_003B9BD0(0), 1, row), D_L01_001D9638, D_L01_00236AB8_004A04B8[row][D_L01_002ED730_0049FBC8[row][i][0]]);
        }
    }
}
/* localdecomp:end func_L01_004A04B8 */

/* localdecomp:start func_L01_004A0608 */

extern s32 D_L01_002ED730[];
extern S_236B80 D_L01_00236B00;

extern s32 func_L01_00516FD8(s32 id, s32 v);

/* Sets twelve texts, probably the button labels of a control diagram, for the selected control
   scheme. */
void func_L01_004A0608(void) {
    func_L01_00516FD8(0x54000A, D_L01_00236B00.v[0][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x54000E, D_L01_00236B00.v[1][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x540012, D_L01_00236B00.v[2][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x540016, D_L01_00236B00.v[3][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x54001A, D_L01_00236B00.v[4][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x54001E, D_L01_00236B00.v[5][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x540022, D_L01_00236B00.v[10][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x540026, D_L01_00236B00.v[11][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x54002A, D_L01_00236B00.v[8][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x54002E, D_L01_00236B00.v[7][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x540032, D_L01_00236B00.v[6][D_L01_002ED730[0]]);
    func_L01_00516FD8(0x540036, D_L01_00236B00.v[9][D_L01_002ED730[0]]);
}
/* localdecomp:end func_L01_004A0608 */

/* localdecomp:start func_L01_004A0788 */
typedef struct {
    s32 v[12][3];
} S_236B80_004A0788;

extern s32 func_00381FF0(s32);
extern s32 func_0011B2E8(char *, char *, ...);
extern s32 D_L01_00236AB8_004A0788[6][3];
extern S_236B80_004A0788 D_L01_00236B00_004A0788;
extern char D_L01_001D9650_004A0788[];
extern char D_L01_001D95A8_004A0788[8];
extern char D_L01_001D95B0_004A0788[8];
extern char D_L01_001D95D0_004A0788[8];
extern char D_L01_001D95F0_004A0788[8];
__asm__(".extern D_L01_001D95A8_004A0788, 8");
__asm__(".extern D_L01_001D95B0_004A0788, 8");
__asm__(".extern D_L01_001D95D0_004A0788, 8");
__asm__(".extern D_L01_001D95F0_004A0788, 8");

/* Fills the label tables: the three possible values of each option row and twelve texts
   (probably button labels) for each of the three control schemes. */
void func_L01_004A0788(void) {
    D_L01_00236AB8_004A0788[0][0] = (s32)func_00381FF0(0x1359);
    D_L01_00236AB8_004A0788[1][0] = (s32)func_00381FF0(0x192);
    D_L01_00236AB8_004A0788[2][0] = (s32)func_00381FF0(0x192);
    D_L01_00236AB8_004A0788[3][0] = (s32)func_00381FF0(0x23B);
    D_L01_00236AB8_004A0788[4][0] = (s32)func_00381FF0(0x176);
    D_L01_00236AB8_004A0788[5][0] = (s32)func_00381FF0(0x176);
    D_L01_00236AB8_004A0788[0][1] = (s32)func_00381FF0(0x1357);
    D_L01_00236AB8_004A0788[1][1] = (s32)func_00381FF0(0x193);
    D_L01_00236AB8_004A0788[2][1] = (s32)func_00381FF0(0x193);
    D_L01_00236AB8_004A0788[3][1] = (s32)func_00381FF0(0x23A);
    D_L01_00236AB8_004A0788[4][1] = (s32)func_00381FF0(0x175);
    D_L01_00236AB8_004A0788[5][1] = (s32)func_00381FF0(0x175);
    D_L01_00236AB8_004A0788[0][2] = (s32)func_00381FF0(0x1358);
    D_L01_00236AB8_004A0788[1][2] = (s32)func_00381FF0(0);
    D_L01_00236AB8_004A0788[2][2] = (s32)func_00381FF0(0);
    D_L01_00236AB8_004A0788[3][2] = (s32)func_00381FF0(0x239);
    D_L01_00236AB8_004A0788[4][2] = (s32)func_00381FF0(0);
    D_L01_00236AB8_004A0788[5][2] = (s32)func_00381FF0(0);
    func_0011B2E8(D_L01_001D95B0_004A0788, D_L01_001D9650_004A0788, 0x16, func_00381FF0(0x1826));
    func_0011B2E8(D_L01_001D95D0_004A0788, D_L01_001D9650_004A0788, 0x17, func_00381FF0(0x181D));
    D_L01_00236B00_004A0788.v[0][0] = (s32)func_00381FF0(0x180D);
    D_L01_00236B00_004A0788.v[1][0] = (s32)func_00381FF0(0x180A);
    D_L01_00236B00_004A0788.v[2][0] = (s32)D_L01_001D95F0_004A0788;
    D_L01_00236B00_004A0788.v[3][0] = (s32)func_00381FF0(0x180B);
    D_L01_00236B00_004A0788.v[4][0] = (s32)func_00381FF0(0x1809);
    D_L01_00236B00_004A0788.v[5][0] = (s32)func_00381FF0(0x181C);
    D_L01_00236B00_004A0788.v[6][0] = (s32)func_00381FF0(0x180E);
    D_L01_00236B00_004A0788.v[7][0] = (s32)func_00381FF0(0x194B);
    D_L01_00236B00_004A0788.v[8][0] = (s32)func_00381FF0(0x1810);
    D_L01_00236B00_004A0788.v[9][0] = (s32)func_00381FF0(0x1811);
    D_L01_00236B00_004A0788.v[10][0] = (s32)func_00381FF0(0x180C);
    D_L01_00236B00_004A0788.v[11][0] = (s32)func_00381FF0(0x8E6);
    D_L01_00236B00_004A0788.v[0][1] = (s32)func_00381FF0(0x1816);
    D_L01_00236B00_004A0788.v[1][1] = (s32)func_00381FF0(0x194B);
    D_L01_00236B00_004A0788.v[2][1] = (s32)D_L01_001D95A8_004A0788;
    D_L01_00236B00_004A0788.v[3][1] = (s32)func_00381FF0(0x1813);
    D_L01_00236B00_004A0788.v[4][1] = (s32)func_00381FF0(0x181E);
    D_L01_00236B00_004A0788.v[5][1] = (s32)func_00381FF0(0x181C);
    D_L01_00236B00_004A0788.v[6][1] = (s32)func_00381FF0(0x1816);
    D_L01_00236B00_004A0788.v[7][1] = (s32)func_00381FF0(0x194B);
    D_L01_00236B00_004A0788.v[8][1] = (s32)func_00381FF0(0x1818);
    D_L01_00236B00_004A0788.v[9][1] = (s32)func_00381FF0(0x1819);
    D_L01_00236B00_004A0788.v[10][1] = (s32)func_00381FF0(0x1815);
    D_L01_00236B00_004A0788.v[11][1] = (s32)func_00381FF0(0x8E6);
    D_L01_00236B00_004A0788.v[0][2] = (s32)func_00381FF0(0x1820);
    D_L01_00236B00_004A0788.v[1][2] = (s32)func_00381FF0(0x194B);
    D_L01_00236B00_004A0788.v[2][2] = (s32)D_L01_001D95B0_004A0788;
    D_L01_00236B00_004A0788.v[3][2] = (s32)D_L01_001D95D0_004A0788;
    D_L01_00236B00_004A0788.v[4][2] = (s32)func_00381FF0(0x181E);
    D_L01_00236B00_004A0788.v[5][2] = (s32)func_00381FF0(0x1825);
    D_L01_00236B00_004A0788.v[6][2] = (s32)func_00381FF0(0x1820);
    D_L01_00236B00_004A0788.v[7][2] = (s32)func_00381FF0(0x194B);
    D_L01_00236B00_004A0788.v[8][2] = (s32)func_00381FF0(0x1822);
    D_L01_00236B00_004A0788.v[9][2] = (s32)func_00381FF0(0x1823);
    D_L01_00236B00_004A0788.v[10][2] = (s32)func_00381FF0(0x181F);
    D_L01_00236B00_004A0788.v[11][2] = (s32)func_00381FF0(0x8E6);
}
/* localdecomp:end func_L01_004A0788 */

/* localdecomp:start func_L01_004A0A78 */
/* Does nothing. */
void func_L01_004A0A78(void) {

}
/* localdecomp:end func_L01_004A0A78 */

/* localdecomp:start func_L01_004A0A80 */
extern void func_L01_004A0AF8(s32);

/* Lays out the frames of all twelve button labels. */
void func_L01_004A0A80(void) {
    func_L01_004A0AF8(0);
    func_L01_004A0AF8(1);
    func_L01_004A0AF8(2);
    func_L01_004A0AF8(3);
    func_L01_004A0AF8(4);
    func_L01_004A0AF8(5);
    func_L01_004A0AF8(6);
    func_L01_004A0AF8(7);
    func_L01_004A0AF8(8);
    func_L01_004A0AF8(9);
    func_L01_004A0AF8(10);
    func_L01_004A0AF8(11);
}
/* localdecomp:end func_L01_004A0A80 */

/* localdecomp:start func_L01_004A0AF8 */
typedef struct {
    s32 v[12][3];
} S_236B80_004A0AF8;

extern s32 D_L01_002ED730_004A0AF8[];
extern S_236B80_004A0AF8 D_L01_00236B00_004A0AF8;
extern f32 D_L01_001DC0E8_004A0AF8;
extern s32 D_L01_001D95F8_004A0AF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D95F8_004A0AF8, 4");
extern s32 func_L01_00516558_004A0AF8(s32, f32 *, f32 *);
extern s32 func_L01_00516C78_004A0AF8(s32, s32 *, s32 *);
extern s32 func_003E7AC8(s32, s32);
extern s32 func_L01_00516470_004A0AF8(s32, f32, f32);
extern void func_L01_00517538_004A0AF8(s32, f32, f32);
extern void func_L01_00516B90_004A0AF8(s32, s32, s32);
extern void func_0038E150(s32);
extern s32 func_0038E548(f32, s32, s32);

/* Sizes and places the frame behind one button label from the measured text width and the
   label's alignment. Indices 2 and 3 share one frame around the two labels. */
void func_L01_004A0AF8(s32 label_index) {
    f32 text_width = 0.0f;
    f32 frame_x = 0.0f;
    f32 frame_y = 0.0f;
    f32 frame_height = 0.0f;
    s32 align_x, align_y;
    s32 element_id = D_L01_001D95F8_004A0AF8[label_index];
    f32 pad_x, pad_y, margin_x, text_height, shadow_x, margin_y;
    f32 second_width;
    f32 first_width;
    f32 frame_width;
    pad_x = 0.00800000038f;
    pad_y = 0.00240399991f;
    shadow_x = 0.00195299997f;
    margin_y = 0.00999999978f;
    margin_x = 0.0156239998f;
    text_height = 0.0384639986f;
    if ((u32)(label_index - 2) < 2) {
        f32 positions[4];
        positions[0] = 0.0f; positions[1] = 0.0f; positions[2] = 0.0f; positions[3] = 0.0f;
        func_L01_00516558_004A0AF8(0x540012, &positions[0], &positions[1]);
        func_L01_00516558_004A0AF8(0x540016, &positions[2], &positions[3]);
        align_x = 3;
        align_y = 3;
        func_0038E150(1);
        first_width = (f32)func_0038E548(1.0f, D_L01_00236B00_004A0AF8.v[2][D_L01_002ED730_004A0AF8[0]], -1) / D_L01_001DC0E8_004A0AF8;
        second_width = (f32)func_0038E548(1.0f, D_L01_00236B00_004A0AF8.v[3][D_L01_002ED730_004A0AF8[0]], -1) / D_L01_001DC0E8_004A0AF8;
        text_width = (second_width < first_width) ? first_width : second_width;
        element_id = 0x540012;
        text_height = 0.0865439996f;
        frame_x = (positions[0] + positions[2]) * 0.5f;
        frame_y = (positions[1] + positions[3]) * 0.5f - pad_y;
        func_003E7AC8(0x540016, 0);
    } else {
        func_L01_00516558_004A0AF8(element_id, &frame_x, &frame_y);
        func_L01_00516C78_004A0AF8(element_id, &align_x, &align_y);
        func_0038E150(1);
        text_width = (f32)func_0038E548(1.0f, D_L01_00236B00_004A0AF8.v[label_index][D_L01_002ED730_004A0AF8[0]], -1) / D_L01_001DC0E8_004A0AF8;
    }
    frame_height = text_height + margin_y;
    frame_y = frame_y - pad_y;
    frame_width = (margin_x + pad_x) + text_width;
    switch (align_x) {
    case 1:
        frame_x += (frame_width - pad_x - margin_x) * 0.5f;
        break;
    case 2:
        frame_x -= (frame_width - pad_x - margin_x) * 0.5f;
        break;
    }
    switch (align_y) {
    case 1:
        frame_y += frame_height * 0.5f;
        break;
    case 2:
        frame_y -= frame_height * 0.5f;
        break;
    }
    func_003E7AC8(element_id, 0);
    func_L01_00516470_004A0AF8(element_id + 1, frame_x, frame_y);
    func_L01_00517538_004A0AF8(element_id + 1, frame_width, frame_height);
    func_L01_00516470_004A0AF8(element_id + 2, frame_x, frame_y);
    func_L01_00517538_004A0AF8(element_id + 2, frame_width - 0.00800000038f, frame_height - 0.00999999978f);
    func_L01_00516470_004A0AF8(element_id + 3, frame_x + shadow_x * 4.0f, frame_y + pad_y * 4.0f);
    func_L01_00517538_004A0AF8(element_id + 3, frame_width, frame_height);
    func_L01_00516B90_004A0AF8(element_id + 1, 3, 3);
    func_L01_00516B90_004A0AF8(element_id + 2, 3, 3);
    func_L01_00516B90_004A0AF8(element_id + 3, 3, 3);
}
/* localdecomp:end func_L01_004A0AF8 */

/* localdecomp:start func_L01_004A0F28 */
/* With the camera speed row selected, left and right change the speed of the active camera
   setting by 2, kept within 0 to 100. */
void func_L01_004A0F28(s32 pressed) {
    s32 i = 0;

    if (func_003B9C58(func_003B9BD0(0)) == 3) {
        if (pressed & 0x8000) {
            D_00143950.c[D_L01_001E0CD0_0049FBC8[i]][i] = (D_00143950.c[D_L01_001E0CD0_0049FBC8[i]][i] - 2 < 0) ? 0 : D_00143950.c[D_L01_001E0CD0_0049FBC8[i]][i] - 2;
            func_003A5348(3, 0, 0);
        } else if (pressed & 0x2000) {
            D_00143950.c[D_L01_001E0CD0_0049FBC8[i]][i] = (D_00143950.c[D_L01_001E0CD0_0049FBC8[i]][i] + 2 > 100) ? 100 : D_00143950.c[D_L01_001E0CD0_0049FBC8[i]][i] + 2;
            func_003A5348(3, 0, 0);
        }
        D_00143AD0[D_L01_001E0CD0_0049FBC8[i]][i] = D_00143950.c[D_L01_001E0CD0_0049FBC8[i]][i];
    }
}
/* localdecomp:end func_L01_004A0F28 */

/* localdecomp:start func_L01_004A1050 */
typedef struct {
    u8 pad0[0x14];
    s32 a[3][4];
    s32 b[3][4];
    s32 c[3][4];
} S_143950_0049FBC8_004A1050;

extern s32 D_L01_001E0CD0_0049FBC8[2];
extern S_143950_0049FBC8_004A1050 D_00143950_004A1050;
extern f32 D_L01_001D9580_004A1050;
__asm__(".extern D_L01_001D9580_004A1050, 4");
extern f32 D_L01_001D9584_004A1050;
__asm__(".extern D_L01_001D9584_004A1050, 4");
extern f32 D_L01_001D9588_004A1050;
__asm__(".extern D_L01_001D9588_004A1050, 4");
extern void func_L01_00516558_004A1050(s32, f32 *, f32 *);
extern s32 func_L01_00516470_004A1050(s32, f32, f32);

/* Places the slider knob according to the camera speed (0 to 100). */
void func_L01_004A1050(void) {
    f32 position[2];
    f32 fraction = (f32)D_00143950_004A1050.c[D_L01_001E0CD0_0049FBC8[0]][0] / 100.0f;
    f32 right_inset = 0.012f;
    f32 left_edge;

    position[1] = position[0] = 0.0f;
    func_L01_00516558_004A1050(0x54003D, &position[0], &position[1]);
    left_edge = D_L01_001D9580_004A1050 + D_L01_001D9588_004A1050;
    position[0] = left_edge + 0.007f + (D_L01_001D9584_004A1050 - left_edge - right_inset) * fraction;
    func_L01_00516470_004A1050(0x54003D, position[0], position[1]);
}
/* localdecomp:end func_L01_004A1050 */

LINKER_REMNANT("asm/levels", func_L01_004A1120);

/* localdecomp:start func_L01_004A1128 */
extern s32 func_L01_004A1128(void);

extern s32 func_003E6FA0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_L01_001E0CF8;
extern s32 D_L01_001E0CE0[2];
__asm__(".extern D_L01_001E0CF8, 4");
__asm__(".extern D_L01_001E0CE0, 8");
extern void func_L01_004A1180();
extern void func_L01_004A15B0();
extern void func_L01_004A1520();
extern void func_L01_004A15F0_004A1128(void);
extern void func_L01_004A1610_004A1128();
/* Returns the screen record of the menu titled with text 0x106, constructing it with its enter,
   exit, update, pre-draw and post-draw callbacks on first use. */
s32 func_L01_004A1128(void) {
    if (D_L01_001E0CF8 == 0) {
        func_003E6FA0(D_L01_001E0CE0, (s32)func_L01_004A1180, (s32)func_L01_004A15B0, (s32)func_L01_004A1520, (s32)func_L01_004A15F0_004A1128, (s32)func_L01_004A1610_004A1128);
        D_L01_001E0CF8 = 1;
    }
    return (s32)D_L01_001E0CE0;
}
/* localdecomp:end func_L01_004A1128 */

/* localdecomp:start func_L01_004A1180 */
typedef struct {
    s32 id;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 enabled;
    u8 pad15[3];
} Entry_004A1180;

extern Entry_004A1180 D_L01_002ED850[];
extern f32 D_L01_001DC0E8;
extern u8 D_L01_002ED898[];
extern s32 D_L01_001D9660;
extern s32 D_L01_001D965C;
extern s32 D_L01_001D9658;
__asm__(".extern D_L01_001D9660, 4");
__asm__(".extern D_L01_001D965C, 4");
__asm__(".extern D_L01_001D9658, 4");

extern void func_L01_004A1CA8(void);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003B9298(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E7F20(s32, s32);
extern s32 func_003E8A08(s32, s32, s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern void func_L01_004A1630(void *);
extern s32 func_L01_00518010(s32, s32);
extern s32 func_003E8898(s32, f32, f32);
extern s32 func_003E8348(s32, s32);
extern s32 func_003E8710(s32, s32);
extern void func_L01_004A1910(void);
extern void func_L01_004A1F78(void);
extern s32 func_L01_00516D60(s32, s32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_003E87B8(s32, s32, s32);
extern void func_L01_004A1E18(void);

/* Enter callback of the menu titled with text 0x106: sets up the image loader, builds the frame
   (shrinking a title that is too wide), side prompts and layout, computes which rows are
   unlocked, builds the list, selects the first unlocked row and shows it. */
void func_L01_004A1180(void) {
    s32 i = 0;
    s32 title_shrunk = 0;
    s32 first_enabled;
    f32 title_width;
    f32 frame_width;
    f32 title_scale = 0.0f;
    f32 min_title_width = 0.0f;
    f32 max_title_width = 0.49f;
    f32 min_frame_width = 6.0f;
    f32 max_frame_width = 11.0f;
    Entry_004A1180 *first_row;
    Entry_004A1180 *row;

    func_L01_004A1CA8();
    title_width = (f32)func_0038E548(1.2f, func_00381FF0(0x106), -1) / D_L01_001DC0E8;
    if (max_title_width < title_width) {
        title_scale = 0.588000059f / title_width;
        title_shrunk = 1;
        title_width = max_title_width;
    }
    title_width = (title_width - min_title_width) / (max_title_width - min_title_width);
    frame_width = func_003C4088(min_frame_width, max_frame_width, title_width);
    if (max_frame_width < frame_width) {
        frame_width = max_frame_width;
    } else if (frame_width < min_frame_width) {
        frame_width = min_frame_width;
    }
    func_003B9298(0x10, frame_width, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                  func_00381FF0(0x106), 0xD0006, 0x124, 0xD0007, 0xCD5);
    func_003E8FE8(0xD0009, func_00381FF0(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    func_003E7F20(0xD0009, 1);
    func_003E8FE8(0xD000A, func_00381FF0(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    func_003E7F20(0xD000A, 1);
    func_003E8A08(0xD000B, 0xD0009, 0xD000A);
    if (title_shrunk) {
        func_L01_00517538(0xD0005, title_scale, title_scale);
    }
    func_L01_004A1630(D_L01_002ED898);
    func_L01_00518010(0x570005, 1);
    func_003E8898(0x570005, 0.49f, 0.0f);
    func_003E8348(0x11, 0x570000);
    func_003E7F20(0x570006, 1);
    func_003E8710(0x570009, (s32)func_003B42F8(0));
    func_L01_004A1910();
    func_L01_004A1F78();
    D_L01_001D9660 = -1;
    first_row = &D_L01_002ED850[i];
    if (first_row->id) {
        first_enabled = -1;
        row = first_row;
        do {
            if (row->enabled) {
                first_enabled = i;
            }
            row++;
            i++;
        } while (row->id && first_enabled < 0);
        D_L01_001D9660 = first_enabled;
    }
    if (D_L01_001D9660 < 0 && D_L01_001D965C) {
        D_L01_001D9660 = 0;
    }
    func_L01_00516D60(0x570009, 0);
    func_L01_00517190(0x570009, 0);
    func_003E87B8(0x570009, 1, 8);
    D_L01_001D9658 = -1;
    func_L01_004A1E18();
}
/* localdecomp:end func_L01_004A1180 */

/* localdecomp:start func_L01_004A1520 */
extern void func_003BA4F8(void *, s32);
extern u8 *D_001D52FC;
extern void func_L01_004A1E18(void);
extern void func_L01_004A1D40(s32);
extern s32 func_L01_0047DAB0(void);
extern void func_L01_0047DAC8(void);
extern void func_L01_00516090_004A1520(s32);
extern u8 D_L01_001D672C;
__asm__(".extern D_L01_001D672C, 16");
extern s32 func_L01_0047EBE0(void);
extern void func_L01_00517748(s32);

/* Update callback of the menu titled with text 0x106: moves the list, refreshes the selected
   row, handles input and closes the screen when a close has been requested. */
void func_L01_004A1520(s32 screen) {
    func_003BA4F8(func_003B9BD0(0), *(s32 *)(D_001D52FC + 0x1C4));
    func_L01_004A1E18();
    func_L01_004A1D40(screen);
    if (func_L01_0047DAB0() != 0) {
        func_L01_0047DAC8();
        func_L01_00516090_004A1520(screen);
        if (D_L01_001D672C == 0) {
            func_L01_00517748(func_L01_0047EBE0());
        }
    }
}
/* localdecomp:end func_L01_004A1520 */

/* localdecomp:start func_L01_004A15B0 */
extern void func_L01_00517918(s32);
extern void func_L01_004A1D00(void);
extern void func_003A2750(s32);

/* Exit callback of the menu titled with text 0x106: frees its GUI slots and image loader, then
   waits for any pending disc read. */
void func_L01_004A15B0(void) {
    func_L01_00517918(16);
    func_L01_00517918(17);
    func_L01_00517918(20);
    func_L01_004A1D00();
    func_003A2750(1);
}
/* localdecomp:end func_L01_004A15B0 */

/* localdecomp:start func_L01_004A15F0 */
extern void func_L01_0047E4B8_004A15F0();

/* Pre-draw callback of the menu screen: calls the shared pause menu hook func_L01_0047E4B8,
   which is empty. */
void func_L01_004A15F0(void) {
    func_L01_0047E4B8_004A15F0();
}
/* localdecomp:end func_L01_004A15F0 */

/* localdecomp:start func_L01_004A1610 */
extern void func_L01_0047E520_004A1610();

/* Post-draw callback of the menu screen: calls the shared pause menu hook func_L01_0047E520. */
void func_L01_004A1610(void) {
    func_L01_0047E520_004A1610();
}
/* localdecomp:end func_L01_004A1610 */
