#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003F0FA0(u8 *arg0, s32, s32);
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
extern void *func_003F0AC0();
extern void func_003F0D38(void *, s32);
extern void func_003F0E78(u8 *, s32, f32, f32);
extern void func_003F0E28(void *, f32);
extern void func_003F1090(void *, s32);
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
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
extern s32 D_001D97C0_003EBA28;
extern u8 D_001DAA13;
extern void *func_003EA5C0(HT_8 *, u32);
extern s32 D_001D97C0[];
extern void func_003EDF48(void *, f32, f32);
extern s32 D_001D97C0_g;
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
typedef struct {
    u8 pad0[4];
    s32 count;
    struct { u32 key; void *value; } entries[3];
} Table_003E6680;
extern u8 D_001DAA0B;
extern void *func_003EA1B0(void *, u32);
extern s32 D_001D97C0[];
extern s32 D_001DAA0C_003EC0D8;
typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;
extern s32 func_003EA238();
extern s32 D_001D97C0[];
extern s32 D_001D97C0[];
extern s32 D_001D97C0_g;
extern u8 D_001DAA19;
extern void *func_003EA8C8(HT_8 *, u32);
extern s32 D_001D97C0_g;
extern s32 D_001D97C0_g;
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

typedef struct {
    void *vt0; void *vt4; s32 (**vt)(); u8 pad0[0x4]; f32 f10, f14, f18, f1C, f20, f24; u32 f28; u8 pad2[0xC]; s32 f38; s32 f3C; u32 f40; u32 f44; u8 pad3[0x4]; u32 f4C; u32 f50; u8 pad4[0x8]; f32 f5C; f32 f60;
} O_3EAAD0;
extern f32 D_001D9698;
extern f32 D_001D969C;
extern f32 D_001D96B4;
extern s32 func_003EDEB0();
extern void func_003EE0A8();
extern void func_0038EBC8_003F0290(unsigned long, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
/* localdecomp:start func_003F05C8 */
typedef struct {
    u8 pad[0x10];
    f32 x, y, w, h, shadow_x, shadow_y;
    u8 pad28[0x3C - 0x28];
    s32 string;
    u8 pad40[8];
    f32 max_width, min_scale;
    u8 pad50[8];
    s32 alignment;
    f32 scale_x, scale_y;
} Text_003F05C8;
typedef struct { f32 x0, y0, x1, y1; } Rect_003F05C8;
extern f32 D_001D9698;
extern f32 D_001D96B0;
extern void func_0038E530(s32);
extern s32 func_00391100(s32, s32, f32);
extern s32 func_003F0388(void *, s32);
extern f32 func_00390FD8_003F05C8(s32, s32, s32, f32);
extern void func_003E7658(f32 *, f32 *);
/* Computes a text element's screen rectangle, as fractions of the screen, inside its parent
   rectangle. The string is measured (and shrunk to a maximum width if the element asks for it);
   with apply_align set, the element's alignment bits choose which side of its position the text
   hangs from. Flag 0x40 widens the rectangle to cover the drop shadow. */
void func_003F05C8(Text_003F05C8 *text, Rect_003F05C8 *parent, Rect_003F05C8 *bounds, s32 apply_align)
{
    Rect_003F05C8 shadow_rect;
    s32 h_align, v_align;
    f32 global_scale_x, global_scale_y;
    f32 y_divisor, y_anchor, x_anchor, text_width, x_divisor;

    switch (text->alignment) {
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
    if (text->string)
        text_width = (f32)func_00391100(text->string, -1, 1.0f) / D_001D9698;
    else
        text_width = 0.0f;
    y_divisor = 2.0f;
    y_anchor = 0.0f;
    x_divisor = 2.0f;
    x_anchor = 0.0f;
    if (apply_align) {
        h_align = 0;
        v_align = 0;
        func_003EDEF8(text, &h_align, &v_align);
        if (h_align != 3) {
            if (h_align == 1) {
                x_anchor = 1.0f;
            } else {
                x_divisor = -2.0f;
                x_anchor = 1.0f;
            }
        }
        if (v_align != 3) {
            if (v_align == 2) {
                y_divisor = -2.0f;
                y_anchor = 1.0f;
            } else {
                y_divisor = 2.0f;
                y_anchor = 1.0f;
            }
        }
    }
    text->scale_x = text->w;
    text->scale_y = text->h;
    if (func_003F0388(text, 1)) {
        f32 shrink;
        if (text->string)
            shrink = func_00390FD8_003F05C8(text->string, -1, (s32)(text->max_width * D_001D9698), text->min_scale);
        else
            shrink = 0.0f;
        text->scale_x *= shrink;
        text->scale_y *= shrink;
    }
    if (func_003EDEB0(text, 0x2000)) {
        global_scale_x = 0.0f;
        global_scale_y = 0.0f;
        func_003E7658(&global_scale_x, &global_scale_y);
        text->scale_x *= global_scale_x;
        text->scale_y *= global_scale_y;
    }
    {
        f32 half_width = text->scale_x * text_width / x_divisor;
        f32 half_height = text->scale_y * D_001D96B0 / y_divisor;
        f32 offset_x = half_width * x_anchor, offset_y = half_height * y_anchor;
        bounds->x0 = text->x - half_width + offset_x;
        bounds->y0 = text->y - half_height + offset_y;
        bounds->x1 = text->x + half_width + offset_x;
        bounds->y1 = text->y + half_height + offset_y;
    }
    if (parent->x0 != 0.0f || parent->x1 != 1.0f || parent->y0 != 0.0f || parent->y1 != 1.0f) {
        f32 x0 = bounds->x0, y0 = bounds->y0, x1 = bounds->x1, y1 = bounds->y1;
        f32 nx = (parent->x1 - parent->x0) * x0 + parent->x0;
        f32 ny;
        bounds->x0 = nx;
        ny = (parent->y1 - parent->y0) * y0 + parent->y0;
        bounds->x1 = x1 + (nx - x0);
        bounds->y0 = ny;
        bounds->y1 = y1 + (ny - y0);
        if (func_003EDEB0(text, 0x40)) {
            f32 shadow_x = text->shadow_x, shadow_y = text->shadow_y;
            func_0011A264(&shadow_rect, 0, 16);
            shadow_rect = *bounds;
            shadow_rect.x0 += shadow_x;
            shadow_rect.x1 += shadow_x;
            shadow_rect.y0 += shadow_y;
            shadow_rect.y1 += shadow_y;
            bounds->x0 = (shadow_rect.x0 < bounds->x0) ? shadow_rect.x0 : bounds->x0;
            bounds->x1 = (bounds->x1 < shadow_rect.x1) ? shadow_rect.x1 : bounds->x1;
            bounds->y1 = (bounds->y1 < shadow_rect.y1) ? shadow_rect.y1 : bounds->y1;
            bounds->y0 = (shadow_rect.y0 < bounds->y0) ? shadow_rect.y0 : bounds->y0;
        }
    }
}
/* localdecomp:end func_003F05C8 */

/* localdecomp:start func_003F0A10 */
/* Calls the function stored at +0x34 of the element, if there is one, with arg. Returns 0. */
s32 func_003F0A10(void *element, s32 arg) {
    void (*callback_fn)(s32) = *(void (**)(s32))((u8 *)element + 0x34);
    if (callback_fn != 0) {
        callback_fn(arg);
    }
    return 0;
}
/* localdecomp:end func_003F0A10 */

/* localdecomp:start func_003F0A40 */
/* Class test for the text element: returns 1 for class 2 and otherwise asks the base class
   (func_003EDF60). */
s32 func_003F0A40(s32 element, s32 class_id) {
    if (class_id != 2) {
        return func_003EDF60(element, class_id);
    }
    return 1;
}
/* localdecomp:end func_003F0A40 */

/* localdecomp:start func_003F0A70 */
extern char D_001D9670[];
extern s32 func_003F2738();
/* Destructor of the text element: restores the base element's virtual table and frees the object
   when bit 0 of flags is set. */
void func_003F0A70(u8 *element, s32 flags) { *(u8 **)(element + 8) = D_001D9670; if (flags & 1) func_003F2738(element); }
/* localdecomp:end func_003F0A70 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F0AA0);

/* localdecomp:start func_003F0AB8 */
/* Returns 3, the class number that the text box's class test (func_003F1FE0) accepts. */
s32 func_003F0AB8(void) {
    return 3;
}
/* localdecomp:end func_003F0AB8 */

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s16 f18, f1A;
    s32 f1C;
    u8 f20;
    s16 f22;
    f32 f24, scale;
    s32 f2C, f30;
    u32 color, cursor_color;
    s32 f3C, f40, f44;
    u8 p48[2];
    u8 f4A;
    u8 p4B[0x56 - 0x4B];
    s16 scroll_timer;
    u8 p58;
    u8 scroll_state, scrolled_once;
} O_3EB180;
typedef struct { u8 p0[8]; void *f8; u8 pC[0x2C - 0xC]; O_3EB180 *box; u8 height_valid; s32 text_height; } T_3EB180;
typedef struct { s32 f0; s32 f4; } S_3EB180;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } VT_3EB180;
extern u8 D_001D97C8;
extern S_3EB180 D_001DA938_003F0AC0[];
extern s32 *func_003E6FC0();
extern void *func_003EDD40_003F0AC0();
extern void **func_003E7078();
/* localdecomp:start func_003F0AC0 */
extern u8 D_001D97C8_003F0AC0[];
extern void func_003F0EB8(u8 *, f32);
extern void func_003F0ED8(void *, s32);
extern void func_003F0F00(void *, s32);
extern void func_003F0F28(u8 *, s32, s32);
/* Constructs a text box element: allocates its 0x5C-byte text block and sets the defaults (grey
   color, scale 1, line height 0.03846 of the screen, scroll speed, alignment and flags). The
   block stays 0 if the allocator is missing. */
