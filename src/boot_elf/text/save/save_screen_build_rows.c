#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003823D0(s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void *func_003B46B0(s32);
extern void *func_003B46B0();
extern s32 func_003823D0();
extern s32 func_003E7DD0(s32, s32);
extern s32 func_003E7DD0(s32 arg0, s32 arg1);
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern void func_00393340(s32);
extern void func_0039E9C0(s32);
extern void func_003BB5A8(s32);
extern s32 func_003BB760(s32);
extern s32 D_001D8AA0;
extern s32 D_001D8A9C;
extern s32 D_001D8AAC;
extern s32 D_001D8AB0;
extern s32 D_001D8AA4;
extern s32 D_001D8AA8;
extern u8 D_001D5BDC[];
extern u8 D_001D5BDC_003B6DB0[];
extern s32 func_003A5748(s32, s32, s32);
typedef struct { u8 on; u8 pad[7]; } F;
typedef struct { void (*fn)(); s32 pad; } T;
extern s32 D_001D8A18_003B6E78;
extern F D_001D8A48_003B6E78[1];
extern T D_001D8A4C[1];
typedef struct { s32 a[7]; } R;
extern R D_142430[];
extern void func_003B6C00();
extern void func_003B6CC8();
extern void func_003B6D28();
extern void func_003B6D68();
extern void func_003B6E50();

