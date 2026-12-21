#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void ipu_abort_dma(void);
void mpeg_reset_after_error(void *s);
extern void ipu_abort_dma();
extern void mpeg_reset_after_error();
extern void ipu_abort_dma(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_print_error */
extern u8 mpeg_default_error_format[];
extern void func_00128BF0(void *, s32);
/* mpeg_print_error: Print message through the default MPEG diagnostic format. */
void mpeg_print_error(s32 message) {
    func_00128BF0(mpeg_default_error_format, message);
}
/* localdecomp:end mpeg_print_error */

/* localdecomp:start ipu_abort_dma */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

/* ipu_abort_dma: Stop both IPU DMA channels, clear their counts and reset the IPU after a
 * decode failure. */
void ipu_abort_dma(void) {
    s32 restoreInterrupts;
    volatile s32 *enableRead;
    volatile s32 *enableWrite;

    restoreInterrupts = func_0012CD60();
    enableRead = (volatile s32 *)0x1000F520;
    enableWrite = (volatile s32 *)0x1000F590;
    *enableWrite = *enableRead | 0x10000;
    *(volatile s32 *)0x1000B000 = 0;
    *(volatile s32 *)0x1000B400 = 0;
    *enableWrite = *enableRead & 0xFFFEFFFF;
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
    *(volatile s32 *)0x1000B020 = 0;
    *(volatile s32 *)0x1000B420 = 0;
    *(volatile s32 *)0x10002010 = 0x40000000;
}
/* localdecomp:end ipu_abort_dma */

/* localdecomp:start mpeg_reset_after_error */
extern s32 mpeg_report_error();
extern s32 func_0012CD60(void);
extern s32 mpeg_dispatch_callback(s32, s32 *);
int func_0012CD60(void);
int func_0012CDB0(void);
extern s32 func_0012CDB0(void);
extern char mpeg_ipu_error_message[];
typedef struct { u8 pad[0x868]; void *handle; } MpegErrorState;

typedef struct { s32 type; s32 pad4; long pts; long dts; } MpegErrorEvent;

/* mpeg_reset_after_error: Report the IPU error on context. Reset between suspend and resume
 * events, then cancel output DMA. */
void mpeg_reset_after_error(void *context) {
    MpegErrorState *decoder = context;
    MpegErrorEvent event;
    s32 restoreInterrupts;

    ((void (*)(void *, char *))mpeg_report_error)(decoder, mpeg_ipu_error_message);
    event.type = 2;
    mpeg_dispatch_callback((s32)decoder->handle, (s32 *)&event);
    *(volatile s32 *)0x10002010 = 0x40000000;   /* IPU_CTRL */
    event.type = 3;
    mpeg_dispatch_callback((s32)decoder->handle, (s32 *)&event);
    restoreInterrupts = func_0012CD60();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;   /* D_ENABLEW = D_ENABLER | ... */
    *(volatile s32 *)0x1000B000 = 0;            /* D3_CHCR */
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & 0xFFFEFFFF;
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
    *(volatile s32 *)0x1000B020 = 0;            /* D4_CHCR */
}
/* localdecomp:end mpeg_reset_after_error */
