#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* mp_mpeg_mc_luma_copy_integer: Write the whole-pixel luma prediction to the block. Inferred
 * from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140548);
/* mp_mpeg_mc_chroma_copy_integer: Write the whole-pixel chroma prediction to the block.
 * Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_001405C0);
/* mp_mpeg_mc_luma_copy_half_y: Write the vertical half-pixel luma prediction to the block.
 * Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140658);
/* mp_mpeg_mc_chroma_copy_half_y: Write the vertical half-pixel chroma prediction to the block.
 * Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140710);
/* mp_mpeg_mc_luma_copy_half_x: Write the horizontal half-pixel luma prediction to the block.
 * Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_001407E0);
/* mp_mpeg_mc_chroma_copy_half_x: Write the horizontal half-pixel chroma prediction to the
 * block. Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140890);
/* mp_mpeg_mc_luma_copy_half_xy: Write the two-axis half-pixel luma prediction to the block.
 * Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140948);
/* mp_mpeg_mc_chroma_copy_half_xy: Write the two-axis half-pixel chroma prediction to the block.
 * Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140A40);
/* mp_mpeg_mc_luma_avg_integer: Average the whole-pixel luma prediction with the existing block.
 * Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140B40);
/* mp_mpeg_mc_chroma_avg_integer: Average the whole-pixel chroma prediction with the existing
 * block. Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140BE0);
/* mp_mpeg_mc_luma_avg_half_y: Average the vertical half-pixel luma prediction with the existing
 * block. Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140C90);
/* mp_mpeg_mc_chroma_avg_half_y: Average the vertical half-pixel chroma prediction with the
 * existing block. Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140D70);
/* mp_mpeg_mc_luma_avg_half_x: Average the horizontal half-pixel luma prediction with the
 * existing block. Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140E58);
/* mp_mpeg_mc_chroma_avg_half_x: Average the horizontal half-pixel chroma prediction with the
 * existing block. Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00140F30);
/* mp_mpeg_mc_luma_avg_half_xy: Average the two-axis half-pixel luma prediction with the
 * existing block. Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00141000);
/* mp_mpeg_mc_chroma_avg_half_xy: Average the two-axis half-pixel chroma prediction with the
 * existing block. Inferred from the parallel MPEG routines in boot_elf. */
ASM_FUNC("asm/mp_core/handwritten", func_00141120);
