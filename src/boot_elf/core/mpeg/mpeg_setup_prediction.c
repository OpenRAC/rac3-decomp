#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 1301D8.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    u8 pad0[0x184];
    int f184;
    int f188;
} S_130210;
typedef struct {
    int f0;
    u8 pad4[0x10 - 4];
    int f10;
} Pic_130AA0;
typedef struct {
    int f0;
    int pad4;
    int f8;
    int fC;
    int f10;
    u8 pad14[0x140 - 0x14];
} Blk_130AA0;
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x184 - 0x140];
    int f184;
    u8 pad188[0x1D0 - 0x188];
    Pic_130AA0 *f1D0;
    u8 pad1D4[0x1E0 - 0x1D4];
    Pic_130AA0 *f1E0;
    u8 pad1E4[0x1F0 - 0x1E4];
    Pic_130AA0 *f1F0;
    u8 pad1F4[0x6C8 - 0x1F4];
    Blk_130AA0 blk[1];
    u8 pad808[0x820 - 0x808];
    int f820;
} S_130AA0;
extern char mpeg_invalid_motion_type_message[];
void mpeg_error_format(void *s, char *fmt, int x);
void _getAllRefs(S_130AA0 *s, int x, int y, int flags, int mode, int *mv, int *fs, int *dmvec);
void mpeg_start_reference_fetch();

/* localdecomp:start func_00130CF0 */
typedef struct {
    u8 *dst;
    s32 x;
    s32 h0;
    s32 h1;
    s32 stride;
    u8 *src0;
    u8 *src1;
} MpegPredictionJob;
typedef struct {
    u8 *buf;
    s32 idct_buffer;
    void *ref_mb0[4];
    void *ref_mb1[4];
    void (*luma_kernel[4])(void *);
    void (*chroma_kernel[4])(void *);
    MpegPredictionJob luma_job[4];
    MpegPredictionJob chroma_job[4];
    s32 dst;
    s32 job_count;
    u8 pad130[0x10];
} MpegMacroblock;
typedef struct {
    u8 pad0[0x5A0];
    MpegMacroblock blk[2];
    s32 cur_buffer;
    u8 pad824[0xC];
    u8 *pred_buffer;
    u8 pad834[0x48];
    s32 buffer_type;
} MpegDecoder;
typedef struct { void *data; u8 pad4[0xC]; s32 mb_height; } MpegReferenceImage;
extern void (*mpeg_luma_mc_kernels[])(void *);
extern void (*mpeg_chroma_mc_kernels[])(void *);

/* Adds one motion-compensated prediction to the current macroblock's job list: notes which
   reference macroblocks to fetch and, for luma and chroma, the source lines, destination and
   half-pel kernel. mv_x and mv_y are in half pixels; average blends with the prediction already
   written. */