void *func_003F0AC0(T_3EB180 *element) {
    extern void *__nw(s32, void *) __asm__("func_003F2740");
    void **allocator;
    O_3EB180 *box;
    S_3EB180 *manager;
    s32 word;
    func_003EDD40_003F0AC0(element);
    {
        S_3EB180 *global_manager;
        element->box = 0;
        element->f8 = D_001D97C8_003F0AC0;
        global_manager = D_001DA938_003F0AC0;
        word = global_manager->f4;
        manager = global_manager;
        if (word == 0) manager = (S_3EB180 *)func_003E6FC0((s32 *)manager);
    }
    allocator = func_003E7078((s32 *)manager, 1);
    element->height_valid = 0;
    element->text_height = 0;
    if (allocator != 0) {
        word = (s32)*allocator;
        box = (O_3EB180 *)__nw(0x5C, (void *)((VT_3EB180 *)word)->f8(allocator, 0x5C));
        box->color = 0x80808080;
        box->f0 = 0;
        box->f4 = 0;
        box->f3C = 0;
        box->f40 = 0;
        box->f44 = 0;
        element->box = box;
        box->f24 = 1.0f;
        box->fC = 0;
        box->f10 = 0;
        box->f14 = 0;
        box->f18 = 0;
        box->f1C = 0;
        box->f20 = 0;
        box->f22 = 0;
        box->f2C = 0;
        box->f30 = 0;
        box->f8 = 0;
        box->cursor_color = 0x80808080;
        box->f1A = -1;
        box->f4A = 0x10;
        box->scale = 1.0f;
        func_003F0D38(element, 0x80808080);
        func_003F0E78((u8 *)element, 1, 0.0f, 0.0f);
        func_003F0FA0((u8 *)element, 0, 0);
        func_003F0E28(element, 0.03846f);
        func_003F1090(element, 2);
        func_003F0EB8((u8 *)element, 0.0005f);
        func_003F0ED8(element, 0);
        func_003F0F00((u8 *)element, 0);
        element->box->scroll_timer = 0;
        element->box->scroll_state = 0;
        func_003F0F28((u8 *)element, 4, 0);
        func_003F0F28((u8 *)element, 8, 0);
        func_003F0F28((u8 *)element, 0x10, 0);
        func_003F0F28((u8 *)element, 0x40, 1);
        element->box->scrolled_once = 0;
    }
    return element;
}
/* localdecomp:end func_003F0AC0 */
