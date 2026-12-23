#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003F2380();
extern s32 func_003EDBD8();
extern void func_003EDC80();
extern void func_003EDB78();
extern s32 func_003EDAF8();
extern void func_003EDB40();
/* --- end of declarations from other files --- */

typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } O_3E8420;
extern u8 D_001D96D8[];
extern void **func_003E70E8();
/* localdecomp:start func_003ED988 */
extern void func_003EDAD0(void *, s32, s32);
extern void func_003EDB08(void *, s32, s32);
extern void func_003EDB68(void *, f32, f32);
extern void func_003EDB90(void *, f32, f32);
/* Constructs the base of a GUI element: white, visible, centered, at position (0.5, 0.5) with
   size (1, 1), and a faint shadow offset of 0.005 that is off. Returns the element. */
O_3E8420 *func_003ED988(O_3E8420 *element) {
    func_003E70E8(element);
    element->f8 = D_001D96D8;
    element->f28 = 0x80808080;
    element->f10 = 0;
    element->f14 = 0;
    element->f18 = 0;
    element->f1C = 0;
    element->f20 = 0;
    element->f24 = 0;
    func_003EDAD0(element, 1, 1);
    func_003EDAD0(element, 2, 0);
    func_003EDAD0(element, 4, 1);
    func_003EDAD0(element, 8, 1);
    func_003EDAD0(element, 0x20, 0);
    func_003EDAD0(element, 0x10, 0);
    func_003EDAD0(element, 0x40, 0);
    func_003EDAD0(element, 0x80, 0);
    func_003EDAD0(element, 0x100, 0);
    func_003EDB08(element, 3, 3);
    func_003EDB68(element, 0.5f, 0.5f);
    func_003EDB90(element, 1.0f, 1.0f);
    element->f28 = 0x40000000;
    element->f20 = 0.005f;
    element->f24 = 0.005f;
    return element;
}
/* localdecomp:end func_003ED988 */

LINKER_REMNANT("asm/remnants", func_003EDAC8);

/* localdecomp:start func_003EDAD0 */
/* Sets (set nonzero) or clears the mask bits in the element's flags word. Bit 0 is visible, bit
   6 is the drop shadow. */
void func_003EDAD0(void *element, s32 mask, s32 set) {
    if (set != 0) {
        *(s32 *)((u8 *)element + 0xC) |= mask;
    } else {
        *(s32 *)((u8 *)element + 0xC) &= ~mask;
    }
}
/* localdecomp:end func_003EDAD0 */

/* localdecomp:start func_003EDAF8 */
/* Returns 1 if any of the mask bits is set in the element's flags word, else 0. */
s32 func_003EDAF8(void *element, s32 mask) {
    return (*(s32 *)((u8 *)element + 0xC) & mask) != 0;
}
/* localdecomp:end func_003EDAF8 */

/* localdecomp:start func_003EDB08 */
/* Sets the element's alignment in its flags word: horizontal in bits 9-10, vertical in bits
   11-12 (1 start, 2 end, 3 center). */
void func_003EDB08(void *element, s32 horizontal, s32 vertical) {
    *(u32 *)((u8 *)element + 0xC) = (((*(u32 *)((u8 *)element + 0xC) & ~0x600) | (horizontal << 9)) & ~0x1800) | (vertical << 11);
}
/* localdecomp:end func_003EDB08 */

/* localdecomp:start func_003EDB40 */
/* Returns the element's horizontal and vertical alignment from its flags word. */
void func_003EDB40(void *element, s32 *out_horizontal, s32 *out_vertical) {
    *out_horizontal = (*(u32 *)((u8 *)element + 0xC) >> 9) & 3;
    *out_vertical = (*(u32 *)((u8 *)element + 0xC) >> 11) & 3;
}
/* localdecomp:end func_003EDB40 */

/* localdecomp:start func_003EDB68 */
/* Sets the element's position in screen fractions. */
void func_003EDB68(void *element, f32 x, f32 y) {
    *(f32 *)((u8 *)element + 0x10) = x;
    *(f32 *)((u8 *)element + 0x14) = y;
}
/* localdecomp:end func_003EDB68 */

/* localdecomp:start func_003EDB78 */
/* Returns the element's position. */
void func_003EDB78(void *element, f32 *out_x, f32 *out_y) {
    *out_x = *(f32 *)((u8 *)element + 0x10);
    *out_y = *(f32 *)((u8 *)element + 0x14);
}
/* localdecomp:end func_003EDB78 */

