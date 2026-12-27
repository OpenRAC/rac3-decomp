#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_abort_ipu_dma.h"
#include "structs/globals_movie.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void mpeg_abort_ipu_dma(void);
extern void mpeg_abort_ipu_dma();
extern void mpeg_abort_ipu_dma(void);
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
int mpeg_get_bits_001345A8(void *s, int n);
int DIntr(void);
int EIntr(void);
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);

/* localdecomp:start func_00139F90 */
extern s32 EIntr(void);

/* Aborts the IPU transfers: with interrupts off and DMA suspended, stops the IPU's two DMA
   channels, then clears their counts and resets the IPU. */
void mpeg_abort_ipu_dma(void) {
    s32 interrupts_were_on;
    volatile s32 *dma_enable_read;
    volatile s32 *dma_enable_write;

    interrupts_were_on = DIntr();
    dma_enable_read = (volatile s32 *)0x1000F520;
    dma_enable_write = (volatile s32 *)0x1000F590;
    *dma_enable_write = *dma_enable_read | 0x10000;
    *(volatile s32 *)0x1000B000 = 0;
    *(volatile s32 *)0x1000B400 = 0;
    *dma_enable_write = *dma_enable_read & 0xFFFEFFFF;
    if (interrupts_were_on != 0) {
        EIntr();
    }
    *(volatile s32 *)0x1000B020 = 0;
    *(volatile s32 *)0x1000B420 = 0;
    *(volatile s32 *)0x10002010 = 0x40000000;
}
/* localdecomp:end func_00139F90 */
