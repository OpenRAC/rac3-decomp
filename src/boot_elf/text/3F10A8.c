#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
/* --- end of declarations from other files --- */

/* declarations of 3EAB38.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern s32 D_001D9790[];
extern u8 D_001DAA09;
extern void *func_003EA0B0(HT_8 *, u32);
extern s32 D_001D9790_g;
extern void func_003EDF30();
extern u8 D_001DAA0A;
extern void *func_003EA130(HT_8 *, u32);
extern s32 D_001D9790_g;
extern u8 D_001DAA12;
extern void *func_003EA540(HT_8 *, u32);
extern s32 D_001D9790[];
extern s32 D_001D9790_g;
extern u8 D_001DAA14;
extern void *func_003EA640(HT_8 *, u32);
extern s32 D_001D9790_g;
extern void func_003EDE88(void *, s32, s32);
extern u8 D_001DAA0E;
extern void *func_003EA340(HT_8 *, u32);
extern s32 D_001D9790_g;
extern s32 func_003EDEB0();
extern u8 D_001DAA0F;
extern void *func_003EA3C0(HT_8 *, u32);
extern s32 D_001D9790_g;
extern void func_003EDEC0(void *, s32, s32);
extern s32 D_001D9790_g;
extern void func_003EDEF8();
extern u8 D_001DAA10;
extern void *func_003EA440(HT_8 *, u32);
extern s32 D_001D9790[];
typedef struct { u8 b[16]; } V16_func_003E5D08;
extern s32 D_001D9790_func_003E5D08;
extern V16_func_003E5D08 D_001D96C0_func_003E5D08;
extern u8 D_001DAA11;
extern void *func_003EA4C0(HT_8 *, u32);
extern s32 D_001D9790_g;
typedef struct {
    u8 pad0[4];
    s32 count;
    struct {
        u32 key;
        void *value;
    } entries[3];
} Table_003E5F00;
extern u8 D_001DAA15;
extern void *func_003EA6C0(void *, u32);
extern s32 D_001D97C0[];
extern void func_003EDF20(void *, f32, f32);
extern s32 D_001D97C0_g;
extern void func_003EDF30();
extern s32 D_001D97C0_g;
extern void func_003F0D80();
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
extern s32 D_001D97C0_003EBA28;
extern void func_003F0E00(void *, s32, s16, s16, s32);
extern u8 D_001DAA13;
extern void *func_003EA5C0(HT_8 *, u32);
extern s32 D_001D97C0[];
extern void func_003EDF48(void *, f32, f32);
extern s32 D_001D97C0_g;
extern void func_003F0D38(void *, s32);
extern s32 D_001D97C0_g;
extern void func_003EDE88(void *, s32, s32);
extern s32 D_001D97C0_g;
extern s32 func_003EDEB0();
extern s32 D_001D97C0_g;
extern void func_003EDEC0(void *, s32, s32);
extern s32 D_001D97C0_g;
extern void func_003EDEF8();
extern s32 D_001D97C0[];
typedef struct { u8 b[16]; } V16_003E6538;
extern s32 D_001D97C0_003EBE58;
extern V16_003E6538 D_001D96C0;
extern s32 D_001D97C0[];
extern void func_003F0E78(u8 *, s32, f32, f32);
typedef struct {
    u8 pad0[4];
    s32 count;
    struct { u32 key; void *value; } entries[3];
} Table_003E6680;
extern u8 D_001DAA0B;
extern void *func_003EA1B0(void *, u32);
extern s32 D_001D97C0[];
extern void func_003F0DE8(void *, f32);
extern s32 D_001DAA0C_003EC0D8;
typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;
extern s32 func_003EA238();
extern s32 D_001D97C0[];
extern void func_003F0E28(void *, f32);
extern s32 D_001D97C0[];
extern void func_003F0E78(u8 *, s32, f32, f32);
extern s32 D_001D97C0_g;
extern s32 func_003F0E40();
extern u8 D_001DAA19;
extern void *func_003EA8C8(HT_8 *, u32);
extern s32 D_001D97C0_g;
extern s32 func_003F0E58();
extern s32 D_001D97C0_g;
extern void func_003F1090(void *, s32);
extern s32 D_001D9760[];
extern s32 D_001D9760_g;
extern void func_003EDF30();
extern s32 D_001D9760[];
typedef struct V_3E6C80 { u8 pad[0x10]; s32 (*fn)(void *, s32); } V_3E6C80;
typedef struct { u8 pad[8]; V_3E6C80 *vt; } O_3E6C80;
extern s32 D_001D9760_003EC5A0;
extern void func_003EF640();
typedef struct S_3E6CE8 S_3E6CE8;
typedef struct { u8 pad[0x10]; s32 (*fn)(S_3E6CE8 *, s32); } V_3E6CE8;
struct S_3E6CE8 { u8 pad[8]; V_3E6CE8 *vt; u8 p2[0x4A-0xC]; s16 h4A; };
extern s32 D_001D9760_003EC608;
extern void func_003EF570();
extern s32 D_001D9760_g;
extern void func_003EDE88(void *, s32, s32);
extern s32 D_001D9760_g;
extern s32 func_003EDEB0();
extern s32 D_001D9760_g;
extern void func_003EDEC0(void *, s32, s32);
extern s32 D_001D9760_g;
extern void func_003EDEF8();
extern s32 D_001D9760[];
typedef struct { u8 b[16]; } V16_003E6F50;
extern s32 D_001D9760_003EC870;
extern V16_003E6F50 D_001D96C0_003EC870;
extern void func_003EF640(void *, s32, s32, s32, s32);
extern s32 D_001D9760_003EC948;
extern u8 D_001DAA16;
extern void *func_003EA748(HT_8 *, u32);
extern s32 D_001D9760[];
extern u8 D_001DAA0D;
extern void *func_003EA2C0(HT_8 *, u32);
extern s32 D_001D9730[];
extern s32 D_001D9730_g;
extern void func_003EDF30();
extern s32 D_001D9730[];
extern s32 D_001D9730_g;
extern s32 D_001D9730_g;
extern void func_003EDE88(void *, s32, s32);
extern s32 D_001D9730_g;
extern s32 func_003EDEB0();
extern s32 D_001D9730_g;
extern void func_003EDEC0(void *, s32, s32);
extern s32 D_001D9730_g;
extern void func_003EDEF8();
extern s32 D_001D9730[];
typedef struct { u8 b[16]; } V16_003E7638;
extern s32 D_001D9730_003ECF58;
extern V16_003E7638 D_001D96C0_003ECF58;
extern s32 D_001D9730[];
extern s32 D_001D97F0[];
extern s32 D_001D97F0_g;
extern void func_003EDF30();
extern s32 D_001D97F0[];
extern s32 D_001D97F0_g;
typedef struct { s32 pad[4]; s32 (*fn)(void *, s32); } V_3E7900;
typedef struct { s32 a, b; V_3E7900 *vt; u8 pad[0x34]; s32 c; s32 d; } S_3E7900;
extern s32 D_001D97F0_003ED220;
extern u8 D_001DAA17;
extern void *func_003EA7C8(HT_8 *, u32);
extern s32 D_001D97F0_g;
extern void func_003EDE88(void *, s32, s32);
extern s32 D_001D97F0_g;
extern s32 func_003EDEB0();
extern s32 D_001D97F0_g;
extern void func_003EDEC0(void *, s32, s32);
extern s32 D_001D97F0_g;
extern void func_003EDEF8();
extern s32 D_001D97F0[];
extern s32 D_001D97F0[];
typedef struct { u8 b[16]; } V16_003E7C90;
extern s32 D_001D97F0_003ED5B0;
extern V16_003E7C90 D_001D96C0_003ED5B0;
extern void func_003EE7C0(u8 *, f32, f32, f32, f32);
extern s32 D_001D9700[];
extern u8 D_001DAA18;
extern void *func_003EA848(HT_8 *, u32);
typedef struct S_3E7EC8 S_3E7EC8;
typedef struct { u8 pad[0x10]; s32 (*f10)(S_3E7EC8 *, s32); } V_3E7EC8;
struct S_3E7EC8 { u8 pad[8]; V_3E7EC8 *vt; };
extern s32 D_001D9700_003ED7E8;
extern s32 func_003EE158(S_3E7EC8 *a, s32 b);
typedef struct { s32 pad[4]; s32 (*fn)(void *, void *); } V_3E7F20;
typedef struct { s32 a, b; V_3E7F20 *vt; } S_3E7F20;
extern void *D_001D9700_003ED840[];
extern void func_003EE290();
extern u8 D_001DAA1A;
extern void *func_003EA948(HT_8 *, u32);
extern s32 D_001D9700_g;
extern void func_003EDE88(void *, s32, s32);
extern s32 D_001D9700_g;
extern s32 func_003EDEB0();
extern s32 D_001D9700_g;
extern void func_003EDEC0(void *, s32, s32);
extern s32 D_001D9700_g;
extern void func_003EDEF8();
extern s32 D_001D9700[];
extern s32 D_001D9700[];
extern void func_003EDF20(void *, f32, f32);
extern s32 D_001D9700_g;
extern void func_003EDF30();
extern s32 D_001D9700[];
extern void func_003EDF48(void *, f32, f32);
typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } O_3E8420;
extern u8 D_001D96D8[];
extern void **func_003E74A0();
extern void func_003EDE88(void *, s32, s32);
extern void func_003EDEC0(void *, s32, s32);
extern void func_003EDF20(void *, f32, f32);
extern void func_003EDF48(void *, f32, f32);
typedef struct V_3E8670 { u8 pad[0x14]; s32 (*fn)(void *, s32); } V_3E8670;
typedef struct { u8 pad[8]; V_3E8670 *vt; } O_3E8670;
extern s32 func_003EDEB0();
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } V_3E86C8;
typedef struct { u8 pad[8]; V_3E86C8 *vt; } S_3E86C8;
extern s32 func_003EDEB0();
extern void func_003E75D0(void);
extern void func_003E75F0(void);
extern s32 func_003EDEB0(void *, s32);
extern char D_001D9670[];
extern f32 D_001D9698;
extern f32 D_001D969C;
extern void func_003A98B8(s32, s32, s32, s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E8838;
typedef struct { s32 *e[16]; s32 pad[2]; s32 n; } O_003E8838;
typedef struct { u8 p0[0x2C]; O_003E8838 *x2C; } T_003E8838;
extern S_003E8838 D_001DA938_003EE158[];
extern s32 *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6730();
extern s32 D_001D96D0;
extern s32 func_003E74D0();
extern void func_003E74C0();
extern s32 func_003E74D0();
typedef struct { s32 a[0x12]; s32 x48; } S_E8;
typedef struct { u8 p[0x2C]; S_E8 *x2C; } T_E8;
typedef struct { s32 *arr[16]; s32 x40, x44, x48, x4C, x50, x54; f32 x58, x5C; } O_3E89F0;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; O_3E89F0 *x2C; } T_3E89F0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } VT_3E89F0;
extern u8 D_001D9708[8];
void **func_003E7078(s32 *, s32);
typedef struct { s32 *arr[16]; s32 x40; s32 x44; } O_3E8AD0;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; O_3E8AD0 *x2C; } T_3E8AD0;
typedef struct { u8 p0[4]; s32 f4; } S_3E8AD0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); s32 (*fC)(); } VT_3E8AD0;
extern u8 D_001D9708[8];
extern u8 D_001D9670_003EE3F0[8];
extern S_3E8AD0 D_001DA938_003EE3F0[];
extern s32 *func_003E6FC0();
extern s32 **func_003E7078_003EE3F0();
extern s32 func_003E74D0();
extern void func_003EE290();
typedef struct { u8 b[16]; } B16_3E8C40;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3E8C40;
extern s32 func_0011A264(void *, s32, s32);
typedef struct O_3E8EC8 O_3E8EC8F;
typedef struct { u8 p0[0x20]; void (*f20)(O_3E8EC8F *, s32, f32 *, s32); } V_3E8EC8;
typedef struct { s32 *tbl[1]; } L_3E8EC8;
typedef struct { u8 p0[0x48]; s32 f48; } L2_3E8EC8;
typedef struct O_3E8EC8 { u8 p0[8]; V_3E8EC8 *f8; u8 pC[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *f2C; } O_3E8EC8;
extern void func_003EE0A8();
extern s32 func_003EE548();
extern void func_003EE0F8(f32, f32, f32, f32);
extern void func_003EE038();
typedef struct { u8 b[16]; } B16_3E8FB0;
typedef struct { u8 p0[8]; s32 (**vt)(); } C_3E8FB0;
typedef struct { s32 *e[1]; u8 p0[0x40]; C_3E8FB0 *f44; s32 n; s32 p1; f32 f50, f54, f58, f5C; } S_3E8FB0;
typedef struct { u8 p0[0x2C]; S_3E8FB0 *f2C; } O_3E8FB0;
extern s32 func_003EDF90();
typedef struct { u8 b[16]; } B16_3E90C8;
typedef struct { s32 *e[1]; u8 p0[0x44]; s32 n; s32 p1; f32 f50, f54, f58, f5C; } S_3E90C8;
typedef struct { u8 p0[0x2C]; S_3E90C8 *f2C; } O_3E90C8;
extern void func_003EDFE8();
extern void func_003EDD40(void);
extern unsigned char D_001D9738[];
extern s32 D_001D9730_g;
extern s32 func_003EDF60(s32, s32);
extern s32 D_001D9730_g;
typedef struct { u8 b[16]; } B16_3E98B8;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3E98B8;
extern s32 func_0011A264(void *, s32, s32);
extern char D_001D9670[];
extern s32 func_003F2738();
extern void func_003EF570();
extern void func_003EF640(void *, s32, s32, s32, s32);
extern void func_003EDD40(void);
extern u8 D_001D9768[];
typedef struct S_003E9C50_obj S_003E9C50_obj;
typedef struct {
    u8 pad0[8];
    void (*f8)(S_003E9C50_obj *, s32);
    void (*fC)(S_003E9C50_obj *);
} S_003E9C50_vt;
struct S_003E9C50_obj { s32 f0; S_003E9C50_vt *vt; };
typedef struct {
    u8 pad0[0xC]; s32 fC; u8 pad10[0x38]; u16 f48; u8 pad4A[4]; s8 f4E; u8 pad4F; S_003E9C50_obj *f50;
} S_003E9C50;
extern s32 D_001D9760_g;
extern s32 func_003EDF60(s32, s32);
extern s32 D_001D9760_g;
typedef struct { s32 f0; s32 *vt4; } OB_3EA078;
typedef struct { u8 p0[8]; s32 f8; s32 fC; } PP_3EA078;
typedef struct { u8 pad0[0x20]; f32 f20, f24; s32 f28; f32 f2C; u8 pad1[0x8]; s32 f38; u8 pad2[0x14]; OB_3EA078 *f50; } O_3EA078;
extern f32 D_001D9698;
extern f32 D_001D969C;
extern s32 func_003EDEB0();
extern unsigned long func_0039B088(s32);
extern void func_0038B500(s32, s32, s32, s32, s32, s32, s32, s32, f32, unsigned long, unsigned long);
typedef struct { u8 b[16]; } B16_3EA648;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3EA648;
extern s32 func_0011A264(void *, s32, s32);
extern char D_001D9670[];
extern s32 func_003F2738();
extern void func_003EDD40(void);
extern u8 D_001D9798[];
extern char D_001D9670[];
extern s32 func_003F2738();
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s16 f18, f1A;
    s32 f1C;
    u8 f20;
    s16 f22;
    f32 f24, f28;
    s32 f2C, f30;
    u32 f34, f38;
    s32 f3C, f40, f44;
    u8 p48[2];
    u8 f4A;
    u8 p4B[0x56 - 0x4B];
    s16 f56;
    u8 p58;
    u8 f59, f5A;
} O_3EB180;
typedef struct { u8 p0[8]; void *f8; u8 pC[0x2C - 0xC]; O_3EB180 *f2C; u8 f30; s32 f34; } T_3EB180;
typedef struct { s32 f0; s32 f4; } S_3EB180;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } VT_3EB180;
extern u8 D_001D97C8;
extern S_3EB180 D_001DA938_003F0AC0[];
extern s32 *func_003E6FC0();
extern void *func_003EDD40_003F0AC0();
extern void **func_003E7078();
extern void func_003F0D38(void *, s32);
extern void func_003F0E78(u8 *, s32, f32, f32);
extern s32 func_003F0FA0(u8 *arg0, s32, s32);
extern void func_003F0E28(void *, f32);
extern void func_003F1090(void *, s32);
extern void func_003F0F28(u8 *p, s32 m, s32 on);
s32 *func_003E6FC0(s32 *);
void **func_003E7078(s32 *, s32);
void func_003F2738_003F0C98(void *);
extern u8 D_001D9670_003F0C98;
extern u8 D_001D97C8;
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003EB358;
extern S_001DA9B8_003EB358 D_001DA938[];
typedef struct { u8 pad[0x10]; s32 w10; u8 p2[0x48-0x14]; u16 h48; } Q_3EB440;
typedef struct { u8 pad[0x2C]; Q_3EB440 *q; u8 b30; u8 p3[3]; s32 w34; } S_3EB440;
extern void func_003F0D48();
void func_003F0F28_003F0FA0(void *, s32, s32);
extern void func_003EDF20(void *, f32, f32);

/* localdecomp:start func_003F10A8 */
typedef struct {
    u8 p00[0x10];
    s32 text;
    s32 cursor_text;
    s16 cursor_length;
    s16 cursor_index;
    u8 p1C[0xC];
    f32 scale;
    f32 cursor_x;
    f32 cursor_y;
    u32 color;
    u32 cursor_color;
    f32 scroll_x;
    f32 scroll_y;
    f32 line_height;
    u16 flags;
    u16 p4A;
    u16 start_delay;
    u16 p4E;
    f32 scroll_speed;
    u16 end_delay;
    u16 scroll_timer;
    u8 font;
    u8 scroll_state;
    u8 scrolled_once;
} P_3EB728;

