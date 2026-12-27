#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/do_csc2.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void flush_cache_syscall(s32);
extern s32 unmask_dma_interrupt_boot(s32);
extern s32 mask_dma_interrupt_boot(s32);
extern s32 remove_dmac_handler_syscall(s32, s32);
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
extern s32 _Error();
int mpeg_get_bits_001345A8(void *s, int n);
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);
int DIntr(void);
int EIntr(void);
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);

/* localdecomp:start func_00136B90 */
typedef struct IpuOutputTransfer {
    volatile s32 done;
    s32 err;
    s32 size;
    s32 addr;
    s32 n;
} IpuOutputTransfer;
typedef struct MpegConvertState {
    u8 pad0[0x868];
    void *unk_868;
} MpegConvertState;
extern s32 add_dmac_handler_arg_syscall();
extern void func_00137228();
extern char csc_handler_error_message[];

/* Color-converts `mb_count` macroblocks with the IPU into the buffer at `out_addr`, in runs of
   1023 macroblocks driven by the output DMA's interrupt handler, and runs callback 4 while it
   waits. */
void do_csc2(MpegConvertState *mp, u32 out_addr, s32 mb_count)
{
    s32 callback_data[8];
    IpuOutputTransfer transfer;
    s32 handler_id;
    s32 interrupts_were_on;

    transfer.n = mb_count / 0x3FF + 1;
    transfer.size = mb_count;
    transfer.addr = (out_addr + 0xFFC00) & 0xFFFFFFF;
    transfer.err = 0;
    transfer.done = 0;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    handler_id = add_dmac_handler_arg_syscall(3, func_00137228, 0, &transfer);
    *(volatile u32 *)0x1000E010 = 8;
    unmask_dma_interrupt_boot(3);
    interrupts_were_on = DIntr();
    {
        volatile u32 *madr = (volatile u32 *)0x1000B010;
        volatile u32 *qwc = (volatile u32 *)0x1000B020;
        volatile u32 *chcr = (volatile u32 *)0x1000B000;
        *madr = out_addr & 0xFFFFFFF;
        *qwc = 0xFFC0;
        *chcr = 0x100;
    }
    if (interrupts_were_on) {
        EIntr();
    }
    *(volatile u32 *)0x10002000 = 0x700003FF;
    callback_data[0] = 4;
    mpeg_dispatch_callback_boot((s32)mp->unk_868, callback_data);
    while (transfer.done < transfer.n) {
    }
    if (transfer.err) {
        _Error(mp, csc_handler_error_message);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    mask_dma_interrupt_boot(3);
    remove_dmac_handler_syscall(3, handler_id);
}
/* localdecomp:end func_00136B90 */

/* localdecomp:start func_00136D50 */
typedef struct {
    u32 addr;
    u8 pad4[0xC - 4];
    s32 w;
    s32 h;
} MpegSource;
typedef struct {
    u8 padEC[0xEC];
    u32 unk_EC;
    u8 padF0[0x828 - 0xF0];
    s32 need_bits;
    u32 command_class;
    u8 pad830[0x868 - 0x830];
    s32 handle;
} MpegConversion;

/* Writes a command to the IPU and records its command code, noting for codes 2, 3 and 4 that the
   flag at f828 is 0 and otherwise 1. */
static inline void cmd_136D50(MpegConversion *ctx, u32 command)
{
    u32 command_code;

    *(volatile u32 *)0x10002000 = command;
    command_code = command & 0xF0000000;
    ctx->command_class = command_code;
    if (command_code == 0x20000000 || command_code == 0x30000000 || command_code == 0x40000000) {
        ctx->need_bits = 0;
    } else {
        ctx->need_bits = 1;
    }
}
/* Color-converts fewer than 1024 macroblocks in one run: starts the output DMA, issues the IPU
   conversion command and waits for both to finish, running callback 4 meanwhile. */
static inline void csc_136D50(MpegConversion *ctx, u32 out_addr, s32 mb_count)
{
    s32 interrupts_were_on;
    s32 callback_data[8];
    u32 qword_count = mb_count << 6;

    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    interrupts_were_on = DIntr();
    *(volatile u32 *)0x1000B010 = out_addr & 0xFFFFFFF;
    *(volatile u32 *)0x1000B020 = qword_count;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (interrupts_were_on) {
        EIntr();
    }
    cmd_136D50(ctx, mb_count | 0x70000000);
    callback_data[0] = 4;
    mpeg_dispatch_callback_boot(ctx->handle, callback_data);
    while ((*(volatile u32 *)0x1000B000 >> 8) & 1) {
    }
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
}

/* Converts a whole decoded picture to RGB with the IPU. Resets the IPU command state, feeds the
   macroblocks in by DMA (with an interrupt handler when they need more than one transfer) and
   runs callbacks 2 and 3 before and after. */
void mpeg_convert_picture_boot(MpegConversion *ctx, MpegSource *src)
{
    extern void flush_cache_syscall(s32);
    extern s32 add_dmac_handler_arg_syscall();
    extern s32 unmask_dma_interrupt_boot(s32);
    extern s32 mask_dma_interrupt_boot(s32);
    extern s32 remove_dmac_handler_syscall(s32, s32);
    extern void do_csc2();
    extern void func_00137370();
    MpegCallbackEvent callback_data;
    IpuInputTransfer input_dma;
    s32 mb_count;
    s32 single_run;
    s32 handler_id;
    s32 interrupts_were_on;
    u32 mask;
    u32 max_qwords;

    callback_data.type = 2;
    mb_count = src->w * src->h;
    mpeg_dispatch_callback_boot(ctx->handle, (s32 *)&callback_data);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    single_run = mb_count < 0x400;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = 0;
    ctx->need_bits = 1;
    ctx->command_class = 0;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    flush_cache_syscall(0);
    mask = 0xFFFFFFF;
    input_dma.addr = src->addr & mask;
    input_dma.size = mb_count * 0x18;
    max_qwords = 0xFFFF;
    if (max_qwords < input_dma.size) {
        handler_id = add_dmac_handler_arg_syscall(4, func_00137370, 0, &input_dma);
        *(volatile u32 *)0x1000E010 = 0x10;
        unmask_dma_interrupt_boot(4);
        interrupts_were_on = DIntr();
        *(volatile u32 *)0x1000B410 = input_dma.addr;
        *(volatile u32 *)0x1000B420 = max_qwords;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (interrupts_were_on) {
            EIntr();
        }
        input_dma.addr = (input_dma.addr + 0xFFFF0) & mask;
        input_dma.size = input_dma.size - max_qwords;
        if (single_run) {
            csc_136D50(ctx, ctx->unk_EC, mb_count);
        } else {
            do_csc2(ctx, ctx->unk_EC, mb_count);
        }
        mask_dma_interrupt_boot(4);
        remove_dmac_handler_syscall(4, handler_id);
    } else {
        interrupts_were_on = DIntr();
        *(volatile u32 *)0x1000B410 = src->addr & mask;
        *(volatile u32 *)0x1000B420 = input_dma.size;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (interrupts_were_on) {
            EIntr();
        }
        input_dma.size = 0;
        if (single_run) {
            csc_136D50(ctx, ctx->unk_EC, mb_count);
        } else {
            do_csc2(ctx, ctx->unk_EC, mb_count);
        }
    }
    callback_data.type = 3;
    mpeg_dispatch_callback_boot(ctx->handle, (s32 *)&callback_data);
}
/* localdecomp:end func_00136D50 */

ASM_FUNC("asm/boot_elf/handwritten", func_00137228);

ASM_FUNC("asm/boot_elf/handwritten", func_00137370);

LINKER_REMNANT("asm/boot_elf/remnants", func_00137444);

LINKER_REMNANT("asm/boot_elf/remnants", func_00137448);
