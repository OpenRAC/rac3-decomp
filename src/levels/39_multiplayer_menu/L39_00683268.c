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
    s32 (*get_position)(void *, void *, void *);
    s32 (*get_size)(void *, void *, void *);
} Vt_00685D48;

typedef void (*Fn_00686768)(void *);
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* localdecomp:start func_L39_00683268 */
/*
 * mp_slider_update: Per-frame update of the slider widget class (vtable D_L39_0047BC68: minimum
 * +0x78, maximum +0x7C, value +0x80, step +0x84). Clamps the value, shows or hides the three
 * elements with the widget state, places the track at the widget position (scaled to 0.4 of its
 * height) and the thumb and its highlight along the track in proportion to the value
 * (func_003C4088 interpolates between the track's ends, less a quarter of its height).
 */
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern f32 func_003C4088(f32, f32, f32);

void func_L39_00683268(void *self_ptr) {
    u8 *self = self_ptr;
    f32 x, y, width, height;
    f32 thumb_x;

    if (*(s32 *)(self + 0x70) == -1) {
        return;
    }
    if (*(s32 *)(self + 0x80) > *(s32 *)(self + 0x7C)) {
        *(s32 *)(self + 0x80) = *(s32 *)(self + 0x7C);
    } else if (*(s32 *)(self + 0x80) < *(s32 *)(self + 0x78)) {
        *(s32 *)(self + 0x80) = *(s32 *)(self + 0x78);
    }
    func_L01_00516AA0(*(s32 *)(self + 0x70), 1, *(s32 *)(self + 0x4) != 0);
    func_L01_00516AA0(*(s32 *)(self + 0x74), 1, *(s32 *)(self + 0x4) != 0);
    func_L01_00516AA0(*(s32 *)(self + 0x6C), 1, *(s32 *)(self + 0x4) != 0);
    if (*(s32 *)(self + 0x4) != 0) {
        (*(Vt_00685D48 **)(self + 0x60))->get_position(self, &x, &y);
        (*(Vt_00685D48 **)(self + 0x60))->get_size(self, &width, &height);
        func_L01_00516470(*(s32 *)(self + 0x6C), x, y);
        func_L01_00517538(*(s32 *)(self + 0x6C), *(f32 *)(self + 0x58), *(f32 *)(self + 0x5C) * 0.4f);
        thumb_x = func_003C4088(x - width * 0.5f + height * 0.25f, x + width * 0.5f - height * 0.25f,
                            (f32)(*(s32 *)(self + 0x80) - *(s32 *)(self + 0x78)) /
                            (f32)(*(s32 *)(self + 0x7C) - *(s32 *)(self + 0x78)));
        func_L01_00516470(*(s32 *)(self + 0x70), thumb_x, y);
        func_L01_00516470(*(s32 *)(self + 0x74), thumb_x, y);
        func_L01_00517538(*(s32 *)(self + 0x70), *(f32 *)(self + 0x5C) * 0.5f, *(f32 *)(self + 0x5C));
        func_L01_00517538(*(s32 *)(self + 0x74), *(f32 *)(self + 0x5C) * 0.5f, *(f32 *)(self + 0x5C));
    }
}
/* localdecomp:end func_L39_00683268 */