typedef struct {
    u8 p00[0x20];
    void (*f20)(void *, s32, f32 *, s32);
} VT_3EB728;

typedef struct {
    u8 p00[8];
    VT_3EB728 *vt;
    u8 p0C[0x14];
    f32 shadow_x;
    f32 shadow_y;
    u32 shadow_color;
    P_3EB728 *box;
    u8 height_valid;
    u8 p31[3];
    f32 text_height;
} O_3EB728;

typedef struct {
    s16 y0, y1, x0, x1, tx, ty, w, h, line_height, flags, scroll_x, scroll_y_fraction, shadow_x, shadow_y;
} Desc_3EB728;

extern f32 D_001D9690;
extern f32 D_001D9694;
extern f32 D_001D9698;
extern f32 D_001D969C;
extern s32 D_001D55C4;
extern s32 D_003357E0[];
extern void func_0038E530(s32);
extern void func_003EE0A8(void *, f32 *);
extern void func_003F0F70(void *, s32 *, s32 *);
extern s32 func_003EDEB0(void *, s32);
extern void func_003915F0();
extern void func_003915D0();
extern void func_003910A8(void);
extern void func_00391088(void);
extern void func_003E7518(void);
extern long func_00389978(s32);

/* Prints the text box's cursor string into the rectangle, all given as screen fractions. Returns
   the drawn size and the position of the marked character through the out pointers. */