void mpeg_setup_prediction(MpegDecoder *dec, MpegReferenceImage *ref_frame, s32 src_field, s32 dst_field, s32 row_offset, s32 height,
                   s32 mb_px, s32 mb_py, s32 mv_x, s32 mv_y, s32 field_prediction, s32 average) {
    s32 job;
    MpegPredictionJob *luma;
    MpegPredictionJob *chroma;
    u8 *pred_buffer;
    void *mb0;
    void *mb1;
    u8 *p;
    u8 *q;
    s32 x, y, mbx, mby, cmbx, cmby, t, off;
    s32 half_x, half_y, luma_mode, chroma_mode;
    s32 chroma_mv_y, chroma_mv_x, chroma_height, chroma_row_offset, o;

    pred_buffer = dec->pred_buffer;
    job = dec->blk[dec->cur_buffer].job_count;
    luma = &dec->blk[dec->cur_buffer].luma_job[job];
    chroma = &dec->blk[dec->cur_buffer].chroma_job[job];

    x = (mv_x >> 1) + mb_px;
    if (field_prediction) {
        y = ((mv_y >> 1) << 1) + row_offset + (mb_py + src_field);
    } else {
        y = (mv_y >> 1) + row_offset + (mb_py + src_field);
    }
    mbx = x >> 4;
    mby = y >> 4;
    t = mbx * ref_frame->mb_height + mby;
    mb0 = ref_frame->data + t * 0x180;
    /* Reference frames are stored as 384-byte macroblocks, column by column. */
    mb1 = ref_frame->data + (t + ref_frame->mb_height) * 0x180;
    y = y - (mby << 4);
    dec->blk[dec->cur_buffer].ref_mb0[job] = mb0;
    dec->blk[dec->cur_buffer].ref_mb1[job] = mb1;
    luma->dst = pred_buffer + ((dst_field + row_offset) << 5);
    luma->x = x - (mbx << 4);
    half_x = mv_x & 1;
    half_y = mv_y & 1;
    if (half_y) {
        if (y + (height << field_prediction) < 16) {
            luma->h0 = height;
            luma->h1 = 0;
        } else {
            luma->h0 = (16 >> field_prediction) - (y >> field_prediction) - 1;
            luma->h1 = height - luma->h0;
        }
    } else {
        if (y + (height << field_prediction) > 16) {
            luma->h0 = (16 >> field_prediction) - (y >> field_prediction);
            luma->h1 = height - luma->h0;
        } else {
            luma->h0 = height;
            luma->h1 = 0;
        }
    }
    if (dec->buffer_type == 0) {
        p = dec->blk[dec->cur_buffer].buf + job * 0x600;
        luma->src0 = p + y * 16;
        luma->src1 = p + (y * 16 + 0x300);
    } else {
        p = mb0;
        luma->src0 = p + y * 16;
        luma->src1 = mb1 + y * 16;
    }
    luma->stride = 16 << field_prediction;
    luma_mode = (average << 2) | (half_x << 1) | half_y;

    chroma_mv_x = mv_x / 2;
    chroma_mv_y = mv_y / 2;
    chroma_height = height >> 1;
    chroma_row_offset = row_offset >> 1;
    x = (chroma_mv_x >> 1) + (mb_px >> 1);
    if (field_prediction) {
        y = ((chroma_mv_y >> 1) << 1) + chroma_row_offset + ((mb_py >> 1) + src_field);
    } else {
        y = (chroma_mv_y >> 1) + chroma_row_offset + ((mb_py >> 1) + src_field);
    }
    cmbx = x >> 3;
    cmby = y >> 3;
    y = y - (cmby << 3);
    half_x = chroma_mv_x & 1;
    half_y = chroma_mv_y & 1;
    chroma->x = x - (cmbx << 3);
    chroma->dst = pred_buffer + (((dst_field + chroma_row_offset) << 4) + 0x200);
    if (half_y) {
        if (y + (chroma_height << field_prediction) < 8) {
            chroma->h0 = chroma_height;
            chroma->h1 = 0;
        } else {
            chroma->h0 = (8 >> field_prediction) - (y >> field_prediction) - 1;
            chroma->h1 = chroma_height - chroma->h0;
        }
    } else {
        if (y + (chroma_height << field_prediction) > 8) {
            chroma->h0 = (8 >> field_prediction) - (y >> field_prediction);
            chroma->h1 = chroma_height - chroma->h0;
        } else {
            chroma->h0 = chroma_height;
            chroma->h1 = 0;
        }
    }
    off = ((cmbx - mbx) * 2 + (cmby - mby)) * 0x180;
    q = p + off;
    if (dec->buffer_type == 0) {
        chroma->src0 = q + ((y << 3) + 0x100);
        chroma->src1 = q + ((y << 3) + 0x400);
    } else {
        o = (y << 3) + 0x100;
        if ((u32)(off + o) <= 0x300) {
            chroma->src0 = mb0 + off + o;
        } else {
            chroma->src0 = mb1 + off + o - 0x300;
        }
        chroma->src1 = mb1 + off + ((y << 3) + 0x100);
    }
    chroma->stride = 8 << field_prediction;
    chroma_mode = (average << 2) | (half_x << 1) | half_y;
    dec->blk[dec->cur_buffer].luma_kernel[job] = mpeg_luma_mc_kernels[luma_mode];
    dec->blk[dec->cur_buffer].chroma_kernel[job] = mpeg_chroma_mc_kernels[chroma_mode];
    dec->blk[dec->cur_buffer].job_count++;
}
/* localdecomp:end func_00130CF0 */
