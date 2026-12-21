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

/* localdecomp:start func_L39_00682B80 */
/*
 * mp_spinner_create_elements: Class method of the number spinner widget class (vtable
 * D_L39_0047BB78): creates its three GUI elements if they do not exist: the label text (+0xA0),
 * a second text (+0xA4, with the text D_00247388) and the value text (+0xA8). Each gets an id
 * from func_L39_0067F1B0, is attached to the slot container D_0024736C (the value text to the
 * same) and gets its alignment code. Then sets the last-shown value (+0x68) to -999 so the next
 * update redraws it.
 */
extern s32 func_L39_0067F1B0(void);
extern void func_003E5360(s32);
extern void func_003E8630(s32, s32);
extern s32 func_L01_00516C78(s32, s32, s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 D_0024736C __attribute__((section(".data")));
extern u8 D_00247388[];

typedef struct {
    u8 pad0[0x68];
    s32 shown_value;
    u8 pad6C[0xA0 - 0x6C];
    s32 label_id;
    s32 label_shadow_id;
    s32 value_id;
} S_00682B80;

void func_L39_00682B80(S_00682B80 *self)
{
    if (self->label_id == -1) {
        self->label_id = func_L39_0067F1B0();
        func_003E5360(self->label_id);
        func_003E8630(D_0024736C, self->label_id);
        func_L01_00516C78(self->label_id, 1, 3);
    }
    if (self->label_shadow_id == -1) {
        self->label_shadow_id = func_L39_0067F1B0();
        func_003E5360(self->label_shadow_id);
        func_003E8630(D_0024736C, self->label_shadow_id);
        func_L01_00516FD8(self->label_shadow_id, (s32)D_00247388);
        func_L01_00516C78(self->label_shadow_id, 1, 3);
    }
    if (self->value_id == -1) {
        self->value_id = func_L39_0067F1B0();
        func_003E5360(self->value_id);
        func_003E8630(D_0024736C, self->value_id);
        func_L01_00516C78(self->value_id, 2, 3);
    }
    self->shown_value = -999;
}
/* localdecomp:end func_L39_00682B80 */
