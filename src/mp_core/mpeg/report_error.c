#include "common.h"
#include "structs/mp_core_records.h"
#include "vu0.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void mpeg_format_error(void *s, char *fmt, int x);
extern s32 mpeg_report_error();
extern void ipu_load_default_tables(void);
extern void ipu_restore_state(u8 *);
/* --- end of declarations from other files --- */

extern void ipu_save_state(struct IpuSaveRecord *);

/* localdecomp:start mpeg_report_error */
typedef struct {
    /* 0x000 */ u8 pad[0xC];
    /* 0x00C */ s32 onError;
    /* 0x010 */ u8 pad2[0x858];
    /* 0x868 */ s32 handle;
} ReportErrorMpegReporter;
extern s32 mpeg_dispatch_callback(s32, s32 *);
extern s32 mpeg_print_error(s32);
/*
 * Send message through decoder callback zero or print it by default. Return the callback or
 * fallback result.
 */
s32 mpeg_report_error(ReportErrorMpegReporter *decoder, s32 message) {
    s32 handle = decoder->handle;
    if (handle != 0 && decoder != 0 && decoder->onError != 0) {
        s32 event[2];
        event[1] = message;
        event[0] = 0;
        return mpeg_dispatch_callback(handle, event);
    }
    return mpeg_print_error(message);
}
/* localdecomp:end mpeg_report_error */

/* localdecomp:start mpeg_format_error */
int debug_snprintf(char *buf, int n, const char *fmt, ...);
/* Format value using fmt into a 256-byte message and report it on decoder. */
void mpeg_format_error(void *decoder, char *fmt, int value) {
    char message[0x100];
    debug_snprintf(message, 0x100, fmt, value);
    mpeg_report_error(decoder, message);
}
/* localdecomp:end mpeg_format_error */

/* localdecomp:start ipu_set_output_control */
extern s32 func_0012CD60(void);
int func_0012CD60(void);
int func_0012CDB0(void);
extern s32 func_0012CDB0(void);
/* Suspend DMA while writing control to the IPU output channel. */
void ipu_set_output_control(s32 control) {
    s32 restoreInterrupts;
    restoreInterrupts = func_0012CD60();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B000 = control;
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & 0xFFFEFFFF;
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
}
/* localdecomp:end ipu_set_output_control */

/* localdecomp:start ipu_set_input_control */
/* Suspend DMA while writing control to the IPU input channel. */
void ipu_set_input_control(s32 control) {
    s32 restoreInterrupts;
    restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B400 = control;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
}
/* localdecomp:end ipu_set_input_control */

/* localdecomp:start ipu_save_state */
extern void ipu_set_input_control(s32);
extern void ipu_set_output_control(s32);

/*
 * Stop input and drain the output FIFO before saving both DMA channels and the IPU bit position in
 * buffer.
 */
void ipu_save_state(struct IpuSaveRecord *buffer)
{
    struct IpuSaveRecord *state = buffer;

    ipu_set_input_control(1);
    state->unk_00 = *(volatile u32 *)0x1000B410;
    state->unk_04 = *(volatile u32 *)0x1000B430;
    state->unk_08 = *(volatile u32 *)0x1000B420;
    state->unk_0C = *(volatile u32 *)0x1000B400;
    while (*(volatile u32 *)0x10002010 & 0xF0) {
    }
    ipu_set_output_control(0);
    state->unk_10 = *(volatile u32 *)0x1000B010;
    state->unk_14 = *(volatile u32 *)0x1000B020;
    state->unk_18 = *(volatile u32 *)0x1000B000;
    state->unk_1C = *(volatile u32 *)0x10002020;
    state->unk_20 = *(volatile u32 *)0x10002010;
}
/* localdecomp:end ipu_save_state */

/* localdecomp:start ipu_restore_state */

extern void ipu_set_output_control_001479E8(u32);
extern void ipu_set_input_control_001479E8(u32);

