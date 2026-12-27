#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void shrub_lights_apply(void *);
extern u32 light_pieces_gather_shrubs(u32, u32, s32, void *);
extern s32 light_pieces_release_shrubs(s32, s32, s32);
extern s32 build_tie_texture_dma(s32);
void shrub_proc();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003DEF90);

ASM_FUNC("asm/handwritten", func_003E0868);

ASM_FUNC("asm/handwritten", func_003E0B10);

ASM_FUNC("asm/handwritten", func_003E10C0);

ASM_FUNC("asm/handwritten", func_003E1238);
