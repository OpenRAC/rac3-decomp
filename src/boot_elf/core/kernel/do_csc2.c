#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/do_csc2.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void flush_cache_syscall(s32);
extern s32 unmask_dma_interrupt_boot(s32);
extern s32 mask_dma_interrupt_boot(s32);
extern s32 remove_dmac_handler_syscall(s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern void EIntr_00133BB8(void);
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    u8 pad1C8[0x878 - 0x1C8];
    int f878;
} MpegSlice;
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot_00133C58(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();
extern char mpeg_slice_start_code_message[];
extern char mpeg_slice_error_message[];
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x68 - 0x14];
} MpegFrameBuffer;
typedef struct {
    u8 pad0[0x10C];
    u32 f10C;
    u32 f110;
    u32 f114;
    s32 f118[3];
    s32 f124;
    u8 pad128[0x134 - 0x128];
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    u8 pad144[0x14C - 0x144];
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x184 - 0x158];
    s32 f184;
    s32 f188;
    s32 f18C;
    u8 pad190[0x198 - 0x190];
    s32 f198;
    u8 pad19C[0x1F8 - 0x19C];
    MpegFrameBuffer fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 f858;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} MpegSequence;
typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    MpegSequence *q;
} MpegHandle;
extern void arena_rewind();
extern u32 reserve_aligned_buffer_space();
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x1BC - 0x174];
    s32 f1BC;
    u8 pad1C0[0x85C - 0x1C0];
    s32 f85C;
    s32 f860;
    s32 f864;
} MpegPictureHeader;
extern u32 mpeg_get_bits();
extern void mpeg_skip_header_bits_boot();
extern void mpeg_extension_and_user_data();
typedef struct {
    u8 pad0[0x134];
    u32 f134;
    u32 f138;
    u8 pad13C[0x144 - 0x13C];
    int f144;
    int f148;
    int f14C;
    int f150;
    u8 pad154[0x858 - 0x154];
    int f858;
} MpegSequenceExtension;
extern char mpeg_chroma_format_message[];
extern char mpeg_unsupported_profile_message[];
int mpeg_get_bits_001345A8(void *s, int n);
extern s32 _Error();
typedef struct {
    u8 pad0[0x828];
    s32 x828;           
    u32 x82C;           
    u8 pad830[0x850 - 0x830];
    u32 x850;           
    u32 x854;           
} MpegQuantizers;
extern u32 mpeg_get_bits();
extern void mpeg_ipu_wait_if_busy(MpegQuantizers *);
extern s32 _Error();
extern char mpeg_chroma_intra_matrix_message[];
extern char mpeg_chroma_non_intra_matrix_message[];
typedef struct { u8 pad[0x878]; s32 x878; } MpegExtensionState;
typedef struct { void (*f[11])(MpegExtensionState *); } MpegExtensionHandlers;
extern void mpeg_byte_align_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_start_code_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_header_bits_boot_001349F8(MpegExtensionState *, s32);
extern s32 mpeg_peek_bits_boot_001349F8(MpegExtensionState *, s32);
extern u32 mpeg_get_bits_001349F8(MpegExtensionState *, s32);
extern u8 mpeg_extension_handlers_boot[];
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} MpegHeaderState;
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} MpegCallbackEvent;
extern void mpeg_byte_align_boot_00134C08();
extern void mpeg_skip_header_bits_boot();
extern s32 mpeg_peek_bits_boot_00134C08();
extern u32 mpeg_get_bits();
extern void mpeg_sequence_header();
extern void _groupOfPicturesHeader();
extern void mpeg_picture_header();
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);
extern u32 mpeg_get_bits();
typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} MpegDisplayExtension;
typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 hoff[3];
    s32 voff[3];
} MpegDisplayOffsets;
extern u32 mpeg_get_bits();
typedef struct {
    u8 pad0[0x68];
} Fb_1350A8;
typedef struct {
    Fb_1350A8 *a;
    Fb_1350A8 *b;
    s32 pad;
    Fb_1350A8 *c;
} MpegFrameSet;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x18 - 0x10];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s32 (*f24)();
    u8 pad28[0x30 - 0x28];
    s32 (*f30)();
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x8C - 0x68];
    s32 f8C;
    long f90;
    s32 f98;
    s32 f9C;
    long fA0;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    u8 padB4[0xC0 - 0xB4];
    s32 fC0;
    s32 fC4;
    s32 fC8[14];
    long f100;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118[4];
    u8 pad128[0x1C8 - 0x128];
    MpegFrameSet g[3];
    Fb_1350A8 fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 f85C;
    s32 f860;
    s32 f864;
    void *f868;
} MpegWorkArea;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10 - 0xC];
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    MpegWorkArea *f40;
} MpegCreateHandle;
extern char mpeg_work_area_too_small_message[];
extern char mpeg_bstag_alignment_message[];
extern char mpeg_idct_alignment_message[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 _Error();
extern s32 mpeg_error_format_001350A8(void *, char *, ...);
extern void arena_init();
extern u32 reserve_aligned_buffer_space();
extern void mpeg_assign_work_buffers();
extern s32 mpeg_reset();
extern s32 sce_mpeg_clear_ref_buff();
extern s32 arena_save_mark();
extern s32 mpeg_stop_ipu_dma();
extern s32 mpeg_restart_ipu_dma();
typedef struct { u8 pad[0xC4]; s32 xC4; u8 pad2[0x24]; s32 xEC; s32 xF0; s32 xF4; s32 xF8; } MpegPictureRequest;
typedef struct { u8 pad[0x40]; MpegPictureRequest *x40; } MpegPictureRequestHandle;
extern void mpeg_decode_until_output(MpegPictureRequestHandle *);
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 pC[0x98 - 0xC];
    s32 x98;
    u8 p9C[0xC0 - 0x9C];
    s32 xC0;
    u8 pC4[0x128 - 0xC4];
    s32 x128;
    u8 p12C[0x858 - 0x12C];
    s32 x858;
    u8 p85C[0x878 - 0x85C];
    s32 x878;
} MpegPlayback;
typedef struct {
    u8 p0[8];
    s32 x8;
    u8 pC[0x40 - 0xC];
    MpegPlayback *x40;
} MpegPlaybackHandle;
extern void mpeg_clear_each(MpegPlayback *);
typedef struct { u8 pad[0x184]; s32 x184; } MpegPictureMode;
typedef struct { u8 pad[0x40]; MpegPictureMode *x40; } MpegProcessHandle;
extern void mpeg_decode_frame_picture(MpegProcessHandle *, s32, s32);
extern void mpeg_decode_field_pictures(MpegProcessHandle *, s32, s32);
typedef struct { u8 pad[0x28]; s32 x28; } MpegReference;
typedef struct { u8 pad[0x1C8]; MpegReference *a0; MpegReference *b0; u8 p1[8]; MpegReference *a1; MpegReference *b1; u8 p2[8]; MpegReference *a2; MpegReference *b2; } MpegReferences;
typedef struct { u8 pad[0x40]; MpegReferences *x40; } MpegReferenceHandle;
typedef struct {
    u8 pad[0x28];
    s32 x28;
} MpegPicture;
typedef struct {
    u8 pad[0x130];
    s32 x130;
    u8 pad134[0x50];
    s32 x184;
    u8 pad188[0x48];
    MpegPicture *x1D0;
    u8 pad1D4[0xC];
    MpegPicture *x1E0;
    u8 pad1E4[0xC];
    MpegPicture *x1F0;
} MpegPictureDecoder;
extern char mpeg_odd_field_pictures_message[];
extern char mpeg_unknown_picture_structure_message[];
extern s32 _Error();
extern s32 mpeg_decode_picture_slices(MpegPictureDecoder *);
typedef struct { u32 x0; u32 x4; u32 x8; } MpegArena;
extern s32 _Error();
extern char mpeg_work_area_size_message[];
typedef struct { u8 pad[0x40]; u8 *x40; } MpegSuspendHandle;
extern void sce_ipu_stop_dma(u8 *);
typedef struct { u8 pad[0x40]; u8 *x40; } MpegResumeHandle;
extern void sce_ipu_restart_dma(u8 *);
typedef struct {
    u8 pad0[0xEC];
    u32 fEC;
    u8 padF0[4];
    int fF4;
    int fF8;
    u8 padFC[0x184 - 0xFC];
    int f184;
} MpegDestination;
typedef struct {
    u32 f0;
    u8 pad4[0xC - 4];
    int fC;
    int f10;
} MpegCopySource;
int DIntr(void);
int EIntr(void);
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    int fC;
    int f10;
    u8 pad14[4];
    long f18;
    long f20;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
} MpegField;
typedef struct {
    long a;
    long b;
    long c;
} MpegFieldTime;
typedef struct {
    u8 pad0[0x10];
    MpegFieldTime ts[2];
} MpegFieldOutput;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x8C - 0xC];
    int f8C;
    long f90;
    int f98;
    int f9C;
    long fA0;
    u8 padA8[0xC0 - 0xA8];
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int fD8;
    u8 padDC[0xE0 - 0xDC];
    int fE0;
    int fE4;
    u8 padE8[0xF0 - 0xE8];
    int fF0;
    int fF4;
    int fF8;
    u8 padFC[0x100 - 0xFC];
    long f100;
    int f108;
    u8 pad10C[0x128 - 0x10C];
    int f128;
    u8 pad12C[0x184 - 0x12C];
    int f184;
    u8 pad188[0x834 - 0x188];
    int f834;
    u8 pad838[0x868 - 0x838];
    MpegFieldOutput *f868;
} MpegFieldState;
extern char mpeg_small_picture_buffer_message[];
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    u8 padC[0xC0 - 0xC];
    int fC0;
    u8 padC4[0x128 - 0xC4];
    int f128;
    u8 pad12C[0x130 - 0x12C];
    int f130;
    u8 pad134[0x184 - 0x134];
    int f184;
    u8 pad188[0x1CC - 0x188];
    int f1CC;
    u8 pad1D0[0x1DC - 0x1D0];
    MpegField *f1DC;
    u8 pad1E0[0x1EC - 0x1E0];
    MpegField *f1EC;
} MpegFlushState;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x40 - 0xC];
    MpegFlushState *f40;
} MpegFlushHandle;
extern char mpeg_missing_second_field_message[];
extern void mpeg_output_frame_picture(MpegFlushState *s, int a, int b);
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);
typedef struct {
    u8 pad0[0x108];
    s32 f108;
    u8 pad10C[0x160 - 0x10C];
    s32 f160;
    u8 pad164[0x184 - 0x164];
    s32 f184;
    u8 pad188[0x1C8 - 0x188];
    s32 f1C8;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 f1D4;
    u8 pad1D8[0x1D8 - 0x1D8];
    s32 f1D8;
    u8 pad1DC[0x1E4 - 0x1DC];
    s32 f1E4;
    u8 pad1E8[0x1E8 - 0x1E8];
    s32 f1E8;
    u8 pad1EC[0x1F4 - 0x1EC];
    s32 f1F4;
} MpegDisplayOrder;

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
    void *f868;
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
    mpeg_dispatch_callback_boot((s32)mp->f868, callback_data);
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
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} MpegDmaEvent;
typedef struct {
    u32 size;
    u32 addr;
} IpuInputTransfer;
typedef struct {
    u32 addr;
    u8 pad4[0xC - 4];
    s32 w;
    s32 h;
} MpegSource;
typedef struct {
    u8 padEC[0xEC];
    u32 fEC;
    u8 padF0[0x828 - 0xF0];
    s32 f828;
    u32 f82C;
    u8 pad830[0x868 - 0x830];
    s32 f868;
} MpegConversion;

