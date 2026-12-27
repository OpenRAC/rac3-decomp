#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/132b98.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

void mpeg_error_format(void *s, char *fmt, int x);
void _getAllRefs(SkipMb0View *s, int x, int y, int flags, int mode, int *mv, int *fs, int *dmvec);
void mpeg_start_reference_fetch();
extern void mpeg_add_prediction_idct();
int mpeg_decode_slice_boot(void *s, int n);
void mpeg_ipu_sync(void *s);
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);
void mpeg_recover_from_bdec_error(void *s);
void _doMC(void *s, int first);
extern void mpeg_abort_ipu_dma();
extern void mpeg_recover_from_bdec_error();
#define IPU_CMD_131908 ((volatile u32 *)0x10002000)
#define IPU_BP_131908  ((volatile u32 *)0x10002020)
#define IPU_TOP_131908 ((volatile s64 *)0x10002030)
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);
extern void mpeg_abort_ipu_dma(void);

ASM_FUNC("asm/boot_elf/handwritten", func_00132B98);

ASM_FUNC("asm/boot_elf/handwritten", func_00132C84);
