#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void mpeg_convert_picture();
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_convert_large_picture */
extern s32 func_00126E38(s32);
extern s32 func_00126DD0(s32);
extern s32 func_00125F90(s32, s32);
extern s32 func_0012CD60(void);
extern s32 mpeg_report_error();
extern s32 mpeg_dispatch_callback(s32, s32 *);
int func_0012CD60(void);
int func_0012CDB0(void);
typedef struct IpuOutputTransfer {
    volatile s32 done;
    s32 err;
    s32 size;
    s32 addr;
    s32 chunks;
} IpuOutputTransfer;
typedef struct MpegHandle {
    u8 pad0[0x868];
    void *handle;
} MpegHandle;
extern s32 func_00125F80();
extern void func_001448A8();
extern char mpeg_conversion_error[];

/* mpeg_convert_large_picture: Convert macroblocks to destination in chunks of up to 1023. Wait
 * for channel 3 interrupts to finish the output and report errors to decoder. */
void mpeg_convert_large_picture(MpegHandle *decoder, u32 destination, s32 macroblocks)
{
    s32 event[8];
    IpuOutputTransfer transfer;
    s32 handler;
    s32 restoreInterrupts;

    transfer.chunks = macroblocks / 0x3FF + 1;
    transfer.size = macroblocks;
    transfer.addr = (destination + 0xFFC00) & 0xFFFFFFF;
    transfer.err = 0;
    transfer.done = 0;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    handler = func_00125F80(3, func_001448A8, 0, &transfer);
    *(volatile u32 *)0x1000E010 = 8;
    func_00126E38(3);
    restoreInterrupts = func_0012CD60();
    {
        volatile u32 *madr = (volatile u32 *)0x1000B010;
        volatile u32 *qwc = (volatile u32 *)0x1000B020;
        volatile u32 *chcr = (volatile u32 *)0x1000B000;
        *madr = destination & 0xFFFFFFF;
        *qwc = 0xFFC0;
        *chcr = 0x100;
    }
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    *(volatile u32 *)0x10002000 = 0x700003FF;
    event[0] = 4;
    mpeg_dispatch_callback((s32)decoder->handle, event);
    while (transfer.done < transfer.chunks) {
    }
    if (transfer.err) {
        mpeg_report_error(decoder, mpeg_conversion_error);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    func_00126DD0(3);
    func_00125F90(3, handler);
}
/* localdecomp:end mpeg_convert_large_picture */

/* localdecomp:start mpeg_convert_picture */
extern void func_001264E0(s32);

extern s32 func_00125F80();
typedef struct {
    s32 type;
    s32 pad4;
    long pts;
    long dts;
} MpegDmaEvent;
typedef struct {
    u32 size;
    u32 addr;
} IpuInputTransfer;
typedef struct {
    u32 addr;
    u8 pad4[0xC - 4];
    s32 columns;
    s32 rows;
} MpegSource;
typedef struct {
    u8 padEC[0xEC];
    u32 output;
    u8 padF0[0x828 - 0xF0];
    s32 needBits;
    u32 commandClass;
    u8 pad830[0x868 - 0x830];
    s32 handle;
} MpegConversion;

/* cmd_136D50: Issue command and save its class and lookahead state in ctx. */
static inline void cmd_136D50(MpegConversion *ctx, u32 command)
{
    u32 type;

    *(volatile u32 *)0x10002000 = command;
    type = command & 0xF0000000;
    ctx->commandClass = type;
    if (type == 0x20000000 || type == 0x30000000 || type == 0x40000000) {
        ctx->needBits = 0;
    } else {
        ctx->needBits = 1;
    }
}
/* csc_136D50: Start one color conversion of macroblocks into destination and notify ctx through
 * event 4. */
static inline void csc_136D50(MpegConversion *ctx, u32 destination, s32 macroblocks)
{
    s32 restoreInterrupts;
    s32 event[8];
    u32 quadwords = (u32)macroblocks << 6;

    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000B010 = destination & 0xFFFFFFF;
    *(volatile u32 *)0x1000B020 = quadwords;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    cmd_136D50(ctx, macroblocks | 0x70000000);
    event[0] = 4;
    mpeg_dispatch_callback(ctx->handle, event);
    while ((*(volatile u32 *)0x1000B000 >> 8) & 1) {
    }
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
}

/* mpeg_convert_picture: Feed src to the IPU and convert to the output on ctx. Use a DMA
 * interrupt for input over 65535 quadwords and split large output commands. */
void mpeg_convert_picture(MpegConversion *ctx, MpegSource *src)
{
    extern void func_001264E0(s32);
    extern s32 func_00125F80();
    extern s32 func_00126E38(s32);
    extern s32 func_00126DD0(s32);
    extern s32 func_00125F90(s32, s32);
    extern void mpeg_convert_large_picture();
    extern void func_001449F0();
    MpegDmaEvent event;
    IpuInputTransfer transfer;
    s32 macroblocks;
    s32 small;
    s32 handler;
    s32 restoreInterrupts;
    u32 mask;
    u32 maxQuadwords;

    event.type = 2;
    macroblocks = src->columns * src->rows;
    mpeg_dispatch_callback(ctx->handle, (s32 *)&event);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    small = macroblocks < 0x400;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = 0;
    ctx->needBits = 1;
    ctx->commandClass = 0;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    func_001264E0(0);
    mask = 0xFFFFFFF;
    transfer.addr = src->addr & mask;
    transfer.size = macroblocks * 0x18;
    maxQuadwords = 0xFFFF;
    if (maxQuadwords < transfer.size) {
        handler = func_00125F80(4, func_001449F0, 0, &transfer);
        *(volatile u32 *)0x1000E010 = 0x10;
        func_00126E38(4);
        restoreInterrupts = func_0012CD60();
        *(volatile u32 *)0x1000B410 = transfer.addr;
        *(volatile u32 *)0x1000B420 = maxQuadwords;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (restoreInterrupts) {
            func_0012CDB0();
        }
        transfer.addr = (transfer.addr + 0xFFFF0) & mask;
        transfer.size = transfer.size - maxQuadwords;
        if (small) {
            csc_136D50(ctx, ctx->output, macroblocks);
        } else {
            mpeg_convert_large_picture(ctx, ctx->output, macroblocks);
        }
        func_00126DD0(4);
        func_00125F90(4, handler);
    } else {
        restoreInterrupts = func_0012CD60();
        *(volatile u32 *)0x1000B410 = src->addr & mask;
        *(volatile u32 *)0x1000B420 = transfer.size;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (restoreInterrupts) {
            func_0012CDB0();
        }
        transfer.size = 0;
        if (small) {
            csc_136D50(ctx, ctx->output, macroblocks);
        } else {
            mpeg_convert_large_picture(ctx, ctx->output, macroblocks);
        }
    }
    event.type = 3;
    mpeg_dispatch_callback(ctx->handle, (s32 *)&event);
}
/* localdecomp:end mpeg_convert_picture */

/* mpeg_conversion_output_interrupt: Handle channel 3 completion during a multi-part conversion.
 * The caller supplies the output transfer record and waits for its completion count. */
ASM_FUNC("asm/mp_core/handwritten", func_001448A8);
/* mpeg_conversion_input_interrupt: Continue a large IPU input transfer from the channel 4
 * interrupt using the remaining address and quadword count. */
ASM_FUNC("asm/mp_core/handwritten", func_001449F0);
TEXT_FILL(1);
LINKER_REMNANT("asm/mp_core/remnants", func_00144AC8);
