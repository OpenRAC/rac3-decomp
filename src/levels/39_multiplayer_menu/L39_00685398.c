#include "common.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} S_00683550;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} T_00683550;

typedef struct Vt_00685D48 {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} Vt_00685D48;

typedef void (*Fn_00686768)(void *);
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void func_L39_0067EEC8(u8 *, s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_003E7F20(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516818(s32);
extern S_00683550 *func_L39_0067EE40(void *, void *);
s32 func_L01_00516C78(s32, s32, s32);
s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516C78(s32, s32, s32);
s32 func_L01_00517538(s32, f32, f32);

/* declared by functions of L39_00684488.c, which this file was cut from */
void func_0011D534(s32, s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
void func_00120D28(s32, s32, s32);
extern void func_00120D28(s32, s32, s32);
extern s32 func_L01_00516C78(s32, s32, s32);
extern void *func_001206F4(void *, void *);

/* localdecomp:start func_L39_00685398 */
/*
 * mp_text_field_update: Per-frame update of the text field widget class (vtable
 * D_L39_0047C028). Hides the five text elements with state 0; otherwise the colour comes from
 * the state (2 grey, 3 gold, 4 pulsing, 5 light blue). The label (+0x14) goes at the widget
 * position with its shadow just right of it. While the field is being edited (+0x164) the name
 * is drawn as three texts around the cursor: the characters before it (+0x138), the cursor
 * character (+0x13C, white, a space blinks every 10 frames as two forms of a blank) and the
 * characters after it (+0x140). Otherwise the whole name is shown in +0x138 at the value offset
 * (+0x58), sliding over when the slide flag (+0x248) is set. A password field (+0x3DB) shows a
 * masked copy of the name (D_00247790 once per character) instead of the name.
 */
extern void func_0011D534(s32, s32, s32);
extern s32 func_00120884(s32);
extern void func_001202F4(s32, void *);
extern void func_00120D28(s32, s32, s32);
extern void *func_001206F4(void *, void *);
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_003825F8(u32, u32, s32, s32, s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516C78(s32, s32, s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00518010(s32, s32);
extern s32 func_003E8898(s32, f32, f32);
extern void func_L39_00611628(s32, s32 *);
extern u8 D_00247790[];
extern u8 D_L39_00247850[];
extern u8 D_L39_00247858[];
extern u8 D_L39_00247860[];


typedef struct Vt_00685398 {
    u8 pad_00[0x30];
    void (*get_position)(void *, void *, void *);
    void (*get_size)(void *, void *, void *);
} Vt_00685398;

typedef struct {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0x14 - 0x8];
    u8 label[0x50 - 0x14];
    f32 x;
    u8 pad54[0x58 - 0x54];
    f32 value_offset;
    u8 pad5C[0x60 - 0x5C];
    Vt_00685398 *vt;
    u8 name[0xC8];
    u8 pad12C[0x130 - 0x12C];
    s32 label_id;
    s32 label_shadow_id;
    s32 before_id;
    s32 cursor_id;
    s32 after_id;
    u8 pad144[0x164 - 0x144];
    u8 editing;
    u8 text[0xC8];
    u8 pad22D[0x230 - 0x22D];
    s32 len;
    s32 cursor;
    s32 blink;
    s32 offset_set;
    u8 pad240[0x248 - 0x240];
    u8 shrink_to_fit;
    char before[0xC8];
    char cursor_text[2];
    char after[0xC8];
    u8 masked;
    u8 masked_name[0xC8];
} S_00685398;

void func_L39_00685398(S_00685398 *self) {
    f32 rect[4];
    f32 pos[4];
    s32 colour;
    s32 name_len;
    s32 i;

    if (self->masked != 0) {
        func_0011D534((s32)self->masked_name, 0, 0xC8);
        name_len = func_00120884((s32)self->name);
        for (i = 0; i < name_len; i++) {
            func_001202F4((s32)self->masked_name, D_00247790);
        }
    }
    if (self->label_id == -1) {
        return;
    }
    if (self->state == 0) {
        func_L01_00516AA0(self->label_id, 1, 0);
        func_L01_00516AA0(self->label_shadow_id, 1, 0);
        func_L01_00516AA0(self->before_id, 1, 0);
        func_L01_00516AA0(self->cursor_id, 1, 0);
        func_L01_00516AA0(self->after_id, 1, 0);
        return;
    }
    func_L01_00516AA0(self->label_id, 1, 1);
    func_L01_00516AA0(self->label_shadow_id, 1, 1);
    if (self->state == 2) {
        colour = 0x80808080;
    } else if (self->state == 3) {
        colour = 0x8066CCFF;
    } else if (self->state == 4) {
        colour = func_003825F8(0x8066CCFF, 0x66D6EEFA, 0x25, 1, 0, 1);
    } else if (self->state == 5) {
        colour = 0x66D6EEFA;
    } else {
        colour = 0x8066CCFF;
    }
    self->vt->get_position(self, &pos[0], &pos[1]);
    self->vt->get_size(self, &pos[2], &pos[3]);
    if (self->editing != 0) {
        func_L01_00516FD8(self->label_id, (s32)self->label);
        func_L01_00516470(self->label_id, pos[0], pos[1]);
        func_L01_005170B8(self->label_id, colour);
        func_L39_00611628(self->label_id, (s32 *)rect);
        pos[0] = rect[2] + 0.005f;
        func_L01_00516470(self->label_shadow_id, pos[0], pos[1]);
        func_L39_00611628(self->label_shadow_id, (s32 *)rect);
        pos[0] = rect[2] + 0.005f;
        if (self->cursor > 0) {
            ((char *(*)(s32, s32, s32))func_00120D28)((s32)self->before, (s32)self->text, self->cursor);
            self->before[self->cursor] = 0;
            self->vt->get_position(self, &pos[0], &pos[1]);
            func_L01_00516FD8(self->before_id, (s32)self->before);
            func_L01_00516470(self->before_id, pos[0] + self->value_offset, pos[1]);
            func_L01_005170B8(self->before_id, colour);
            func_L01_00516AA0(self->before_id, 1, 1);
            func_L39_00611628(self->before_id, (s32 *)rect);
            pos[0] = rect[2];
        } else {
            func_L01_00516AA0(self->before_id, 1, 0);
        }
        if (self->cursor >= 0) {
            if (self->text[self->cursor] != ' ') {
                func_00120048((u8 *)self->cursor_text, D_L39_00247850, self->text[self->cursor]);
            } else {
                self->blink = (self->blink + 1) % 20;
                if (self->blink >= 10) {
                    func_00120048((u8 *)self->cursor_text, D_L39_00247858);
                } else {
                    func_00120048((u8 *)self->cursor_text, D_L39_00247860);
                }
            }
            func_L01_00516FD8(self->cursor_id, (s32)self->cursor_text);
            func_L01_00516470(self->cursor_id, pos[0], pos[1]);
            func_L01_005170B8(self->cursor_id, 0x80FFFFFF);
            func_L01_00516AA0(self->cursor_id, 1, 1);
            func_L39_00611628(self->cursor_id, (s32 *)rect);
            pos[0] = rect[2];
        } else {
            func_L01_00516AA0(self->cursor_id, 1, 0);
        }
        if (self->cursor < self->len - 1) {
            if (self->cursor >= 0) {
                ((char *(*)(s32, s32, s32))func_00120D28)((s32)self->after, (s32)&self->text[self->cursor + 1], self->len - self->cursor - 1);
                self->after[self->len - self->cursor - 1] = 0;
            } else {
                func_001206F4(self->after, self->text);
            }
            func_L01_00516FD8(self->after_id, (s32)self->after);
            func_L01_00516470(self->after_id, pos[0], pos[1]);
            func_L01_005170B8(self->after_id, colour);
            func_L01_00516AA0(self->after_id, 1, 1);
        } else {
            func_L01_00516AA0(self->after_id, 1, 0);
        }
    } else {
        func_L01_00516AA0(self->before_id, 1, 1);
        func_L01_00516AA0(self->cursor_id, 1, 0);
        func_L01_00516AA0(self->after_id, 1, 0);
        func_L01_00516FD8(self->label_id, (s32)self->label);
        func_L01_00516470(self->label_id, pos[0], pos[1]);
        func_L01_005170B8(self->label_id, colour);
        func_L39_00611628(self->label_id, (s32 *)rect);
        pos[0] = rect[2] + 0.005f;
        func_L01_00516470(self->label_shadow_id, pos[0], pos[1]);
        func_L01_005170B8(self->label_shadow_id, colour);
        if (self->offset_set != 0) {
            self->vt->get_position(self, &pos[0], &pos[1]);
            func_L01_00516470(self->before_id, pos[0] + self->value_offset, pos[1]);
        } else {
            /* Shrink-to-fit: func_003E8898 gets the width left between the label and the value
               offset, and the smallest scale. */
            if (self->shrink_to_fit != 0) {
                if (func_L01_00518010(self->before_id, 1) != 0) {
                    func_003E8898(self->before_id, self->value_offset - (pos[0] - self->x), 0.0f);
                }
            } else {
                func_L01_00518010(self->before_id, 0);
            }
            func_L01_00516C78(self->before_id, 2, 3);
            func_L01_00516470(self->before_id, self->x + self->value_offset, pos[1]);
        }
        if (self->masked != 0) {
            func_L01_00516FD8(self->before_id, (s32)self->masked_name);
        } else {
            func_L01_00516FD8(self->before_id, (s32)self->name);
        }
        func_L01_005170B8(self->before_id, colour);
    }
}
/* localdecomp:end func_L39_00685398 */
