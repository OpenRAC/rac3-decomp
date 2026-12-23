#include "common.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} E_488750;
typedef struct VT_00489FA8 { u8 p0[12]; void (*f12)(void *); } VT_00489FA8;
typedef struct O_00489FA8 { u8 p0[4]; VT_00489FA8 *vt; } O_00489FA8;
typedef struct Obj_0048B530 Obj_0048B530;
typedef struct {
    void *pad0[3];
    void (*fn)(Obj_0048B530 *);
} ObjVtbl_0048B530;
struct Obj_0048B530 {
    s32 pad0;
    ObjVtbl_0048B530 *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} S_48D030;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} E_0048D0C8;
typedef struct { u8 b[16]; } V16_48DCD8;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern s32 func_L01_00516470(s32, f32, f32);

/* localdecomp:start func_L01_00490FC8 */
extern s32 D_00143950[];
extern f32 D_L01_001D8D88;
extern f32 D_L01_001D8D8C;
extern f32 D_L01_001D8D90;
__asm__(".extern D_L01_001D8D88, 4");
__asm__(".extern D_L01_001D8D8C, 4");
__asm__(".extern D_L01_001D8D90, 4");
extern s32 func_L01_00516558(s32, f32 *, f32 *);
extern s32 func_L01_00516470(s32, f32, f32);

/* Places the two slider knobs along their bars from the settings at +0xC and +0x10 (0 to 1024,
   probably volumes). */
void func_L01_00490FC8(void) {
    f32 knobs[4];
    f32 first_fraction;
    f32 second_fraction;
    f32 bar_start;
    f32 bar_span;
    f32 knob_start;
    f32 first_offset;
    f32 second_offset;
    f32 knob_width;
    f32 first_x;
    f32 second_x;
    f32 zero;

    zero = 0.0f;
    knob_width = 0.008f;
    first_fraction = (f32)D_00143950[3] * 0.0009765625f;
    second_fraction = (f32)D_00143950[4] * 0.0009765625f;
    knobs[0] = zero;
    knobs[1] = zero;
    knobs[2] = zero;
    knobs[3] = zero;
    func_L01_00516558(0x1e0009, &knobs[0], &knobs[1]);
    func_L01_00516558(0x1e000c, &knobs[2], &knobs[3]);
    bar_start = D_L01_001D8D88 + D_L01_001D8D90;
    bar_span = D_L01_001D8D8C - bar_start;
    bar_span = bar_span - knob_width;
    knob_start = bar_start + knob_width;
    first_offset = bar_span * first_fraction;
    second_offset = bar_span * second_fraction;
    second_x = knob_start + second_offset;
    knobs[2] = second_x;
    first_x = knob_start + first_offset;
    knobs[0] = first_x;
    func_L01_00516470(0x1e0009, first_x, knobs[1]);
    { f32 x = knobs[2]; f32 y = knobs[3]; func_L01_00516470(0x1e000c, x, y); };
}
/* localdecomp:end func_L01_00490FC8 */
