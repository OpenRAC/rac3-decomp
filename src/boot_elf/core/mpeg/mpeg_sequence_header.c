#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_sequence_header.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern void EIntr(void);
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
void mpeg_skip_header_bits_boot(void *s, int n);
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

/* localdecomp:start func_00134110 */
/* libmpeg: sequence header (sizes, bit rate, the two quantiser matrices); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0xE8];
    s32 xE8;            /* 0xE8 */
    u8 padEC[0x134 - 0xEC];
    u32 width;          /* 0x134 horizontal size */
    s32 height;         /* 0x138 vertical size */
    u8 pad13C[0x144 - 0x13C];
    u32 bit_rate;        /* 0x144 bit rate */
    u32 vbv_buffer_size; /* 0x148 vbv buffer size */
    u8 pad14C[0x828 - 0x14C];
    s32 x828;           /* 0x828 */
    u32 x82C;           /* 0x82C */
    u8 pad830[0x850 - 0x830];
    u32 load_intra_matrix;     /* 0x850 load intra matrix */
    u32 load_non_intra_matrix; /* 0x854 load non-intra matrix */
    u8 pad858[0x868 - 0x858];
    void *x868;         /* 0x868 */
} MpegSequenceHeader;

typedef struct {
    s32 type;
    s32 pad4;
    long pts;
    long dts;
} MpegCallbackEvent;

/* Sends a command to the IPU and records its type, noting whether it leaves look-ahead bits to
   be fetched again. */
static __inline__ void cmd_134110(MpegSequenceHeader *dec, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    dec->x82C = cmd & 0xF0000000;
    if (dec->x82C == 0x20000000 || dec->x82C == 0x30000000 || dec->x82C == 0x40000000) {
        dec->x828 = 0;
    } else {
        dec->x828 = 1;
    }
}

/* Loads a default quantizer matrix into the IPU: stops the stream DMA callback, sends the 64
   bytes at mat through the input FIFO, issues cmd, then restarts the callback. */
static __inline__ void defmat_134110(MpegSequenceHeader *dec, u8 *matrix, u32 cmd) {
    extern s32 mpeg_dispatch_callback_boot();
    extern void mpeg_ipu_wait_if_busy();
    MpegCallbackEvent event;
    s32 interrupts_were_on;

    event.type = 2;
    mpeg_dispatch_callback_boot(dec->x868, &event);
    mpeg_ipu_wait_if_busy(dec);
    *(volatile u32 *)0x10002000 = 0;
    mpeg_ipu_wait_if_busy(dec);
    interrupts_were_on = DIntr();
    *(volatile u32 *)0x1000B410 = (u32)matrix & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B420 = 4;
    *(volatile u32 *)0x1000B400 = 0x101;
    if (interrupts_were_on) {
        EIntr();
    }
    cmd_134110(dec, cmd);
    mpeg_ipu_wait_if_busy(dec);
    event.type = 3;
    mpeg_dispatch_callback_boot(dec->x868, &event);
}

/* Parses a sequence header: picture size, bit rate, buffer size and the two quantizer matrices
   (loading the defaults when absent), then the extensions, and sizes the frame buffers. */
void mpeg_sequence_header(MpegSequenceHeader *dec) {
    extern u32 mpeg_get_bits();
    extern void mpeg_ipu_wait_if_busy();
    extern void mpeg_extension_and_user_data();
    extern void mpeg_init_frame_buffers();
    extern char mpeg_vertical_size_message[];
    extern u8 mpeg_default_intra_matrix_boot[];
    extern u8 mpeg_default_non_intra_matrix_boot[];
    u32 bits;

    dec->xE8 = 0;
    bits = mpeg_get_bits(dec, 32);
    dec->width = bits >> 20;
    dec->height = (bits >> 8) & 0xFFF;
    if (dec->height > 2800) {
        _Error(dec, mpeg_vertical_size_message);
    }
    bits = mpeg_get_bits(dec, 30);
    dec->bit_rate = bits >> 12;
    dec->vbv_buffer_size = (bits >> 1) & 0x3FF;
    if ((dec->load_intra_matrix = mpeg_get_bits(dec, 1)) != 0) {
        mpeg_ipu_wait_if_busy(dec);
        cmd_134110(dec, 0x50000000);
        mpeg_ipu_wait_if_busy(dec);
    } else {
        defmat_134110(dec, mpeg_default_intra_matrix_boot, 0x50000000);
    }
    if ((dec->load_non_intra_matrix = mpeg_get_bits(dec, 1)) != 0) {
        mpeg_ipu_wait_if_busy(dec);
        cmd_134110(dec, 0x58000000);
        mpeg_ipu_wait_if_busy(dec);
    } else {
        defmat_134110(dec, mpeg_default_non_intra_matrix_boot, 0x58000000);
    }
    mpeg_extension_and_user_data(dec);
    mpeg_init_frame_buffers(dec->x868);
}
/* localdecomp:end func_00134110 */
