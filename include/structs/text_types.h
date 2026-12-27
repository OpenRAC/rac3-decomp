#ifndef STRUCTS_TEXT_TYPES_H
#define STRUCTS_TEXT_TYPES_H

/* Types that several text files use. */

#include "common.h"
#include "structs/globals_ui.h"
#include "structs/vector.h"

typedef struct {
    /* 0x00 */ s32 colors[4];
} CornerColors;

typedef struct {
    /* 0x00 */ u32 page_and_kerning;
    /* 0x04 */ u32 metrics;
} FontGlyph;

typedef struct {
    /* 0x00 */ s16 ch;
    /* 0x02 */ s8 adj;
    /* 0x03 */ u8 end;
} FontKerningPair;

struct GuiTextCenterOnRectView;

typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u8 pg[16][2];
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ u8 fmt[16];
    /* 0x50 */ struct FontCurrentHeaderDim dim[16];
} FontHeaderPages;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ void (*unk_08)(struct GuiTextCenterOnRectView *, s32);
    /* 0x0C */ void (*unk_0C)(struct GuiTextCenterOnRectView *);
} TextBoxWidgetUpdateView;

struct GuiTextCenterOnRectView {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ TextBoxWidgetUpdateView *vt;
};

typedef struct {
    /* 0x0000 */ u8 pad[0x4500];
} MpQuitToMenuView;

typedef struct {
    /* 0x00 */ s16 key;
    /* 0x02 */ s8 val;
    /* 0x03 */ u8 end;
} TextBoxDrawFontKerningPair;

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 w1;
} TextBoxDrawListFontGlyph;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
} TextListBox;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 line_width;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u16 fl;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 shadow_dx;
    /* 0x1A */ s16 shadow_dy;
} TextPrintArea;

typedef struct {
    /* 0x000 */ s32 buffers[7];
    /* 0x01C */ s16 buffer;
    /* 0x01E */ s16 frame;
    /* 0x020 */ s16 tries;
    /* 0x022 */ s16 row;
    /* 0x024 */ s16 subrow;
    /* 0x026 */ s16 ready;
    /* 0x028 */ s16 state;
    /* 0x02C */ s32 timer;
    /* 0x030 */ u8 pad30[0x340];
    /* 0x370 */ s32 step;
    /* 0x374 */ s32 base;
    /* 0x378 */ f32 duration;
    /* 0x37C */ f32 rate;
    /* 0x380 */ s32 repeats;
    /* 0x384 */ f32 speed;
    /* 0x388 */ s32 limit;
} TextScreen;

typedef struct {
    /* 0x000 */ s32 buffers[7];
    /* 0x01C */ u16 buffer;
    /* 0x01E */ u8 unk_1E[0x4];
    /* 0x022 */ s16 layout;
    /* 0x024 */ u8 unk_24[0x2];
    /* 0x026 */ s16 active;
    /* 0x028 */ u8 unk_28[0x4];
    /* 0x02C */ s32 timer;
    /* 0x030 */ u8 pad30[0x340];
    /* 0x370 */ s32 delay;
    /* 0x374 */ s32 fade;
} TextScreenDrawTextScreen;

typedef struct {
    /* 0x00 */ Vec2f *position;
    /* 0x04 */ Vec2f *size;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 *color;
    /* 0x10 */ f32 *visibility;
    /* 0x14 */ u8 unk_14[0x14];
    /* 0x28 */ s32 font;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 text;
    /* 0x3C */ s32 alignment;
} TextWidget;

typedef struct {
    /* 0x00 */ u8 b[16];
} TextWidgetGetBoundsView;

typedef struct {
    /* 0x00 */ u8 pad[4];
    /* 0x04 */ f32 *size;
    /* 0x08 */ u8 p2[0x20];
    /* 0x28 */ void *font;
    /* 0x2C */ u8 p3[4];
    /* 0x30 */ long unk_30;
    /* 0x38 */ s32 text;
    /* 0x3C */ s32 alignment;
} TextWidgetInitView;

#endif