/* localdecomp:start func_003B6F48 */
__asm__(".extern D_001D8A68, 4");
__asm__(".extern D_001D8A6C, 4");
__asm__(".extern D_001D8A70, 4");
__asm__(".extern D_001D8A74, 4");
__asm__(".extern D_001D8A78, 4");
__asm__(".extern D_001D8A7C, 4");
__asm__(".extern D_001D8A80, 4");
__asm__(".extern D_001D8A84, 4");
__asm__(".extern D_001D8A88, 4");
__asm__(".extern D_001D8A8C, 4");
__asm__(".extern D_001D8A90, 4");
__asm__(".extern D_001D8A94, 4");
__asm__(".extern D_001D8A98, 4");
__asm__(".extern D_001D8AD0, 4");
__asm__(".extern D_001D8AD4, 4");
__asm__(".extern D_001D8AD8, 4");
__asm__(".extern D_001D8ADC, 4");
__asm__(".extern D_001D8AE0, 4");
__asm__(".extern D_001D8AC0, 8");
extern f32 D_001D8A68;
extern f32 D_001D8A6C;
extern f32 D_001D8A70;
extern f32 D_001D8A74;
extern f32 D_001D8A78;
extern f32 D_001D8A7C;
extern f32 D_001D8A80;
extern f32 D_001D8A84;
extern f32 D_001D8A88;
extern f32 D_001D8A8C;
extern f32 D_001D8A90;
extern f32 D_001D8A94;
extern f32 D_001D8A98;
extern f32 D_001D8AD0;
extern f32 D_001D8AD4;
extern f32 D_001D8AD8;
extern f32 D_001D8ADC;
extern f32 D_001D8AE0;
extern s32 D_001D8AC0[2];
extern void func_003BB538(void);
extern void func_003E9808();
extern s32 func_003BB4D0(u32);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E82D8(s32, s32);
extern s32 func_003E7E80(s32, s32);
extern s32 func_003E7CE0(s32, s32, s32);
extern s32 func_003E94F0_003B6F48(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E9020(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E8E10(s32, s32, s32, s32, s32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E8AC8(s32, s32);
extern s32 func_003E8700(s32, s32);

/* Builds the four save slot rows (name, date, play time, bolts, picture, panels and counter) and
   the selection highlight. */
void func_003B6F48(void) {
    s32 i;
    s32 row_id, name_id, counter_icon_id;
    s32 *counter_text;
    s32 text_offset;
    f32 row;
    s32 counter_text_id, no_picture_text_id, date_id, time_id, bolts_id, picture_id, panel_id, panel2_id, icon_id;
    f32 w;
    f32 h;
    f32 *highlight_x = &D_001D8A94;
    s32 r;

    func_003BB538();
    func_003E9808(0x4C003C);
    i = 0;
    counter_text = D_001D8AC0;
    text_offset = 0;
    for (; i < 4; i++) {
        row = i;
        row_id = 0x4C0034 + i;
        func_003E9808(row_id);
        name_id = 0x4C0010 + i;
        r = func_003BB4D0(0);
        func_003E93A0(name_id, r + text_offset, 0x8066CCFF, D_001D8A70, D_001D8A74 + D_001D8A6C + D_001D8A68 * row, 1.0f, 1.0f);
        func_003E82D8(name_id, 1);
        func_003E7E80(name_id, 1);
        counter_text_id = 0x4C0044 + i;
        func_003E93A0(counter_text_id, (s32)counter_text, 0x8066CCFF, 0.66f, D_001D8A8C + D_001D8A6C + D_001D8A68 * row, 1.0f, 1.0f);
        func_003E82D8(counter_text_id, 1);
        func_003E7E80(counter_text_id, 1);
        func_003E7DD0(counter_text_id, 0);
        func_003E7CE0(counter_text_id, 1, 3);
        counter_icon_id = 0x4C0048 + i;
        func_003E94F0_003B6F48(counter_icon_id, 0x706EC8FF, 0.638f, D_001D8A90 + D_001D8A68 * row, 0.033203f, 0.04086523f, 0xEAA6);
        func_003E7DD0(counter_icon_id, 0);
        no_picture_text_id = 0x4C0040 + i;
        r = func_003823D0(0x238);
        func_003E93A0(no_picture_text_id, r, 0x8066CCFF, 0.3475f, D_001D8A6C + 0.2195f + D_001D8A68 * row, 1.0f, 1.0f);
        func_003E82D8(no_picture_text_id, 1);
        func_003E7E80(no_picture_text_id, 1);
        func_003E7DD0(no_picture_text_id, 0);
        date_id = 0x4C0014 + i;
        r = func_003BB4D0(1);
        func_003E93A0(date_id, r + text_offset, 0x8066CCFF, D_001D8A78, D_001D8A7C + D_001D8A6C + D_001D8A68 * row, 1.0f, 1.0f);
        func_003E82D8(date_id, 1);
        func_003E7E80(date_id, 1);
        func_003E7CE0(date_id, 2, 3);
        time_id = 0x4C0018 + i;
        r = func_003BB4D0(2);
        func_003E93A0(time_id, r + text_offset, 0x8066CCFF, D_001D8A80, D_001D8A84 + D_001D8A6C + D_001D8A68 * row, 1.0f, 1.0f);
        func_003E82D8(time_id, 1);
        func_003E7E80(time_id, 1);
        func_003E7CE0(time_id, 2, 3);
        bolts_id = 0x4C001C + i;
        r = func_003BB4D0(3);
        func_003E93A0(bolts_id, r + text_offset, 0x8066CCFF, D_001D8A88, D_001D8A8C + D_001D8A6C + D_001D8A68 * row, 1.0f, 1.0f);
        func_003E82D8(bolts_id, 1);
        func_003E7E80(bolts_id, 1);
        func_003E7CE0(bolts_id, 2, 3);
        picture_id = 0x4C0008 + i;
        w = (D_001D8AD0 + D_001D8AD4) * 0.5f;
        h = D_001D8ADC - 0.007f;
        func_003E94F0_003B6F48(picture_id, 0, w, D_001D8A6C + D_001D8A98 + D_001D8A68 * row + 0.001953f, h, D_001D8AD8 - 0.012f - 0.001953f, 0);
        func_003E7BF0(picture_id, 0x8000, 1);
        panel_id = 0x4C0000 + i;
        func_003E9628(panel_id, 0x331465B7, w, D_001D8A6C + D_001D8A98 + D_001D8A68 * row, D_001D8ADC, D_001D8AD8, 0.0035f, 0.006f);
        panel2_id = 0x4C0004 + i;
        func_003E9628(panel2_id, 0x331465B7, 0.7618f, D_001D8A6C + D_001D8A98 + D_001D8A68 * row, D_001D8AE0, D_001D8AD8, 0.0035f, 0.006f);
        icon_id = 0x4C0020 + i;
        func_003E94F0_003B6F48(icon_id, 0x8066CCFF, 0.883907f, D_001D8A90 + D_001D8A68 * row, 0.033203f, 0.04086523f, 0);
        func_003E8200(icon_id, 0xED26);
        func_003E9020(row_id, name_id, date_id, time_id, bolts_id, picture_id, panel_id, panel2_id);
        func_003E8E10(row_id, icon_id, no_picture_text_id, counter_text_id, counter_icon_id);
        func_003E89E8(0x4C003C, row_id);
        if (i < 4) {
            func_003E8AC8(picture_id, (s32)func_003B46B0(i));
            func_003E8200(picture_id, 0);
        }
        counter_text++;
        text_offset += 0x20;
    }
    func_003E94F0_003B6F48(0x4C0038, 0x331465B7, *highlight_x, D_001D8A6C + D_001D8A98, 0.2925f, 0.16f, 0);
    func_003E89E8(0xD000B, 0x4C0038);
    func_003E8700(0x11, 0x4C003C);
}
/* localdecomp:end func_003B6F48 */
