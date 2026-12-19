#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
typedef struct { u8 pad[0x10]; u8 *base; s16 h14; s16 h16; s16 h18; s16 h1A; s16 h1C; s16 h1E; } E_3C8ED0;
extern void func_00293A38(E_3C8ED0 *, s32, u8 *);
extern void func_002934B0(void);
extern s32 func_00293558(u8 *, u8 *, s32);
extern s32 func_00293750(s32, u8 *, u8 *, u8 *, s32);
typedef E_3C8ED0 E_3C9078;
extern void func_00293A38(E_3C9078 *, s32, u8 *);
extern void func_00293650(s32, u8 *, u8 *, u8 *);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_002934A8);
ASM_FUNC("asm/mp_core/handwritten", func_002934B0);
ASM_FUNC("asm/mp_core/handwritten", func_00293558);
ASM_FUNC("asm/mp_core/handwritten", func_00293650);
ASM_FUNC("asm/mp_core/handwritten", func_00293750);
ASM_FUNC("asm/mp_core/handwritten", func_00293A38);
LINKER_REMNANT("asm/mp_core/remnants", func_00293B28);
