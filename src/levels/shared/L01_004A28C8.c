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

/* localdecomp:start func_L01_004A28C8 */
typedef struct {
    u8 pad0[0xE];
    s16 fE;
} Row_004A28C8;
extern s32 D_L01_001D96C0;
__asm__(".extern D_L01_001D96C0, 4");
extern s32 D_L01_001D96C4;
__asm__(".extern D_L01_001D96C4, 4");
extern s32 D_L01_001D96C8;
__asm__(".extern D_L01_001D96C8, 4");
extern char D_L01_001D96D8[4];
__asm__(".extern D_L01_001D96D8, 4");
extern char D_L01_001D9710[8];
__asm__(".extern D_L01_001D9710, 8");
extern s32 D_L01_001E0D28;
__asm__(".extern D_L01_001E0D28, 4");
extern f32 D_L01_001E0D24;
__asm__(".extern D_L01_001E0D24, 4");
extern f32 D_L01_001DC0E8;
extern u16 D_001A8EC8[];
extern Row_004A28C8 *const D_L01_001DFCC0;
extern void func_0038E150(s32);
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C58(s32);
extern s32 func_00381F80(s32);
extern s32 func_00381FF0(s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_00516FD8(s32, s32);

/* Refreshes the selected help message: formats its number (newest is highest) and, when the
   selection changes, sets the text box, narrowed to make room if the message has a picture.
   Shows an empty box when there are no messages. */
void func_L01_004A28C8(void) {
    s32 number;
    s32 ones;
    s32 tens;
    s32 hundreds;

    func_0038E150(1);
    if (D_L01_001D96C0 != 0) {
        number = D_L01_001D96C0 - func_003B9C58(func_003B9BD0(0));
        D_L01_001D96C4 = number - 1;
        ones = number % 10;
        tens = number / 10 % 10;
        hundreds = number / 100 % 10;
        if (hundreds != 0) {
            D_L01_001D96D8[0] = hundreds + '0';
            D_L01_001D96D8[1] = tens + '0';
            D_L01_001D96D8[2] = ones + '0';
            D_L01_001D96D8[3] = 0;
        } else if (tens != 0) {
            D_L01_001D96D8[2] = 0;
            D_L01_001D96D8[0] = tens + '0';
            D_L01_001D96D8[1] = ones + '0';
        } else {
            D_L01_001D96D8[1] = 0;
            D_L01_001D96D8[0] = ones + '0';
        }
        if (D_L01_001D96C4 >= 0) {
            if (D_L01_001D96C8 != D_L01_001D96C4) {
                if (D_L01_001E0D28 == 0) {
                    D_L01_001E0D28 = 1;
                    D_L01_001E0D24 = 65.0f / D_L01_001DC0E8;
                }
                if ((*(Row_004A28C8 **)&D_L01_001DFCC0)[func_00381F80(D_001A8EC8[D_L01_001D96C4])].fE == 0x1DC
                    || (*(Row_004A28C8 **)&D_L01_001DFCC0)[func_00381F80(D_001A8EC8[D_L01_001D96C4])].fE == 0xB0E
                    || (*(Row_004A28C8 **)&D_L01_001DFCC0)[func_00381F80(D_001A8EC8[D_L01_001D96C4])].fE == 0x150E
                    || (*(Row_004A28C8 **)&D_L01_001DFCC0)[func_00381F80(D_001A8EC8[D_L01_001D96C4])].fE == 0x166A
                    || (*(Row_004A28C8 **)&D_L01_001DFCC0)[func_00381F80(D_001A8EC8[D_L01_001D96C4])].fE == 0x1736) {
                    func_L01_00516470(0x580003, D_L01_001E0D24 * 0.5f + 0.500369f, 0.337772f);
                    func_L01_00517538(0x580003, 0.775758f - D_L01_001E0D24, 0.356964f);
                } else {
                    func_L01_00516470(0x580003, 0.500369f, 0.337772f);
                    func_L01_00517538(0x580003, 0.775758f, 0.356964f);
                }
                func_L01_00516FD8(0x580003, func_00381FF0(D_001A8EC8[D_L01_001D96C4]));
            }
            D_L01_001D96C8 = D_L01_001D96C4;
        }
    } else {
        D_L01_001D96D8[0] = 0;
        func_L01_00516FD8(0x580003, (s32)D_L01_001D9710);
    }
}
/* localdecomp:end func_L01_004A28C8 */

/* localdecomp:start func_L01_004A2BE0 */
__asm__(".extern D_L01_001D96C0, 4");
typedef struct { s32 buffer_size; s32 cell_buffer; s32 parent_id; s32 row_count; s32 visible_rows; s32 column_count; f32 text_scale; f32 top_y; f32 row_spacing; f32 column_x[4]; f32 a34[4]; f32 a44[4]; } S_L01_004A2BE0;
extern s32 D_L01_001D96EC;
__asm__(".extern D_L01_001D96EC, 4");
extern f32 D_L01_001D9714;
__asm__(".extern D_L01_001D9714, 4");
extern f32 D_L01_001D9718;
__asm__(".extern D_L01_001D9718, 4");
extern char D_L01_001D9720[];
extern s32 D_001D55E8;
__asm__(".extern D_001D55E8, 16");
extern void *func_0011A264(void *, s32, s32);
extern s32 func_0011B2E8(char *, char *, ...);
extern s32 func_003B9C68();
extern void func_003BABB0(void *, f32, f32, f32, f32, f32, s32);
extern void func_003BABD0(void *, f32, f32, f32, f32);
extern void func_003BA4E0(void *, s32, f32, f32, f32);
extern void func_L01_00498F18(void *, s32, s32);
extern s32 func_003B9E30(void *, s32, s32);
extern void func_L01_004A32E0(s32, u8 *, f32, f32);

/* Creates the help log's list with one line per seen message, newest first, each holding the
   message text shortened to fit. Does nothing when none have been seen. */
void func_L01_004A2BE0(void) {
    u8 line_text[0x40];
    S_L01_004A2BE0 desc;
    s32 i;
    s32 message_count;
    s32 saved_font;
    func_0011A264(line_text, 0, 0x40);
    D_L01_001D96C0 = 0;
    for (i = 0; i < 0x190; i++) {
        if (D_001A8EC8[i] != 0) {
            D_L01_001D96C0++;
        }
    }
    message_count = D_L01_001D96C0;
    if (message_count == 0) {
        return;
    }
    desc.buffer_size = 0x4F000;
    desc.cell_buffer = D_L01_001D96EC;
    desc.parent_id = 0x14;
    desc.row_count = message_count;
    desc.visible_rows = message_count < 7 ? message_count : 6;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.top_y = D_L01_001D9714;
    desc.row_spacing = D_L01_001D9718;
    desc.column_x[0] = 0.5f;
    desc.column_x[1] = 1.0f;
    desc.column_x[2] = 1.0f;
    desc.column_x[3] = 1.0f;
    desc.a34[0] = 0.79520601f;
    desc.a34[1] = 0.0f;
    desc.a34[2] = 0.0f;
    desc.a34[3] = 0.0f;
    desc.a44[0] = 0.0f;
    desc.a44[1] = 0.0f;
    desc.a44[2] = 0.0f;
    desc.a44[3] = 0.0f;
    func_003B9C68(func_003B9BD0(0), &desc);
    func_003BABB0(func_003B9BD0(0), 0.5f, 0.816536009f, 0.0450000018f, 0.0425000004f, 0.349999994f, 0);
    func_003BABD0(func_003B9BD0(0), 0.500369012f, 0.700703025f, 0.816536009f, 0.312705994f);
    func_003BA4E0(func_003B9BD0(0), 1, 0.0264999997f, 0.00665999996f, 0.0299999993f);
    func_L01_00498F18(func_003B9BD0(0), 0, 1);
    saved_font = D_001D55E8;
    func_0038E150(1);
    for (i = 0; i < D_L01_001D96C0; i++) {
        func_L01_004A32E0(D_001A8EC8[i], line_text, desc.text_scale, desc.a34[0] - 0.00999999978f);
        func_0011B2E8((char *)func_003B9E30(func_003B9BD0(0), 0, D_L01_001D96C0 - i - 1), D_L01_001D9720, (char *)line_text);
    }
    func_0038E150(saved_font);
}
/* localdecomp:end func_L01_004A2BE0 */

/* localdecomp:start func_L01_004A2E88 */
typedef struct { s32 a, b; } Row2_004A2E88;
typedef struct { u8 p0[0x6188]; s32 a, b; } RowB_004A2E88;
typedef struct { u8 p0[0x4954]; s32 f4954; u8 p1[0x6188 - 0x4958]; Row2_004A2E88 f6188[1]; } Big_004A2E88;
typedef struct { u8 p0[0x2C]; s32 f2C; } Tab_004A2E88;
extern s32 D_L01_001D96F0;
__asm__(".extern D_L01_001D96F0, 4");
extern u32 *D_L01_001D96E8;
__asm__(".extern D_L01_001D96E8, 4");
extern Row_004A28C8 *D_L01_001D96CC;
__asm__(".extern D_L01_001D96CC, 4");
extern s32 D_L01_001D96D0;
__asm__(".extern D_L01_001D96D0, 4");
extern s16 D_001CCFD4[];
extern u8 D_00143A07[];
extern Big_004A2E88 D_00160C40;
extern Tab_004A2E88 D_L01_002E5F30;
extern s32 func_003A26F0(u32 *, s32, s32);
extern void func_L01_004A2FC0(void);


/* Loads the help log's text table (probably the one for the current language) in steps: starts
   the disc read, then relocates the string pointers and swaps the table in as the active text
   table, then builds the interface. Returns 1 while loading, 0 once ready. */
s32 func_L01_004A2E88(void) {
    u32 *table;
    u32 *words;
    s32 i;
    s32 entry_count;
    s32 next_step;
    switch (D_L01_001D96F0) {
    case 0:
        if (D_001CCFD4[0] != 0) {
            return 1;
        }
        {
            next_step = func_003A26F0(D_L01_001D96E8, D_00160C40.f6188[D_00143A07[0]].a + D_00160C40.f4954, D_00160C40.f6188[D_00143A07[0]].b);
            if (next_step != 0) {
                next_step = 1;
            } else {
                next_step = 4;
            }
        }
        goto set;
    case 1:
        if (D_001CCFD4[0] != 0) {
            return 1;
        }
        table = D_L01_001D96E8;
        entry_count = *table >> 4;
        D_L01_001D96CC = D_L01_001DFCC0;
        D_L01_001D96D0 = D_L01_002E5F30.f2C;
        *(Row_004A28C8 **)&D_L01_001DFCC0 = (Row_004A28C8 *)table;
        D_L01_002E5F30.f2C = entry_count;
        words = table;
        for (i = 0; i < D_L01_002E5F30.f2C; i++) {
            words[i * 4] += (u32)D_L01_001DFCC0;
        }
        next_step = 2;
    set:
        D_L01_001D96F0 = next_step;
        return 1;
    case 2:
        func_L01_004A2FC0();
        D_L01_001D96F0 = 3;
        return 0;
    case 3:
    case 4:
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L01_004A2E88 */

/* localdecomp:start func_L01_004A2FC0 */
__asm__(".extern D_L01_001D96C0, 4");
__asm__(".extern D_L01_001D96C4, 4");
extern f32 D_L01_001DC0EC;
__asm__(".extern D_L01_001DC0EC, 16");
extern u8 D_L01_001D96D8_004A2FC0[8];
__asm__(".extern D_L01_001D96D8_004A2FC0, 8");
extern u8 D_L01_001D9728[8];
__asm__(".extern D_L01_001D9728, 8");
extern u8 D_L01_002EDB38[];
extern void func_L01_004A2840_004A2FC0(void);
extern void func_L01_004A2560(void *);
extern s32 func_0038E548(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003B9298(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 func_L01_00516818(s32, f32);
extern s32 func_003E7AC8(s32, s32);
extern s32 func_L01_00516728(s32, f32, f32);
extern s32 func_L01_00517BF8(s32, s32, s32, s32, s32, s32);
extern s32 func_L01_00517DB8(s32, s32, s32, f32);
extern s32 func_L01_00516D60(s32, s32);
extern s32 func_003E8348(s32, s32);
extern s32 func_003E7F20(s32, s32);

/* Builds the help log's interface: the frame titled with text 0x1CF, the layout, the message
   text box and the list of seen messages, with the newest one shown. */
void func_L01_004A2FC0(void) {
    s32 title_shrunk;
    s32 newest;
    f32 max_title_width;
    f32 title_scale;
    f32 min_title_width;
    f32 max_frame_width;
    f32 min_frame_width;
    f32 title_width;
    f32 frame_width;
    title_shrunk = 0;
    func_L01_004A2840_004A2FC0();
    max_title_width = 0.49000001f;
    title_scale = 0.0f;
    func_0038E150(0);
    min_frame_width = 6.0f;
    min_title_width = title_scale;
    max_frame_width = 11.0f;
    title_width = (f32)func_0038E548(func_00381FF0(0x1CF), -1, 1.20000005f) / D_L01_001DC0E8;
    if (max_title_width < title_width) {
        title_shrunk = 1;
        title_scale = 0.588000059f / title_width;
        title_width = max_title_width;
    }
    frame_width = func_003C4088(min_frame_width, max_frame_width, (title_width - min_title_width) / max_title_width);
    if (max_frame_width < frame_width) {
        frame_width = max_frame_width;
    } else if (frame_width < min_frame_width) {
        frame_width = min_frame_width;
    }
    func_003B9298(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, func_00381FF0(0x1CF), 0xD0006, 0x124, 0xD0007, 0xCD5, frame_width);
    func_L01_00516FD8(0xD0006, D_L01_001D9728);
    if (title_shrunk != 0) {
        func_L01_00517538(0xD0005, title_scale, title_scale);
    }
    func_L01_004A2560(D_L01_002EDB38);
    func_L01_00516FD8(0x580004, (void *)func_00381FF0(0x1CF));
    func_L01_00516FD8(0x580005, D_L01_001D96D8_004A2FC0);
    func_L01_00516B90(0x580004, 3, 3);
    func_L01_00516B90(0x580005, 3, 3);
    func_L01_00516818(0x580003, 1.0f);
    func_003E7AC8(0x580003, 1);
    func_L01_00516728(0x580003, 2.0f / D_L01_001DC0E8, 2.0f / D_L01_001DC0EC);
    func_L01_00517BF8(0x580003, 1, 1, 1, 0, 0);
    func_L01_00517DB8(0x580003, 0xB4, 0, 0.000500000024f);
    func_L01_00516D60(0x580003, 1);
    func_003E8348(0x11, 0x580000);
    func_003E7F20(0x580003, 1);
    func_L01_004A2BE0();
    newest = D_L01_001D96C0 - 1;
    D_L01_001D96C4 = newest;
    func_L01_00516FD8(0x580003, (void *)func_00381FF0(D_001A8EC8[newest]));
}
/* localdecomp:end func_L01_004A2FC0 */
