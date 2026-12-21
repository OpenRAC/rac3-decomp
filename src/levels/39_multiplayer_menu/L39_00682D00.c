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
extern s32 func_L01_00516AA0(s32, s32, s32);

/* localdecomp:start func_L39_00682D00 */
/*
 * mp_spinner_update: Per-frame update of the number spinner widget class (vtable
 * D_L39_0047BB78). With state 0 the three elements are hidden. Otherwise the colour comes from
 * the state (2 grey, 3 gold, 4 and 5 pulsing, else gold). The label (the widget's name text at
 * +0x14) is placed at the widget position and the second text just right of it. The value text
 * is rebuilt only when the value changed: value 0, 1 and 2 or more use the text numbers at
 * +0xAC, +0xB0 and +0xB4 when they are set (for example Off and On words), anything else prints
 * the number through the format string D_002475D8. It sits at the widget position plus the
 * value offset (+0x58).
 */
typedef struct S_00682D00 S_00682D00;
typedef struct {
    u8 pad0[0x30];
    void (*f30)(S_00682D00 *, f32 *, f32 *);
} Vt_00682D00;
struct S_00682D00 {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0xC];
    u8 label[0x44];
    f32 value_offset;
    u8 pad5C[0x4];
    Vt_00682D00 *vtable;
    s32 value;
    s32 shown_value;
    u8 pad6C[0xC];
    char value_text[0x28];
    s32 label_id;
    s32 label_shadow_id;
    s32 value_id;
    s32 text_for_zero;
    s32 text_for_one;
    s32 text_for_many;
};
extern char D_002475D8[];
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
extern void func_L39_00611628(s32);
extern char *func_00381FF0(s32);
extern void func_120048(char *, char *, s32);

void func_L39_00682D00(S_00682D00 *self) {
    f32 label_rect[4];
    f32 x;
    f32 y;
    s32 color;

    if (self->label_id == -1) {
        return;
    }
    if (self->state == 0) {
        func_L01_00516AA0(self->label_id, 1, 0);
        func_L01_00516AA0(self->label_shadow_id, 1, 0);
        func_L01_00516AA0(self->value_id, 1, 0);
        return;
    }
    func_L01_00516AA0(self->label_id, 1, 1);
    func_L01_00516AA0(self->label_shadow_id, 1, 1);
    func_L01_00516AA0(self->value_id, 1, 1);
    if (self->state == 2) {
        color = 0x80808080;
    } else if (self->state == 3) {
        color = 0x8066CCFF;
    } else if (self->state == 4) {
        color = 0x66D6EEFA;
    } else if (self->state == 5) {
        color = 0x66D6EEFA;
    } else {
        color = 0x8066CCFF;
    }
    self->vtable->f30(self, &x, &y);
    if (self->label[0] != 0) {
        func_L01_00516FD8(self->label_id, (s32)self->label);
        func_L01_00516470(self->label_id, x, y);
        func_L01_005170B8(self->label_id, color);
        ((s32 (*)(s32, f32 *))func_L39_00611628)(self->label_id, label_rect);
        x = label_rect[2] + 0.005f;
        func_L01_00516470(self->label_shadow_id, x, y);
        func_L01_005170B8(self->label_shadow_id, color);
    }
    self->vtable->f30(self, &x, &y);
    if (self->value != self->shown_value) {
        if (self->value == 0 && self->text_for_zero >= 0) {
            func_120048(self->value_text, func_00381FF0(self->text_for_zero), self->value);
        } else if (self->value == 1 && self->text_for_one >= 0) {
            func_120048(self->value_text, func_00381FF0(self->text_for_one), self->value);
        } else if (self->value >= 2 && self->text_for_many >= 0) {
            func_120048(self->value_text, func_00381FF0(self->text_for_many), self->value);
        } else {
            func_120048(self->value_text, D_002475D8, self->value);
        }
        func_L01_00516FD8(self->value_id, (s32)self->value_text);
        self->shown_value = self->value;
    }
    func_L01_00516470(self->value_id, x + self->value_offset, y);
    func_L01_005170B8(self->value_id, color);
}
/* localdecomp:end func_L39_00682D00 */