/* Writes a command to the IPU and records its command code, noting for codes 2, 3 and 4 that the
   flag at f828 is 0 and otherwise 1. */
static inline void cmd_136D50(MpegConversion *ctx, u32 command)
{
    u32 command_code;

    *(volatile u32 *)0x10002000 = command;
    command_code = command & 0xF0000000;
    ctx->f82C = command_code;
    if (command_code == 0x20000000 || command_code == 0x30000000 || command_code == 0x40000000) {
        ctx->f828 = 0;
    } else {
        ctx->f828 = 1;
    }
}
/* Color-converts fewer than 1024 macroblocks in one run: starts the output DMA, issues the IPU
   conversion command and waits for both to finish, running callback 4 meanwhile. */
static inline void csc_136D50(MpegConversion *ctx, u32 out_addr, s32 mb_count)
{
    s32 interrupts_were_on;
    s32 callback_data[8];
    u32 qword_count = (u32)mb_count << 6;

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
    mpeg_dispatch_callback_boot(ctx->f868, callback_data);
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
    MpegDmaEvent callback_data;
    IpuInputTransfer input_dma;
    s32 mb_count;
    s32 single_run;
    s32 handler_id;
    s32 interrupts_were_on;
    u32 mask;
    u32 max_qwords;

    callback_data.type = 2;
    mb_count = src->w * src->h;
    mpeg_dispatch_callback_boot(ctx->f868, (s32 *)&callback_data);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    single_run = mb_count < 0x400;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = 0;
    ctx->f828 = 1;
    ctx->f82C = 0;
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
            csc_136D50(ctx, ctx->fEC, mb_count);
        } else {
            do_csc2(ctx, ctx->fEC, mb_count);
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
            csc_136D50(ctx, ctx->fEC, mb_count);
        } else {
            do_csc2(ctx, ctx->fEC, mb_count);
        }
    }
    callback_data.type = 3;
    mpeg_dispatch_callback_boot(ctx->f868, (s32 *)&callback_data);
}
/* localdecomp:end func_00136D50 */

ASM_FUNC("asm/boot_elf/handwritten", func_00137228);

ASM_FUNC("asm/boot_elf/handwritten", func_00137370);

LINKER_REMNANT("asm/boot_elf/remnants", func_00137444);

LINKER_REMNANT("asm/boot_elf/remnants", func_00137448);
