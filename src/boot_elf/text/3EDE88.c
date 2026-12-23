#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003F2738();
extern s32 func_003EDF90();
extern void func_003EE038();
extern void func_003EDE88(void *p, s32, s32);
extern void func_003EDF30();
extern void func_003EDE88(void *, s32, s32);
extern s32 func_003EDEB0();
extern void func_003EDEC0(void *, s32, s32);
extern void func_003EDEF8();
extern void func_003EDF20(void *, f32, f32);
extern void func_003EDF48(void *, f32, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EDE88 */
/* Sets the bits of mask in the element's flags word when set is nonzero, and clears them
   otherwise. */
void func_003EDE88(void *element, s32 mask, s32 set) {
    if (set != 0) {
        *(s32 *)((u8 *)element + 0xC) |= mask;
    } else {
        *(s32 *)((u8 *)element + 0xC) &= ~mask;
    }
}
/* localdecomp:end func_003EDE88 */

/* localdecomp:start func_003EDEB0 */
/* Returns 1 if the element has any of the flag bits in mask. */
s32 func_003EDEB0(void *element, s32 mask) {
    return (*(s32 *)((u8 *)element + 0xC) & mask) != 0;
}
/* localdecomp:end func_003EDEB0 */

/* localdecomp:start func_003EDEC0 */
/* Stores the element's alignment in its flags word: horizontal in bits 9-10 and vertical in bits
   11-12. */
void func_003EDEC0(void *element, s32 horizontal, s32 vertical) {
    *(u32 *)((u8 *)element + 0xC) = (((*(u32 *)((u8 *)element + 0xC) & ~0x600) | (horizontal << 9)) & ~0x1800) | (vertical << 11);
}
/* localdecomp:end func_003EDEC0 */

/* localdecomp:start func_003EDEF8 */
/* Reads the element's horizontal and vertical alignment out of its flags word. */
void func_003EDEF8(void *element, s32 *out_horizontal, s32 *out_vertical) {
    *out_horizontal = (*(u32 *)((u8 *)element + 0xC) >> 9) & 3;
    *out_vertical = (*(u32 *)((u8 *)element + 0xC) >> 11) & 3;
}
/* localdecomp:end func_003EDEF8 */

/* localdecomp:start func_003EDF20 */
/* Sets the element's position, in fractions of the parent rectangle. */
void func_003EDF20(void *element, f32 x, f32 y) {
    *(f32 *)((u8 *)element + 0x10) = x;
    *(f32 *)((u8 *)element + 0x14) = y;
}
/* localdecomp:end func_003EDF20 */

/* localdecomp:start func_003EDF30 */
/* Writes the element's position to the two outputs. */
void func_003EDF30(void *element, f32 *out_x, f32 *out_y) {
    *out_x = *(f32 *)((u8 *)element + 0x10);
    *out_y = *(f32 *)((u8 *)element + 0x14);
}
/* localdecomp:end func_003EDF30 */

/* localdecomp:start func_003EDF48 */
/* Sets the element's width and height. */
void func_003EDF48(void *element, f32 width, f32 height) {
    *(f32 *)((u8 *)element + 0x18) = width;
    *(f32 *)((u8 *)element + 0x1C) = height;
}
/* localdecomp:end func_003EDF48 */

/* localdecomp:start func_003EDF58 */
/* Returns 1, the kind number of the plain GUI element. */
s32 func_003EDF58(void) {
    return 1;
}
/* localdecomp:end func_003EDF58 */

/* localdecomp:start func_003EDF60 */
/* Returns whether the element is of the given kind: 1 is the plain element; anything else is
   passed on to the root object's test. */
s32 func_003EDF60(s32 element, s32 kind) {
    if (kind == 1) {
        return 1;
    }
    return func_003E74B8(element, kind);   /* defined earlier in text.c */
}
/* localdecomp:end func_003EDF60 */

/* localdecomp:start func_003EDF90 */
typedef struct V_3E8670 { u8 pad[0x14]; s32 (*fn)(void *, s32); } V_3E8670;
typedef struct { u8 pad[8]; V_3E8670 *vt; } O_3E8670;
extern s32 func_003EDEB0();
/* Calls the element's virtual method at vtable +0x14 with rect, but only while the element is
   visible (flag 1). Returns that method's result, or 0 when hidden. */
s32 func_003EDF90(O_3E8670 *element, s32 rect) {
    if (func_003EDEB0(element, 1) != 0) return element->vt->fn(element, rect);
    return 0;
}
/* localdecomp:end func_003EDF90 */

/* localdecomp:start func_003EDFE8 */
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } V_3E86C8;
typedef struct { u8 pad[8]; V_3E86C8 *vt; } S_3E86C8;
extern s32 func_003EDEB0();
/* Calls the element's virtual method at vtable +0x18 with rect, but only while the element is
   visible (flag 1). */
void func_003EDFE8(S_3E86C8 *element, s32 rect) {
    if (func_003EDEB0(element, 1)) element->vt->fn(element, rect);
}
/* localdecomp:end func_003EDFE8 */

/* localdecomp:start func_003EE038 */
extern void func_003E75D0(void);
extern void func_003E75F0(void);
extern s32 func_003EDEB0(void *, s32);
/* Draws a visible element within rect through its vtable method at +0x1C. An element with flag
   0x4000 then has the current DMA section closed and a new one opened. */
void func_003EE038(void *element, s32 rect) {
    if (func_003EDEB0(element, 1) != 0) {
        (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x1C))(element, rect);
    }
    if (func_003EDEB0(element, 0x4000) != 0) {
        func_003E75F0();
        func_003E75D0();
    }
}
/* localdecomp:end func_003EE038 */

/* localdecomp:start func_003EE0A8 */
/* Does nothing. The draw functions call it with an element and its computed rectangle. */
s32 func_003EE0A8(void) {
}
/* localdecomp:end func_003EE0A8 */

/* localdecomp:start func_003EE0B0 */
extern char D_001D9670[];
/* Destructor of the GUI element: puts back the root object's vtable and frees the memory when
   bit 0 of the flags argument is set. */
void func_003EE0B0(u8 *element, s32 destroy_flags) { *(u8 **)(element + 8) = D_001D9670; if (destroy_flags & 1) func_003F2738(element); }
/* localdecomp:end func_003EE0B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EE0E0);
