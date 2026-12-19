#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* The switch starts at 00294450, like the boot routine at 003A5998. */
LINKER_REMNANT("asm/mp_core/remnants", func_00294448);

/* localdecomp:start func_00294450 */
typedef unsigned int Q_00294450 __attribute__((mode(TI)));

void func_00294450(u8 *object, u32 type, void *value) {
    switch (type) {
    case 3:
        *(s32 *)(object + 0xC) = *(s32 *)value;
        break;
    case 0:
        *(Q_00294450 *)(object + 0x40) = *(Q_00294450 *)value;
        break;
    case 1:
        *(Q_00294450 *)(object + 0x50) = *(Q_00294450 *)value;
        break;
    case 2:
        *(f32 *)(object + 8) = *(f32 *)value;
        break;
    case 4:
        *(s32 *)(object + 0x10) = *(s32 *)value;
        break;
    case 5:
        *(void **)(object + 0x14) = value;
        break;
    case 6:
        *(s32 *)(object + 0x18) = *(s32 *)value;
        break;
    }
}
/* localdecomp:end func_00294450 */
LINKER_REMNANT("asm/mp_core/remnants", func_002944D0);
