#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0029C5B8(u8 *, s32, u8 *);
extern void func_0029C6F0();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029C5B8 */
#include "vu0.h"
extern void func_0029E078(u8 *, s32, s32 *, u8 *);
extern void func_00280280(f32 *, void *, f32);
extern void func_002808B8(f32 *, void *);
extern void func_00280920();

/* Port of frontbin's func_003C2EC0. */
void func_0029C5B8(u8 *a, s32 b, u8 *out) {
    s32 loc;
    f32 buf[16];
    f32 scale;
    loc = b;
    scale = *(f32 *)(a + 0x2C) * 0.0009765625f;
    func_0029E078(a, 1, &loc, out);
    func_00280280((f32 *)(out + 0x30), out + 0x30, scale);
    func_002808B8(buf, a + 0xC0);
    func_00280920(out, buf, out);
    vec_add_ba(out + 0x30, out + 0x30, a + 0x10);
}
/* localdecomp:end func_0029C5B8 */
LINKER_REMNANT("asm/mp_core/remnants", func_0029C650);
/* Uses the assembler temporary as a color component across shifts and stores, boot_elf 003C7368. */
ASM_FUNC("asm/mp_core/handwritten", func_0029C6B8);
LINKER_REMNANT("asm/mp_core/remnants", func_0029C6E8);
ASM_FUNC("asm/mp_core/handwritten", func_0029C6F0);