static __inline__ void TextA_3EB728(Desc_3EB728 *desc, f32 line_height, f32 text_y, f32 *out_width, f32 *out_cursor_x, unsigned long color, s32 length, s32 cursor_index, f32 left, f32 text_x, s32 text, f32 top, unsigned long cursor_color, f32 right, f32 scroll_x, f32 *out_height, f32 scroll_y, f32 *out_cursor_y, f32 bottom, f32 scale, s32 flags) {
    s32 cursor_x_pixels, cursor_y_pixels;
    f32 scroll_pixels;
    s32 scroll_whole;
    s32 scroll_fraction;
    cursor_x_pixels = 0;
    cursor_y_pixels = 0;
    desc->x0 = left * D_001D9698;
    desc->x1 = right * D_001D9698;
    desc->y0 = top * D_001D969C;
    desc->y1 = bottom * D_001D969C;
    desc->tx = text_x * D_001D9698;
    if (flags & 2) desc->ty = (top + (bottom - top) * 0.5f) * D_001D969C;
    else desc->ty = text_y * D_001D969C;
    scroll_pixels = scroll_y * D_001D969C;
    scroll_whole = scroll_pixels;
    desc->ty += scroll_whole;
    desc->h = 0;
    desc->w = 0;
    desc->flags = flags;
    scroll_fraction = (scroll_pixels - scroll_whole) * 16.0f;
    if (scroll_x != 0.0f || scroll_y != 0.0f) desc->flags = flags | 8;
    desc->scroll_y_fraction = scroll_fraction;
    desc->line_height = line_height * D_001D969C;
    desc->scroll_x = (s32)(scroll_x * D_001D9698) << 4;
    ((void (*)(void *, unsigned long, s32, s32, long, void *, s32, unsigned long, f32, s32 *, s32 *))func_003915F0)(desc, color, text, length, func_00389978(1), D_003357E0, cursor_index, cursor_color, scale, &cursor_x_pixels, &cursor_y_pixels);
    *out_width = desc->w;
    *out_height = desc->h;
    *out_cursor_x = (f32)cursor_x_pixels / D_001D9698 + D_001D9690;
    *out_cursor_y = (f32)cursor_y_pixels / D_001D969C + D_001D9694;
    func_003E7518();
}