/* localdecomp:start func_003EDB90 */
/* Sets the element's width and height in screen fractions. */
void func_003EDB90(void *element, f32 width, f32 height) {
    *(f32 *)((u8 *)element + 0x18) = width;
    *(f32 *)((u8 *)element + 0x1C) = height;
}
/* localdecomp:end func_003EDB90 */

/* localdecomp:start func_003EDBA0 */
/* Returns 1, the type id of the base element (probably). */
s32 func_003EDBA0(void) {
    return 1;
}
/* localdecomp:end func_003EDBA0 */

/* localdecomp:start func_003EDBA8 */
/* Returns whether an element of this type counts as the given type id: 1 for type 1, otherwise
   whatever func_003E7100 says. */
s32 func_003EDBA8(s32 element, s32 type_id) {
    if (type_id == 1) {
        return 1;
    }
    return func_003E7100(element, type_id);   /* defined earlier in text.c */
}
/* localdecomp:end func_003EDBA8 */

/* localdecomp:start func_003EDBD8 */
typedef struct V_3E8670 { u8 pad[0x14]; s32 (*fn)(void *, s32); } V_3E8670;
typedef struct { u8 pad[8]; V_3E8670 *vt; } O_3E8670;
extern s32 func_003EDAF8();
/* Calls the element's virtual method at +0x14 with the argument, only while the element is
   visible. Returns its result, else 0. */
s32 func_003EDBD8(O_3E8670 *element, s32 arg) {
    if (func_003EDAF8(element, 1) != 0) return element->vt->fn(element, arg);
    return 0;
}
/* localdecomp:end func_003EDBD8 */

/* localdecomp:start func_003EDC30 */
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } V_3E86C8;
typedef struct { u8 pad[8]; V_3E86C8 *vt; } S_3E86C8;
extern s32 func_003EDAF8();
/* Calls the element's virtual method at +0x18 with the argument, only while the element is
   visible. */
void func_003EDC30(S_3E86C8 *element, s32 arg) {
    if (func_003EDAF8(element, 1)) element->vt->fn(element, arg);
}
/* localdecomp:end func_003EDC30 */

/* localdecomp:start func_003EDC80 */
extern void func_003E7218(void);
extern void func_003E7238(void);
extern s32 func_003EDAF8(void *, s32);
/* Draws a visible element through its virtual method at +0x1C; with flag 0x4000 it then flushes
   the drawing and resets the effect texture state. */
void func_003EDC80(void *element, s32 arg) {
    if (func_003EDAF8(element, 1) != 0) {
        (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x1C))(element, arg);
    }
    if (func_003EDAF8(element, 0x4000) != 0) {
        func_003E7238();
        func_003E7218();
    }
}
/* localdecomp:end func_003EDC80 */

/* localdecomp:start func_003EDCF0 */
/* Empty hook that receives an element and its rectangle and does nothing. */
void func_003EDCF0(void *element, f32 *rect) {
}
/* localdecomp:end func_003EDCF0 */

/* localdecomp:start func_003EDCF8 */
extern char D_001D9670[];
/* Destroys a base element: restores the base vtable and frees the memory if bit 0 of the flags
   is set. */
void func_003EDCF8(u8 *element, s32 flags) { *(u8 **)(element + 8) = D_001D9670; if (flags & 1) func_003F2380(element); }
/* localdecomp:end func_003EDCF8 */

LINKER_REMNANT("asm/remnants", func_003EDD28);

extern f32 D_001D9698;
extern f32 D_001D969C;
extern void func_003A9500(s32, s32, s32, s32);
/* localdecomp:start func_003EDD40 */
extern f32 D_001D9698_003F1DA0[], D_001D969C_003F1DA0[];
extern void func_003A9500(s32, s32, s32, s32);
/* Clips drawing to a rectangle given in screen fractions. */
void func_003EDD40(f32 left, f32 top, f32 right, f32 bottom) {
    func_003A9500((s32)(left * D_001D9698_003F1DA0[0]), (s32)(right * D_001D9698_003F1DA0[0]), (s32)(top * D_001D969C_003F1DA0[0]), (s32)(bottom * D_001D969C_003F1DA0[0]));
}
/* localdecomp:end func_003EDD40 */
