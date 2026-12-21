#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_read_sequence_header */
extern s32 func_0012CD60(void);
extern void func_0012CDB0_00141790(void);
extern s32 mpeg_report_error();
/* libmpeg: sequence header (sizes, bit rate, the two quantiser matrices); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0xE8];
    s32 firstStructure;            /* 0xE8 */
    u8 padEC[0x134 - 0xEC];
    u32 codedWidth;           /* 0x134 horizontal size */
    s32 codedHeight;           /* 0x138 vertical size */
    u8 pad13C[0x144 - 0x13C];
    u32 bitRate;           /* 0x144 bit rate */
    u32 vbvSize;           /* 0x148 vbv buffer size */
    u8 pad14C[0x828 - 0x14C];
    s32 needBits;           /* 0x828 */
    u32 commandClass;           /* 0x82C */
    u8 pad830[0x850 - 0x830];
    u32 loadIntra;           /* 0x850 load intra matrix */
    u32 loadNonIntra;           /* 0x854 load non-intra matrix */
    u8 pad858[0x868 - 0x858];
    void *handle;         /* 0x868 */
} MpegSequenceHeader;

typedef struct {
    s32 type;
    s32 pad4;
    long pts;
    long dts;
} MpegMatrixEvent;

/* cmd_134110: Issue command to the IPU and mark whether the decoder needs fresh lookahead. */
static __inline__ void cmd_134110(MpegSequenceHeader *decoder, u32 command) {
    *(volatile u32 *)0x10002000 = command;
    decoder->commandClass = command & 0xF0000000;
    if (decoder->commandClass == 0x20000000 || decoder->commandClass == 0x30000000 || decoder->commandClass == 0x40000000) {
        decoder->needBits = 0;
    } else {
        decoder->needBits = 1;
    }
}

/* defmat_134110: Transfer the default matrix to the IPU for command between decoder callbacks 2
 * and 3. */
static __inline__ void defmat_134110(MpegSequenceHeader *decoder, u8 *matrix, u32 command) {
    extern s32 mpeg_dispatch_callback();
    extern void mpeg_sync_header_00141790();
    MpegMatrixEvent event;
    s32 restoreInterrupts;

    event.type = 2;
    mpeg_dispatch_callback(decoder->handle, &event);
    mpeg_sync_header_00141790(decoder);
    *(volatile u32 *)0x10002000 = 0;
    mpeg_sync_header_00141790(decoder);
    restoreInterrupts = func_0012CD60();
    *(volatile u32 *)0x1000B410 = (u32)matrix & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B420 = 4;
    *(volatile u32 *)0x1000B400 = 0x101;
    if (restoreInterrupts) {
        func_0012CDB0_00141790();
    }
    cmd_134110(decoder, command);
    mpeg_sync_header_00141790(decoder);
    event.type = 3;
    mpeg_dispatch_callback(decoder->handle, &event);
}

/* mpeg_read_sequence_header: Read the decoder's picture size, bit rate and buffer limits. Load
 * stream or default quantizers before processing extensions and resizing frames. */
void mpeg_read_sequence_header(MpegSequenceHeader *decoder) {
    extern u32 mpeg_read_bits();
    extern void mpeg_sync_header_00141790();
    extern void mpeg_read_extensions();
    extern void mpeg_resize_frames();
    extern char mpeg_height_error[];
    extern u8 mpeg_default_intra_matrix[];
    extern u8 mpeg_default_non_intra_matrix[];
    u32 bits;

    decoder->firstStructure = 0;
    bits = mpeg_read_bits(decoder, 32);
    decoder->codedWidth = bits >> 20;
    decoder->codedHeight = (bits >> 8) & 0xFFF;
    if (decoder->codedHeight > 2800) {
        mpeg_report_error(decoder, mpeg_height_error);
    }
    bits = mpeg_read_bits(decoder, 30);
    decoder->bitRate = bits >> 12;
    decoder->vbvSize = (bits >> 1) & 0x3FF;
    if ((decoder->loadIntra = mpeg_read_bits(decoder, 1)) != 0) {
        mpeg_sync_header_00141790(decoder);
        cmd_134110(decoder, 0x50000000);
        mpeg_sync_header_00141790(decoder);
    } else {
        defmat_134110(decoder, mpeg_default_intra_matrix, 0x50000000);
    }
    if ((decoder->loadNonIntra = mpeg_read_bits(decoder, 1)) != 0) {
        mpeg_sync_header_00141790(decoder);
        cmd_134110(decoder, 0x58000000);
        mpeg_sync_header_00141790(decoder);
    } else {
        defmat_134110(decoder, mpeg_default_non_intra_matrix, 0x58000000);
    }
    mpeg_read_extensions(decoder);
    mpeg_resize_frames(decoder->handle);
}
/* localdecomp:end mpeg_read_sequence_header */
