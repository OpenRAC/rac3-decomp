#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_error_format.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_movie.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void mpeg_error_format(void *s, char *fmt, int x);
extern void sce_ipu_restart_dma(u8 *);
/* --- end of declarations from other files --- */

extern void sce_ipu_stop_dma(struct SceIpuStopWords *);

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
extern s32 _Error();
int mpeg_get_bits_001345A8(void *s, int n);
int DIntr(void);
int EIntr(void);
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);
extern s32 EIntr(void);

/* localdecomp:start func_0013A150 */
/* Formats fmt with one argument into a 256-byte buffer and reports the result as an MPEG error. */
void mpeg_error_format(void *decoder, char *fmt, int arg) {
    char message[0x100];
    ksnprintf(message, 0x100, fmt, arg);
    _Error(decoder, message);
}
/* localdecomp:end func_0013A150 */

/* localdecomp:start func_0013A190 */
/* Writes chcr to the control register of DMA channel 3 (IPU output) while the DMA controller is
   suspended and interrupts are disabled. Used to start or stop the channel. */
void set_ipu_from_dma_chcr(s32 chcr) {
    s32 interrupts_were_enabled;
    interrupts_were_enabled = DIntr();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B000 = chcr;
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_enabled != 0) {
        EIntr();
    }
}
/* localdecomp:end func_0013A190 */

/* localdecomp:start func_0013A208 */
/* Writes chcr to the control register of DMA channel 4 (IPU input) while the DMA controller is
   suspended and interrupts are disabled. Used to start or stop the channel. */
void set_ipu_to_dma_chcr(s32 chcr) {
    s32 interrupts_were_enabled;
    interrupts_were_enabled = DIntr();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B400 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_enabled != 0) {
        EIntr();
    }
}
/* localdecomp:end func_0013A208 */

/* localdecomp:start func_0013A280 */
extern void set_ipu_to_dma_chcr(s32);
extern void set_ipu_from_dma_chcr(s32);

/* Stops the IPU's DMA channels and saves what is needed to resume them. The nine words are:
   channel 4 MADR, TADR, QWC and CHCR, channel 3 MADR, QWC and CHCR, then the IPU bit position
   and control registers. */
void sce_ipu_stop_dma(struct SceIpuStopWords *state)
{
    struct SceIpuStopWords *words = state;

    set_ipu_to_dma_chcr(1);
    words->unk_00 = *(volatile u32 *)0x1000B410;
    words->unk_04 = *(volatile u32 *)0x1000B430;
    words->unk_08 = *(volatile u32 *)0x1000B420;
    words->unk_0C = *(volatile u32 *)0x1000B400;
    /* Wait for the IPU's output FIFO to empty before stopping channel 3. */
    while (*(volatile u32 *)0x10002010 & 0xF0) {
    }
    set_ipu_from_dma_chcr(0);
    words->unk_10 = *(volatile u32 *)0x1000B010;
    words->unk_14 = *(volatile u32 *)0x1000B020;
    words->unk_18 = *(volatile u32 *)0x1000B000;
    words->unk_1C = *(volatile u32 *)0x10002020;
    words->unk_20 = *(volatile u32 *)0x10002010;
}
/* localdecomp:end func_0013A280 */

/* localdecomp:start func_0013A368 */

extern void set_ipu_from_dma_chcr_0013A368(u32);
extern void set_ipu_to_dma_chcr_0013A368(u32);

/* Restarts the IPU and its DMA channels from a state saved by the stop routine. The input
   channel is rewound by the quadwords the IPU had taken but not used, and the IPU's bit position
   is set again. */
void sce_ipu_restart_dma(u8 *state) {
    IpuSavedState *saved = (IpuSavedState *)state;
    u32 bit_position = saved->ipubp;
    u32 clear_command = bit_position & 0x7F;
    u32 fifo_qwords = ((bit_position >> 16) & 3) + ((bit_position >> 8) & 0xF);
    u32 madr = saved->d4madr - fifo_qwords * 16;
    u32 qwc = saved->d4qwc + fifo_qwords;

    if (saved->d3madr != 0 && saved->d3qwc != 0) {
        *(volatile u32 *)0x1000B010 = saved->d3madr;
        *(volatile u32 *)0x1000B020 = saved->d3qwc;
        set_ipu_from_dma_chcr_0013A368(saved->d3chcr | 0x100);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = clear_command;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    if (madr != 0 && qwc != 0) {
        *(volatile u32 *)0x1000B410 = madr;
        *(volatile u32 *)0x1000B430 = saved->d4tadr;
        *(volatile u32 *)0x1000B420 = qwc;
        set_ipu_to_dma_chcr_0013A368(saved->d4chcr | 0x100);
    }
}
/* localdecomp:end func_0013A368 */