/*
 * Resume DMA from buffer. Back up the input address by the quadwords held in the IPU and restore
 * the bit offset.
 */
void ipu_restore_state(u8 *buffer) {
    IpuSavedState *state = (IpuSavedState *)buffer;
    u32 bitPointer = state->ipubp;
    u32 bitOffset = bitPointer & 0x7F;
    u32 bufferedQuadwords = ((bitPointer >> 16) & 3) + ((bitPointer >> 8) & 0xF);
    u32 madr = state->d4madr - bufferedQuadwords * 16;
    u32 qwc = state->d4qwc + bufferedQuadwords;

    if (state->d3madr != 0 && state->d3qwc != 0) {
        *(volatile u32 *)0x1000B010 = state->d3madr;
        *(volatile u32 *)0x1000B020 = state->d3qwc;
        ipu_set_output_control_001479E8(state->d3chcr | 0x100);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = bitOffset;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    if (madr != 0 && qwc != 0) {
        *(volatile u32 *)0x1000B410 = madr;
        *(volatile u32 *)0x1000B430 = state->d4tadr;
        *(volatile u32 *)0x1000B420 = qwc;
        ipu_set_input_control_001479E8(state->d4chcr | 0x100);
    }
}
/* localdecomp:end ipu_restore_state */

/* localdecomp:start ipu_sync */
/*
 * Wait for idle in mode 0 or poll in mode 1. Return the busy bit when polling and zero otherwise.
 */
s32 ipu_sync(s32 mode) {
    s32 busy = 0;
    switch (mode) {
    case 0:
        while (*(volatile s32 *)0x10002010 < 0) {
        }
        busy = 0;
        break;
    case 1:
        busy = *(volatile u32 *)0x10002010 >> 31;
        break;
    }
    return busy;
}
/* localdecomp:end ipu_sync */

/* localdecomp:start ipu_set_init_control */
int func_0012CD60(void);
int func_0012CDB0(void);
/* Write control to the input DMA channel with DMA suspended during IPU initialization. */
void ipu_set_init_control(s32 control) {
    s32 restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B400 = control;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
}
/* localdecomp:end ipu_set_init_control */

/* localdecomp:start ipu_load_default_tables */
extern volatile vu0_q ipu_default_quantizers[];
extern vu0_q ipu_default_color_table[];
void ipu_set_init_control(int x);

#define IPU_CMD_147C18 (*(volatile u32 *)0x10002000)
#define IPU_CTRL_147C18 (*(volatile s32 *)0x10002010)
#define IPU_IN_147C18 (*(volatile vu0_q *)0x10007010)

/*
 * Reset the IPU and feed both quantization matrices and the color lookup table through the input
 * FIFO.
 */
void ipu_load_default_tables(void)
{
    ipu_set_init_control(1);
    IPU_CTRL_147C18 = 0x40000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CMD_147C18 = 0;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_IN_147C18 = ipu_default_quantizers[0];
    IPU_IN_147C18 = ipu_default_quantizers[1];
    IPU_IN_147C18 = ipu_default_quantizers[2];
    IPU_IN_147C18 = ipu_default_quantizers[3];
    IPU_IN_147C18 = ipu_default_quantizers[4];
    IPU_IN_147C18 = ipu_default_quantizers[4];
    IPU_IN_147C18 = ipu_default_quantizers[4];
    IPU_IN_147C18 = ipu_default_quantizers[4];
    IPU_CMD_147C18 = 0x50000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CMD_147C18 = 0x58000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_IN_147C18 = ipu_default_color_table[0];
    IPU_IN_147C18 = ipu_default_color_table[1];
    IPU_CMD_147C18 = 0x60000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CMD_147C18 = 0x90000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CTRL_147C18 = 0x40000000;
    while (IPU_CTRL_147C18 < 0) {
    }
    IPU_CMD_147C18 = 0;
    while (IPU_CTRL_147C18 < 0) {
    }
}
/* localdecomp:end ipu_load_default_tables */
