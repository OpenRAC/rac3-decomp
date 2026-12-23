#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } O_3E8420;
extern u8 D_001D96D8[];
extern void **func_003E74A0();
/* localdecomp:start func_003EDD40 */
extern u8 D_001D96D8[];
extern void **func_003E74A0();
extern void func_003EDE88(void *, s32, s32);
extern void func_003EDEC0(void *, s32, s32);
extern void func_003EDF20(void *, f32, f32);
extern void func_003EDF48(void *, f32, f32);
/* Constructs a GUI element with the defaults: visible, centered in its parent at full size,
   alignment 3 on both axes, and a translucent black drop shadow offset by 0.005 that starts
   switched off. Returns the element. */
O_3E8420 *func_003EDD40(O_3E8420 *element) {
    func_003E74A0(element);
    element->f8 = D_001D96D8;
    element->f28 = 0x80808080;
    element->f10 = 0;
    element->f14 = 0;
    element->f18 = 0;
    element->f1C = 0;
    element->f20 = 0;
    element->f24 = 0;
    /* Flag 1 is visible, 0x40 (cleared below) draws the drop shadow. */
    func_003EDE88(element, 1, 1);
    func_003EDE88(element, 2, 0);
    func_003EDE88(element, 4, 1);
    func_003EDE88(element, 8, 1);
    func_003EDE88(element, 0x20, 0);
    func_003EDE88(element, 0x10, 0);
    func_003EDE88(element, 0x40, 0);
    func_003EDE88(element, 0x80, 0);
    func_003EDE88(element, 0x100, 0);
    func_003EDEC0(element, 3, 3);
    func_003EDF20(element, 0.5f, 0.5f);
    func_003EDF48(element, 1.0f, 1.0f);
    element->f28 = 0x40000000;
    element->f20 = 0.005f;
    element->f24 = 0.005f;
    return element;
}
/* localdecomp:end func_003EDD40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EDE80);