/* Prints (or, with flag 4, probably only measures) the text box's string in the rectangle, with
   a shadow offset. All lengths are screen fractions; the drawn size comes back through out_width
   and out_height. */
static __inline__ void TextB_3EB728(Desc_3EB728 *desc, f32 text_x, f32 *out_width, f32 left, s32 flags, f32 shadow_x, f32 line_height, s32 text, f32 top, f32 right, f32 *out_height, unsigned long color, f32 bottom, f32 scroll_x, f32 shadow_y, f32 text_y, f32 scroll_y, unsigned long shadow_color, f32 scale) {
    f32 scroll_pixels;
    s32 scroll_whole;
    s32 scroll_fraction;
    desc->x0 = left * D_001D9698;
    desc->x1 = right * D_001D9698;
    desc->y0 = top * D_001D969C;
    desc->y1 = bottom * D_001D969C;
    desc->tx = text_x * D_001D9698;
    desc->shadow_x = shadow_x * D_001D9698;
    desc->shadow_y = shadow_y * D_001D9698;
    if (flags & 2) desc->ty = (top + (bottom - top) * 0.5f) * D_001D969C;
    else desc->ty = text_y * D_001D969C;
    scroll_pixels = scroll_y * D_001D969C;
    scroll_whole = scroll_pixels;
    desc->ty += scroll_whole;
    desc->h = 0;
    desc->w = 0;
    desc->flags = flags;
    scroll_fraction = (scroll_pixels - scroll_whole) * 16.0f;
    if (scroll_x != 0.0f || scroll_y != 0.0f) desc->flags = flags | 8;
    desc->scroll_y_fraction = scroll_fraction;
    desc->line_height = line_height * D_001D969C;
    desc->scroll_x = (s32)(scroll_x * D_001D9698) << 4;
    ((void (*)(void *, unsigned long, s32, s32, s32, s32, unsigned long, f32))func_003915D0)(desc, color, text, -1, 0, D_001D55C4, shadow_color, scale);
    *out_width = desc->w / D_001D9698;
    *out_height = desc->h / D_001D969C;
    func_003E7518();
}

