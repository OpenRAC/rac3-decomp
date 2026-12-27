#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_start_ipu_output_dma.h"
#include "structs/boot_elf_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 mpeg_read_slice_header();
extern void mpeg_start_ipu_output_dma();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00133BB8 */
/* libmpeg/libipu: IPU command word from the sync value; 2.9-ee-991111 */
extern s32 DIntr(void);
extern void EIntr(void);
/* Starts a DMA transfer from the IPU output FIFO to memory or scratchpad. Only complete 16-byte
   blocks are transferred. */
void mpeg_start_ipu_output_dma(s32 address, s32 byte_count) {
    u32 madr;
    s32 interrupts_were_on;

    madr = address;
    interrupts_were_on = DIntr();
    if ((madr >> 28) == 7) {
        madr &= 0xFFFFFFF;
        madr |= 0x80000000;
    } else {
        madr &= 0xFFFFFFF;
    }
    *(volatile u32 *)0x1000B010 = madr;
    *(volatile s32 *)0x1000B020 = byte_count >> 4;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (interrupts_were_on) {
        EIntr();
    }
}
/* localdecomp:end func_00133BB8 */

/* localdecomp:start func_00133C58 */
typedef struct {
    u8 pad0[0x12C];
    int error;
    u8 pad130[0x13C - 0x130];
    int mb_width;
    u8 pad140[0x1C0 - 0x140];
    int reset_dc;
    int quantizer_scale_code;
    u8 pad1C8[0x878 - 0x1C8];
    int aborted;
} MpegSlice;
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();
extern char mpeg_slice_start_code_message[];
extern char mpeg_slice_error_message[];

/* Finds the next slice start code, reads the slice header and its first macroblock address
   increment, and resets the predictors. Returns 0 on success, 1 on a bad address increment and 2
   on a bad start code. */
int mpeg_read_slice_header(MpegSlice *dec, int a1, int *mb_address, int *mba_increment, struct MpegReadSlicePmv *pmv)
{
    int code;
    int increment;

    dec->error = 0;
    mpeg_byte_align_boot(dec);
    while (mpeg_peek_bits_boot(dec, 0x18) != 1 && dec->aborted == 0) {
        mpeg_skip_header_bits_boot(dec, 8);
    }
    code = mpeg_peek_bits_boot(dec, 0x20);
    if ((u32)(code - 0x101) >= 0xAF) {
        mpeg_error_format(dec, mpeg_slice_start_code_message, code);
        return 2;
    }
    mpeg_skip_start_code_boot(dec);
    dec->quantizer_scale_code = mpeg_get_bits(dec, 5);
    if (mpeg_get_bits(dec, 1)) {
        mpeg_get_bits(dec, 1);
        mpeg_skip_header_bits_boot(dec, 7);
        while (mpeg_get_bits(dec, 1)) {
            mpeg_skip_header_bits_boot(dec, 8);
        }
    }
    increment = mpeg_read_mb_address_increment(dec);
    *mba_increment = increment;
    if (dec->error) {
        _Error(dec, mpeg_slice_error_message);
        return 1;
    }
    *mb_address = ((code & 0xFF) - 1) * dec->mb_width + increment - 1;
    *mba_increment = 1;
    dec->reset_dc = 1;
    pmv->unk_14 = 0;
    pmv->unk_10 = 0;
    pmv->unk_04 = 0;
    pmv->unk_00 = 0;
    pmv->unk_1C = 0;
    pmv->unk_18 = 0;
    pmv->unk_0C = 0;
    pmv->unk_08 = 0;
    return 0;
}
/* localdecomp:end func_00133C58 */

/* localdecomp:start func_00133DF8 */
typedef struct {
    s32 frame;
    s32 width;
    s32 height;
    s32 mb_width;
    s32 mb_height;
    u8 pad14[0x68 - 0x14];
} MpegFrameBuffer;

typedef struct {
    u8 pad0[0x10C];
    u32 frame;
    u32 frame2;
    u32 frame3;
    s32 arena[3];
    s32 unk_124;
    u8 pad128[0x134 - 0x128];
    s32 width;
    s32 height;
    s32 mb_width;
    s32 mb_height;
    u8 pad144[0x14C - 0x144];
    s32 progressive_sequence;
    s32 unk_150;
    s32 matrix_coefficients;
    u8 pad158[0x184 - 0x158];
    s32 picture_structure;
    s32 unk_188;
    s32 unk_18C;
    u8 pad190[0x198 - 0x190];
    s32 unk_198;
    u8 pad19C[0x1F8 - 0x19C];
    MpegFrameBuffer fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 is_mpeg2;
    u8 pad85C[0x87C - 0x85C];
    s32 buffer_type;
} MpegSequence;

typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    MpegSequence *dec;
} MpegHandle;

extern void arena_rewind();
extern u32 reserve_aligned_buffer_space();

/* Records a picture's size in pixels and in macroblocks. */
static __inline__ void setfb_133DF8(MpegFrameBuffer *picture, s32 width, s32 height)
{
    picture->width = width;
    picture->height = height;
    picture->mb_width = width >> 4;
    picture->mb_height = height >> 4;
}

/* Derives the macroblock dimensions from the sequence header and, when the picture size changes,
   allocates three frames from the work area and lays out the frame and field picture records.
   MPEG-1 streams get progressive frame defaults first. */
void mpeg_init_frame_buffers(MpegHandle *mpeg)
{
    MpegSequence *dec;
    s32 is_mpeg2;
    s32 w;
    s32 h;
    u32 frame_bytes;
    u32 frame0;
    u32 frame1;
    u32 frame2;
    s32 mb_bytes;
    s32 mb_rows;

    dec = mpeg->dec;
    is_mpeg2 = dec->is_mpeg2;
    if (is_mpeg2 == 0) {
        dec->picture_structure = 3;
        dec->progressive_sequence = 1;
        dec->unk_150 = 1;
        dec->unk_198 = 1;
        dec->unk_18C = 1;
        dec->matrix_coefficients = 5;
    }
    dec->mb_width = (dec->width + 15) >> 4;
    if (is_mpeg2 != 0 && dec->progressive_sequence == 0) {
        mb_rows = ((dec->height + 31) >> 5) << 1;
    } else {
        mb_rows = (dec->height + 15) >> 4;
    }
    dec->mb_height = mb_rows;
    h = mb_rows << 4;
    w = dec->mb_width << 4;
    if (w == mpeg->w && h == mpeg->h) {
        return;
    }
    mb_bytes = 0x180;
    mpeg->w = w;
    mpeg->h = h;
    frame_bytes = (u32)(w * (h * mb_bytes)) >> 8;
    arena_rewind(dec->arena);
    dec->frame = reserve_aligned_buffer_space(dec, dec->arena, frame_bytes, 0x40);
    dec->frame2 = reserve_aligned_buffer_space(dec, dec->arena, frame_bytes, 0x40);
    dec->frame3 = reserve_aligned_buffer_space(dec, dec->arena, frame_bytes, 0x40);
    if (dec->buffer_type == 0) {
        s32 n;
        frame0 = (dec->frame & 0x0FFFFFFF) | 0x20000000;
        frame1 = (dec->frame2 & 0x0FFFFFFF) | 0x20000000;
        frame2 = (dec->frame3 & 0x0FFFFFFF) | 0x20000000;
        /* Half a frame: the offset of the bottom field's data. */
        n = mpeg->w * mpeg->h / 512 * mb_bytes;
        dec->fb[0].frame = frame0;
        dec->fb[1].frame = frame1;
        dec->fb[2].frame = frame2;
        dec->fb[3].frame = frame0;
        dec->fb[4].frame = frame1;
        dec->fb[5].frame = frame2;
        dec->fb[6].frame = frame0 + n;
        dec->fb[7].frame = frame1 + n;
        dec->fb[8].frame = frame2 + n;
    } else if (dec->buffer_type == 1) {
        s32 n;
        n = mpeg->w * mpeg->h / 512 * mb_bytes;
        dec->fb[0].frame = dec->frame;
        dec->fb[1].frame = dec->frame2;
        dec->fb[2].frame = dec->frame3;
        dec->fb[3].frame = dec->frame;
        dec->fb[4].frame = dec->frame2;
        dec->fb[5].frame = dec->frame3;
        dec->fb[6].frame = dec->frame + n;
        dec->fb[7].frame = dec->frame2 + n;
        dec->fb[8].frame = dec->frame3 + n;
    }
    setfb_133DF8(&dec->fb[0], w, h);
    setfb_133DF8(&dec->fb[1], w, h);
    setfb_133DF8(&dec->fb[2], w, h);
    setfb_133DF8(&dec->fb[3], w, h / 2);
    setfb_133DF8(&dec->fb[4], w, h / 2);
    setfb_133DF8(&dec->fb[5], w, h / 2);
    setfb_133DF8(&dec->fb[6], w, h / 2);
    setfb_133DF8(&dec->fb[7], w, h / 2);
    setfb_133DF8(&dec->fb[8], w, h / 2);
}
/* localdecomp:end func_00133DF8 */