/* Draws a text box element inside the parent rectangle, with its drop shadow. A string taller
   than the box is scrolled upwards: it waits, moves up, rests, and starts over. */
void func_003F10A8(O_3EB728 *element, s32 parent) {
    f32 bounds[4];
    Desc_3EB728 desc;
    s32 center_x;
    s32 center_y;
    f32 text_width;
    f32 text_height;
    f32 text_x;
    f32 top;
    f32 shadow_x;
    f32 shadow_y;
    s32 flags;
    P_3EB728 *p;

    if (element->box->text == 0 && element->box->cursor_text == 0) return;
    switch (element->box->font) {
    case 1:
        func_0038E530(1);
        break;
    case 2:
        func_0038E530(0);
        break;
    case 0:
    default:
        func_0038E530(0);
        break;
    }
    element->vt->f20(element, parent, bounds, 1);
    func_003EE0A8(element, bounds);
    {
        f32 dx;
        dx = bounds[2] - bounds[0];
        text_x = bounds[0];
        if (element->box->flags & 1) text_x += dx * 0.5f;
    }
    top = bounds[1];
    text_width = 0.0f;
    text_height = 0.0f;
    func_003F0F70(element, &center_x, &center_y);
    flags = center_x == 1;
    if (center_y == 1) flags |= 2;
    if (func_003EDEB0(element, 0x40)) flags |= 0x20;
    shadow_x = element->shadow_x;
    shadow_y = element->shadow_y;
    if (func_003EDEB0(element, 0x40)) {
        if (element->box->cursor_length == 0) goto check4;
        func_003910A8();
        {
        P_3EB728 *box = element->box;
        TextA_3EB728(&desc, box->line_height, top + shadow_y, &text_width, &box->cursor_x, element->shadow_color, box->cursor_length, box->cursor_index, bounds[0] + shadow_x, text_x + shadow_x, box->cursor_text, bounds[1] + shadow_y, element->shadow_color, bounds[2] + shadow_x, box->scroll_x, &text_height, box->scroll_y, &box->cursor_y, bounds[3] + shadow_y, box->scale, flags);
        }
        func_00391088();
    }
    p = element->box;
    if (p->cursor_length == 0) {
check4:
        if (element->box->flags & 4) {
            /* A first pass measures the text's height, to decide whether it has to scroll. */
            flags |= 4;
            TextB_3EB728(&desc, text_x, &text_width, bounds[0], flags, shadow_x, element->box->line_height, element->box->text, bounds[1], bounds[2], &text_height, element->box->color, bounds[3], element->box->scroll_x, shadow_y, top, element->box->scroll_y, element->shadow_color, element->box->scale);
            flags &= ~4;
            if (bounds[3] - bounds[1] < text_height) {
                switch (element->box->scroll_state) {
                case 0:
                    if (element->box->scrolled_once == 0 && (element->box->flags & 0x40)) element->box->scroll_y = (bounds[3] - bounds[1]) + 0.005f;
                    if ((s16)--element->box->scroll_timer > 0) break;
                    element->box->scroll_timer = 0;
                    element->box->scroll_state++;
                    if (element->box->scrolled_once != 0) {
                        f32 start_offset;
                        f32 next_offset;
                        if (element->box->flags & 0x40) start_offset = (bounds[3] - bounds[1]) + 0.005f;
                        else start_offset = element->box->scroll_y;
                        next_offset = 0.0f;
                        if (!(element->box->flags & 0x10)) next_offset = start_offset;
                        element->box->scroll_y = next_offset;
                    } else {
                        element->box->scrolled_once = 1;
                    }
                    /* fallthrough */
                case 1:
                    if (text_height + bounds[1] + element->box->scroll_y < bounds[1]) {
                        element->box->scroll_y = element->box->scroll_y - element->box->scroll_speed;
                        element->box->scroll_timer = element->box->end_delay;
                        element->box->scroll_state++;
                    } else {
                        element->box->scroll_y = element->box->scroll_y - element->box->scroll_speed;
                    }
                    break;
                case 2:
                    if ((s16)--element->box->scroll_timer > 0) break;
                    element->box->scroll_timer = element->box->start_delay;
                    element->box->scroll_state = 0;
                    {
                        f32 start_offset;
                        P_3EB728 *box = element->box;
                        if (!(box->flags & 0x10)) start_offset = (bounds[3] - bounds[1]) + 0.005f;
                        else start_offset = 0.0f;
                        box->scroll_y = start_offset;
                    }
                    break;
                }
            }
        }
        TextB_3EB728(&desc, text_x, &text_width, bounds[0], flags, shadow_x, element->box->line_height, element->box->text, bounds[1], bounds[2], &text_height, element->box->color, bounds[3], element->box->scroll_x, shadow_y, top, element->box->scroll_y, element->shadow_color, element->box->scale);
        element->height_valid = 1;
        element->text_height = text_height;

    } else {
        TextA_3EB728(&desc, p->line_height, top, &text_width, &p->cursor_x, p->color, p->cursor_length, p->cursor_index, bounds[0], text_x, p->cursor_text, bounds[1], p->cursor_color, bounds[2], p->scroll_x, &text_height, p->scroll_y, &p->cursor_y, bounds[3], p->scale, flags);
    }
}
/* localdecomp:end func_003F10A8 */
