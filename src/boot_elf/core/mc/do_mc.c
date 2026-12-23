#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/do_mc.h"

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

typedef struct {
    s32 ref_buffer;
    s32 idct_buffer;
    u8 pad08[0x28 - 0x08];
    void (*luma_kernel[4])(void *);
    void (*chroma_kernel[4])(void *);
    u8 luma_job[4][0x1C];
    u8 chroma_job[4][0x1C];
    s32 dst;
    s32 job_count;
    s32 intra;
    s32 x134;                       
    s32 needs_mc;
    s32 no_residual;
} MpegMacroblock;
typedef struct {
    u8 pad0[0x5A0];
    MpegMacroblock mb[2];
    u8 pad820[0x830 - 0x820];
    s32 pred_buffer;
} S_131178;
/* localdecomp:start func_00131178 */
/* `_doMC`: run the two callbacks of each entry of buffer n, then hand it on. */

extern void func_00132C88();
extern s32 _Error();
extern char mpeg_intra_skipped_mb_message[];
extern void mpeg_add_prediction_idct();

/* Finishes the macroblock in buffer n: runs its queued luma and chroma prediction kernels, then
   writes the result to the picture, using the IDCT output alone for intra blocks, the prediction
   alone when there is no residual, and their sum otherwise. */
void _doMC(S_131178 *dec, s32 n) {
    s32 i;

    if (dec->mb[n].needs_mc != 0) {
        for (i = 0; i < dec->mb[n].job_count; i++) {
            dec->mb[n].luma_kernel[i](dec->mb[n].luma_job[i]);
            dec->mb[n].chroma_kernel[i](dec->mb[n].chroma_job[i]);
        }
    }
    if (dec->mb[n].intra != 0 && dec->mb[n].no_residual != 0) {
        _Error(dec, mpeg_intra_skipped_mb_message);
    }
    if (dec->mb[n].intra != 0) {
        func_00132C88(dec->mb[n].dst, dec->mb[n].idct_buffer);
    } else if (dec->mb[n].no_residual != 0) {
        func_00132C88(dec->mb[n].dst, dec->pred_buffer);
    } else {
        mpeg_add_prediction_idct(dec->mb[n].dst, dec->pred_buffer, dec->mb[n].idct_buffer);
    }
}
/* localdecomp:end func_00131178 */

/* localdecomp:start func_00131398 */
typedef struct {
    u8 pad0[0x13C];
    int mb_width;
    int mb_height;
    u8 pad144[0x184 - 0x144];
    int picture_structure;
    u8 pad188[0x820 - 0x188];
    int cur_buffer;
    int f824;
    u8 pad828[0x848 - 0x828];
    int next_bits;
    int bits_valid;
    u8 pad850[0x868 - 0x850];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int aborted;
} S_131398;
extern char mpeg_skip_picture_message[];
int mpeg_decode_slice_boot_00131398(void *s, int n);
void mpeg_ipu_sync_00131398(void *s);
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);
void mpeg_recover_from_bdec_error(void *s);
void _doMC_00131398(void *s, int first);
extern s32 _Error();

/* Waits for the IPU to go idle and its output DMA to drain, asking for more input data
   meanwhile, then saves the look-ahead bits. Returns 0 if decoding was aborted or the IPU
   flagged an error code, otherwise 1. */
static inline int sync_131398(S_131398 *dec)
{
    int ok;
    u32 ipu_bp;
    long ipu_top;
    u32 t;
    int bits_valid;

    ok = 1;
    mpeg_ipu_sync_00131398(dec);
    mpeg_ipu_sync_00131398(dec);
    while (*(volatile u32 *)0x1000B020 != 0 && !(*(volatile u32 *)0x10002010 & 0x4000)) {
        if (*(volatile u32 *)0x1000B420 == 0 && !(*(volatile u32 *)0x1000B400 & 0x100)) {
            mpeg_dispatch_nodata_callback(dec->f868);
        }
        if (dec->aborted) {
            mpeg_abort_ipu_dma();
            return 0;
        }
    }
    ipu_bp = *(volatile u32 *)0x10002020;
    ipu_top = *(volatile long *)0x10002030;
    dec->next_bits = ipu_top;
    if (ipu_top < 0) {
        t = ipu_bp & 0x1F;
        if (t) {
            bits_valid = 0x20 - t;
        } else {
            bits_valid = 0;
        }
    } else {
        bits_valid = 0x20;
    }
    dec->bits_valid = bits_valid;
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        mpeg_recover_from_bdec_error(dec);
        ok = 0;
    }
    return ok;
}

/* Decodes all the slices of one picture and reconstructs its last macroblock. Returns 1 on
   success, 4 if aborted and 0 on other failures. */
int mpeg_decode_picture_slices(S_131398 *dec)
{
    int mb_count;
    int result;

    dec->cur_buffer = 0;
    dec->f824 = 0;
    mb_count = dec->mb_width * dec->mb_height;
    if (dec->picture_structure != 3) {
        mb_count >>= 1;
    }
    do {
        result = mpeg_decode_slice_boot_00131398(dec, mb_count);
    } while (result == 1 || result == 3);
    if (!sync_131398(dec)) {
        if (dec->aborted) {
            return 4;
        }
        result = 2;
    }
    while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
    }
    if (result == 0) {
        _doMC_00131398(dec, dec->cur_buffer == 0);
    }
    if ((u32)(result - 1) < 2) {
        _Error(dec, mpeg_skip_picture_message);
    }
    return result == 0;
}
/* localdecomp:end func_00131398 */

/* localdecomp:start func_001315D8 */
/* libmpeg: decode loop over the pictures of a buffer (IPU/DMA polling); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x12C];
    s32 error;           /* 0x12C */
    u8 pad130[0x6DC - 0x130];
    s32 x6DC;           /* 0x6DC: first of an array of 0x140-byte entries */
    u8 pad6E0[0x820 - 0x6E0];
    s32 cur_buffer;           /* 0x820 */
    u8 pad824[0x848 - 0x824];
    s32 next_bits;      /* 0x848 */
    s32 bits_valid;     /* 0x84C */
    u8 pad850[0x868 - 0x850];
    s32 x868;           /* 0x868 */
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;           /* 0x878 */
} S_1315D8;

extern s32 mpeg_read_slice_header();
extern void mpeg_ipu_sync();
extern void mpeg_dispatch_nodata_callback_001315D8();
extern void mpeg_abort_ipu_dma();
extern void mpeg_recover_from_bdec_error();
extern s32 mpeg_peek_bits_boot();
extern s32 mpeg_read_mb_address_increment();
extern s32 func_00131ED0();
extern s32 _skipMB0();
extern s32 _motionComp0();
extern void _doMC_001315D8();
extern s32 _Error();
extern char mpeg_too_many_macroblocks_message[];

/* Decodes one slice, macroblock by macroblock, reconstructing each one while the next is being
   parsed. Returns 0 when the picture's n macroblocks are done, 3 at the end of the slice, 1 or 2
   on a bitstream error and 4 if aborted. */
s32 mpeg_decode_slice_boot(S_1315D8 *dec, s32 mb_count) {
    s32 pmv[8];
    s32 field_select[4];
    s32 dmvector[4];
    s32 mb_address, mba_increment;
    s32 mb_type, motion_type, dct_type;
    s32 result;

    mb_address = 0;
    mba_increment = 0;
    result = mpeg_read_slice_header(dec, mb_count, &mb_address, &mba_increment, pmv);
    if (result != 0) {
        return result;
    }
    dec->error = 0;
    for (;;) {
        s32 ok;
        if (!(mb_address < mb_count)) {
            return 0;
        }
        *(s32 *)((u8 *)dec + dec->cur_buffer * 0x140 + 0x6DC) = 0;
        ok = 1;
        mpeg_ipu_sync(dec);
        while (*(volatile s32 *)0x1000B020 != 0 && !(*(volatile s32 *)0x10002010 & 0x4000)) {
            if (*(volatile s32 *)0x1000B420 == 0 && !(*(volatile s32 *)0x1000B400 & 0x100)) {
                mpeg_dispatch_nodata_callback_001315D8(dec->x868);
            }
            if (dec->aborted != 0) {
                mpeg_abort_ipu_dma();
                result = 0;
                goto done;
            }
        }
        {
            s32 bp = *(volatile s32 *)0x10002020;
            long top = *(volatile long *)0x10002030;
            s32 v;
            dec->next_bits = top;
            if (top < 0) {
                s32 b = bp & 0x1F;
                if (b != 0) {
                    v = 0x20 - b;
                } else {
                    v = 0;
                }
            } else {
                v = 0x20;
            }
            dec->bits_valid = v;
        }
        if (*(volatile s32 *)0x10002010 & 0x4000) {
            mpeg_recover_from_bdec_error(dec);
            ok = 0;
        }
        result = ok;
    done:
        if (result == 0) {
            return dec->aborted == 0 ? 2 : 4;
        }
        if (mba_increment == 0) {
            /* 23 zero bits mark the next start code, which ends the slice. */
            if (mpeg_peek_bits_boot(dec, 0x17) == 0 || dec->error != 0) {
                dec->error = 0;
                return 3;
            }
            mba_increment = mpeg_read_mb_address_increment(dec);
            if (dec->error != 0) {
                dec->error = 0;
                return 1;
            }
        }
        if (!(mb_address < mb_count)) {
            _Error(dec, mpeg_too_many_macroblocks_message);
            return 2;
        }
        if (mba_increment == 1) {
            if (func_00131ED0(dec, &mb_type, &motion_type, &dct_type, pmv, field_select, dmvector) == 0) {
                dec->error = 0;
                return 1;
            }
        } else {
            if (_skipMB0(dec, pmv, &motion_type, field_select, &mb_type) == 0) {
                dec->error = 0;
                return 2;
            }
        }
        if (_motionComp0(dec, mb_address, mba_increment, mb_type, motion_type, pmv, field_select, dmvector) == 0) {
            dec->error = 0;
            return 2;
        }
        if (mb_address != 0) {
            _doMC_001315D8(dec, dec->cur_buffer ^ 1);
        }
        mb_address++;
        dec->cur_buffer ^= 1;
        mba_increment--;
    }
}
/* localdecomp:end func_001315D8 */

/* localdecomp:start func_00131908 */
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;
    u8 pad1[0x828 - 0x130];
    s32 x828;
    u32 x82C;
    u8 pad2[0x848 - 0x830];
    s32 x848;
    s32 x84C;
} S_131908;

extern void mpeg_ipu_sync_00131908(S_131908 *);
extern u64 mpeg_ipu_wait_result_00131908(S_131908 *);
extern s32 mpeg_get_bits_00131908(S_131908 *, s32);

#define IPU_CMD_131908 ((volatile u32 *)0x10002000)
#define IPU_BP_131908  ((volatile u32 *)0x10002020)
#define IPU_TOP_131908 ((volatile s64 *)0x10002030)

/* Sends a command to the IPU and records its type, noting whether it leaves look-ahead bits to
   be fetched again. */
static __inline__ void cmd_131908(S_131908 *dec, u32 cmd) {
    *IPU_CMD_131908 = cmd;
    dec->x82C = cmd & 0xF0000000;
    if (dec->x82C == 0x20000000 || dec->x82C == 0x30000000 || dec->x82C == 0x40000000) {
        dec->x828 = 0;
    } else {
        dec->x828 = 1;
    }
}

/* Runs a variable-length decode command and returns the decoded value; sets the error flag if it
   is 0 and saves the look-ahead bits. */
static __inline__ s16 vdec_131908(S_131908 *dec, u32 cmd) {
    u64 result;
    u32 ipu_bp;
    s64 ipu_top;
    cmd_131908(dec, cmd);
    result = mpeg_ipu_wait_result_00131908(dec);
    ipu_bp = *IPU_BP_131908;
    ipu_top = *IPU_TOP_131908;
    dec->x848 = ipu_top;
    if (ipu_top < 0) {
        dec->x84C = -(ipu_bp & 0x1F) & 0x1F;
    } else {
        dec->x84C = 32;
    }
    dec->x12C = (s32)result == 0;
    return result;
}

/* Decodes one variable-length code using the IPU's table number tbl. */
static __inline__ s16 vdecw_131908(S_131908 *dec, s32 table) {
    return vdec_131908(dec, 0x30000000 | (table << 26));
}

/* Applies a decoded motion code and residual to the predictor *pred, wrapping the result into
   the range set by r_size. With full_pel_vector the predictor is kept in half pixels but updated
   in whole pixels. */
static __inline__ void dmv_131908(s32 *predictor, s32 r_size, s32 motion_code, s32 motion_residual, s32 full_pel_vector) {
    s32 limit, vector;
    limit = 16 << r_size;
    vector = full_pel_vector ? (*predictor >> 1) : (*predictor);
    if (motion_code > 0) {
        vector += ((motion_code - 1) << r_size) + motion_residual + 1;
        if (vector >= limit) vector -= limit + limit;
    } else if (motion_code < 0) {
        vector -= ((-motion_code - 1) << r_size) + motion_residual + 1;
        if (vector < -limit) vector += limit + limit;
    }
    *predictor = full_pel_vector ? (vector << 1) : vector;
}

/* Decodes one motion vector (horizontal then vertical) and updates the predictor PMV, reading
   the dual-prime offsets too when dmv is set. mvscale halves the vertical predictor around the
   update, for field vectors in frame pictures. */
void mpeg_decode_motion_vector_boot(S_131908 *dec, s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dual_prime, s32 halve_vertical, s32 full_pel_vector) {
    s32 motion_code, motion_residual;

    mpeg_ipu_sync_00131908(dec);
    motion_code = vdecw_131908(dec, 2);
    motion_residual = (h_r_size != 0 && motion_code != 0) ? mpeg_get_bits_00131908(dec, h_r_size) : 0;
    dmv_131908(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dual_prime) {
        mpeg_ipu_sync_00131908(dec);
        dmvector[0] = vdecw_131908(dec, 3);
    }
    mpeg_ipu_sync_00131908(dec);
    motion_code = vdecw_131908(dec, 2);
    motion_residual = (v_r_size != 0 && motion_code != 0) ? mpeg_get_bits_00131908(dec, v_r_size) : 0;
    if (halve_vertical) PMV[1] >>= 1;
    dmv_131908(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);
    if (halve_vertical) PMV[1] <<= 1;
    if (dual_prime) {
        mpeg_ipu_sync_00131908(dec);
        dmvector[1] = vdecw_131908(dec, 3);
    }
}
/* localdecomp:end func_00131908 */

/* localdecomp:start func_00131D30 */
typedef struct {
    s32 x;
    s32 y;
} MpegMotionVector;

extern s32 mpeg_get_bits_00131D30();
extern void mpeg_decode_motion_vector_boot();

/* Decodes the motion vectors for one prediction direction (0 forward, 1 backward), with the
   field select bits where the vectors address fields. A single vector is copied into the second
   predictor. */
void motion_vectors(void *dec, MpegMotionVector *pmv, s32 dmvector, s32 *field_select, s32 direction, s32 vector_count, s32 frame_format, s32 h_r_size, s32 v_r_size, s32 dual_prime, s32 halve_vertical)
{
    if (vector_count == 1) {
        if (frame_format == 0 && dual_prime == 0) {
            s32 v = mpeg_get_bits_00131D30(dec, 1);
            field_select[direction] = v;
            field_select[direction + 2] = v;
        }
        mpeg_decode_motion_vector_boot(dec, &pmv[direction], dmvector, h_r_size, v_r_size, dual_prime, halve_vertical, 0);
        pmv[direction + 2].x = pmv[direction].x;
        pmv[direction + 2].y = pmv[direction].y;
    } else {
        field_select[direction] = mpeg_get_bits_00131D30(dec, 1);
        mpeg_decode_motion_vector_boot(dec, &pmv[direction], dmvector, h_r_size, v_r_size, dual_prime, halve_vertical, 0);
        field_select[direction + 2] = mpeg_get_bits_00131D30(dec, 1);
        mpeg_decode_motion_vector_boot(dec, &pmv[direction + 2], dmvector, h_r_size, v_r_size, dual_prime, halve_vertical, 0);
    }
}
/* localdecomp:end func_00131D30 */

/* localdecomp:start func_00131ED0 */
typedef struct {
    s32 idct_buffer;
    u8 pad4[0x138 - 4];
    s32 no_residual;
    u8 pad13C[0x140 - 0x13C];
} Blk_131ED0;

typedef struct {
    u8 pad0[0x12C];
    s32 error;
    u8 pad130[0x160 - 0x130];
    s32 picture_coding_type;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 picture_structure;
    s32 f188;
    s32 frame_pred_frame_dct;
    s32 concealment_vectors;
    u8 pad194[0x1C0 - 0x194];
    s32 reset_dc;
    s32 quantizer_scale_code;
    u8 pad1C8[0x5A4 - 0x1C8];
    Blk_131ED0 blk[1];
    u8 pad6E4[0x820 - 0x6E4];
    s32 cur_buffer;
    s32 f824;
    s32 refill_needed;
    s32 last_command;
    u8 pad830[0x848 - 0x830];
    s32 next_bits;
    s32 bits_valid;
    u8 pad850[0x858 - 0x850];
    s32 is_mpeg2;
} MpegDecoder;

extern void mpeg_ipu_sync();
extern long mpeg_ipu_wait_result();
extern s32 _Error();
extern s32 mpeg_get_bits_00131ED0();
extern void motion_vectors();
extern void mpeg_decode_motion_vector_boot();
extern void mpeg_flush_bits();
extern void mpeg_start_ipu_output_dma();
extern char mpeg_invalid_mb_type_message[];

/* Sends a command to the IPU and records its type, noting whether it leaves look-ahead bits to
   be fetched again. */
static __inline__ void ipucmd_131ED0(MpegDecoder *dec, u32 cmd)
{
    u32 m;

    *(volatile u32 *)0x10002000 = cmd;
    m = cmd & 0xF0000000;
    dec->last_command = m;
    if (m == 0x20000000 || m == 0x30000000 || m == 0x40000000) {
        dec->refill_needed = 0;
    } else {
        dec->refill_needed = 1;
    }
}

/* Decodes a coded macroblock: its type, motion type, DCT type, quantizer scale and motion
   vectors, then starts the IPU decoding the coefficient blocks into the IDCT buffer. Returns 0
   on a bitstream error, otherwise 1. */
s32 func_00131ED0(MpegDecoder *dec, s32 *mb_type, s32 *motion_type, s32 *dct_type, s32 *pmv, s32 *field_select, s32 dmvector)
{
    long result;
    u32 ipu_bp;
    long ipu_top;
    s32 type_code;
    s32 vector_count;
    s32 frame_format;
    s32 dual_prime;
    s32 halve_vertical;
    s32 v;

    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xF8FFFFFF) | (dec->picture_coding_type << 24);
    mpeg_ipu_sync(dec);
    ipucmd_131ED0(dec, 0x34000000);
    result = mpeg_ipu_wait_result(dec);
    ipu_bp = *(volatile u32 *)0x10002020;
    ipu_top = *(volatile long *)0x10002030;
    dec->next_bits = ipu_top;
    if (ipu_top < 0) {
        dec->bits_valid = -(ipu_bp & 0x1F) & 0x1F;
    } else {
        dec->bits_valid = 0x20;
    }
    dec->error = (s32)result == 0;
    type_code = (s16)result;
    *mb_type = type_code;
    if (type_code == 0) {
        _Error(dec, mpeg_invalid_mb_type_message);
        dec->error = 1;
        return 0;
    }
    /* Type bits: 1 intra, 2 coded pattern, 4 backward motion, 8 forward motion, 0x10 new
       quantizer scale. */
    if (type_code & 0xC) {
        if (dec->picture_structure == 3 && dec->frame_pred_frame_dct != 0) {
            *motion_type = 2;
        } else {
            *motion_type = mpeg_get_bits_00131ED0(dec, 2);
        }
    } else if (type_code & 1) {
        if (dec->concealment_vectors != 0) {
            *motion_type = (dec->picture_structure == 3) ? 2 : 1;
        }
    }
    if (dec->picture_structure == 3) {
        vector_count = (*motion_type == 1) ? 2 : 1;
        frame_format = (*motion_type == 2);
    } else {
        vector_count = (*motion_type == 2) ? 2 : 1;
        frame_format = 0;
    }
    dual_prime = (*motion_type == 3);
    halve_vertical = 0;
    if (!frame_format) {
        halve_vertical = (dec->picture_structure == 3);
    }
    *dct_type = (dec->picture_structure == 3 && dec->frame_pred_frame_dct == 0 && (*mb_type & 3)) ? mpeg_get_bits_00131ED0(dec, 1) : 0;
    if (*mb_type & 0x10) {
        dec->quantizer_scale_code = mpeg_get_bits_00131ED0(dec, 5);
    }
    if ((*mb_type & 8) || ((*mb_type & 1) && dec->concealment_vectors != 0)) {
        if (dec->is_mpeg2 != 0) {
            motion_vectors(dec, pmv, dmvector, field_select, 0, vector_count, frame_format, dec->f174 - 1, dec->f178 - 1, dual_prime, halve_vertical);
        } else {
            mpeg_decode_motion_vector_boot(dec, pmv, dmvector, dec->f168 - 1, dec->f168 - 1, 0, 0, dec->f164);
        }
    }
    if (dec->error != 0) {
        return 0;
    }
    if (*mb_type & 4) {
        if (dec->is_mpeg2 != 0) {
            motion_vectors(dec, pmv, dmvector, field_select, 1, vector_count, frame_format, dec->f17C - 1, dec->f180 - 1, 0, halve_vertical);
        } else {
            mpeg_decode_motion_vector_boot(dec, pmv + 2, dmvector, dec->f170 - 1, dec->f170 - 1, 0, 0, dec->f16C);
        }
    }
    if (dec->error != 0) {
        return 0;
    }
    if ((*mb_type & 1) && dec->concealment_vectors != 0) {
        mpeg_flush_bits(dec, 1);
    }
    if (*mb_type & 3) {
        mpeg_start_ipu_output_dma(dec->blk[dec->cur_buffer].idct_buffer, 0x300);
        mpeg_ipu_sync(dec);
        ipucmd_131ED0(dec, ((*mb_type & 1) << 27) | (((*dct_type << 25) | (dec->reset_dc << 26)) | ((dec->quantizer_scale_code << 16) | 0x20000000)));
    } else {
        dec->blk[dec->cur_buffer].no_residual = 1;
    }
    dec->reset_dc = 0;
    if (dec->error != 0) {
        return 0;
    }
    if (!(*mb_type & 1)) {
        dec->reset_dc = 1;
    }
    if ((*mb_type & 1) && dec->concealment_vectors == 0) {
        pmv[5] = 0;
        pmv[4] = 0;
        pmv[1] = 0;
        pmv[0] = 0;
        pmv[7] = 0;
        pmv[6] = 0;
        pmv[3] = 0;
        pmv[2] = 0;
    }
    if (dec->picture_coding_type == 2 && !(*mb_type & 9)) {
        pmv[5] = 0;
        pmv[4] = 0;
        pmv[1] = 0;
        pmv[0] = 0;
        if (dec->picture_structure == 3) {
            *motion_type = 2;
        } else {
            *motion_type = 1;
            *field_select = (dec->picture_structure == 2);
        }
    }
    return 1;
}
/* localdecomp:end func_00131ED0 */

/* localdecomp:start func_00132428 */
/* libmpeg: macroblock_address_increment through IPU VDEC; 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x12C];
    s32 error;           /* 0x12C */
    u8 pad130[0x828 - 0x130];
    s32 refill_needed;  /* 0x828 */
    s32 last_command;   /* 0x82C */
    u8 pad830[0x848 - 0x830];
    s32 next_bits;      /* 0x848 */
    s32 bits_valid;     /* 0x84C */
    u8 pad850[0x858 - 0x850];
    s32 is_mpeg2;           /* 0x858 */
} S_132428;

extern void mpeg_ipu_sync_00132428(S_132428 *);
extern long mpeg_ipu_wait_result_00132428(S_132428 *);
extern s32 mpeg_peek_bits_boot(S_132428 *, s32);
extern void mpeg_flush_bits(S_132428 *, s32);
extern void mpeg_error_format_00132428(S_132428 *, char *, s32);
extern char mpeg_invalid_mb_increment_message[];

/* Reads the macroblock address increment, adding 33 for each escape code and skipping stuffing
   codes. An invalid code is reported, sets the error flag and returns 1. */
s32 mpeg_read_mb_address_increment(S_132428 *dec) {
    s32 increment = 0;
    s32 again;

    do {
        long result;
        u32 code;
        s32 next_bits;
        mpeg_ipu_sync_00132428(dec);
        {
            u32 cmd = 0x30000000;
            *(volatile u32 *)0x10002000 = cmd;
            dec->last_command = cmd;
            dec->refill_needed = 0;
        }
        result = mpeg_ipu_wait_result_00132428(dec);
        {
            s32 bp = *(volatile s32 *)0x10002020;
            long top = *(volatile long *)0x10002030;
            dec->next_bits = top;
            if (top < 0) {
                dec->bits_valid = (0x20 - (bp & 0x1F)) & 0x1F;
            } else {
                dec->bits_valid = 0x20;
            }
        }
        dec->error = (s32)result == 0;
        code = (s16)result;
        switch (code) {
        case 0x22:
            again = 1;
            break;
        case 0x23:
            again = 1;
            increment += 0x21;
            break;
        case 0:
            next_bits = mpeg_peek_bits_boot(dec, 0xB);
            if (dec->is_mpeg2 != 0 && next_bits == 0xF) {
                mpeg_flush_bits(dec, 0xB);
                again = 1;
                break;
            }
            mpeg_error_format_00132428(dec, mpeg_invalid_mb_increment_message, code);
            dec->error = 1;
            return 1;
        default:
            increment += code;
            again = 0;
            break;
        }
    } while (again);
    return increment;
}
/* localdecomp:end func_00132428 */

/* localdecomp:start func_001325A0 */
typedef struct {
    u8 pad0[0x82C];
    int last_command;
    u8 pad830[0x868 - 0x830];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int aborted;
} S_1325A0;
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);

/* Waits while the IPU is busy without an error code, asking for more input when its FIFO runs
   low or the wait grows long. Gives up if decoding is aborted. */
void mpeg_ipu_wait_idle(S_1325A0 *dec)
{
    int spins;
    u32 ipu_bp;
    int last_command;
    u32 bits_left;

    spins = 0;
    while ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        ipu_bp = *(volatile u32 *)0x10002020;
        last_command = dec->last_command;
        bits_left = ((ipu_bp & 0xFF00) >> 1) + ((ipu_bp & 0x30000) >> 9) - (ipu_bp & 0x7F);
        if ((last_command == 0x20000000 || last_command == 0x30000000 || last_command == 0x40000000) && bits_left < 0x20 &&
            *(volatile u32 *)0x1000B420 == 0) {
            mpeg_dispatch_nodata_callback(dec->f868);
            if (dec->aborted) {
                goto err;
            }
            spins = 0;
        }
        if (spins++ > 0x1388) {
            mpeg_dispatch_nodata_callback(dec->f868);
            if (dec->aborted) {
            err:
                mpeg_abort_ipu_dma();
                dec->last_command = 0;
                return;
            }
            spins = 0;
        }
    }
    dec->last_command = 0;
}
/* localdecomp:end func_001325A0 */

/* localdecomp:start func_00132708 */
typedef struct {
    u8 pad0[0x82C];
    s32 last_command;
    u8 pad830[0x868 - 0x830];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;
} S_132708;

extern s32 mpeg_dispatch_nodata_callback_00132708(s32);
extern void mpeg_abort_ipu_dma(void);

/* Waits for the current IPU command to produce its result and returns the 64-bit command
   register, asking for more input when the FIFO runs low or the wait grows long. */
long mpeg_ipu_wait_result(S_132708 *dec)
{
    long result;
    s32 spins;
    u32 ipu_bp;
    s32 last_command;
    u32 bits_left;

    spins = 0;
    while ((result = *(volatile long *)0x10002000) < 0 && !(*(volatile u32 *)0x10002010 & 0x4000)) {
        ipu_bp = *(volatile u32 *)0x10002020;
        last_command = dec->last_command;
        bits_left = ((ipu_bp & 0xFF00) >> 1) + ((ipu_bp & 0x30000) >> 9) - (ipu_bp & 0x7F);
        if ((last_command == 0x20000000 || last_command == 0x30000000 || last_command == 0x40000000) && bits_left < 0x20
            && *(volatile u32 *)0x1000B420 == 0) {
            mpeg_dispatch_nodata_callback_00132708(dec->f868);
            if (dec->aborted != 0) {
                mpeg_abort_ipu_dma();
                break;
            }
            spins = 0;
        }
        if (spins++ >= 0x1F5) {
            mpeg_dispatch_nodata_callback_00132708(dec->f868);
            if (dec->aborted != 0) {
                mpeg_abort_ipu_dma();
                break;
            }
            spins = 0;
        }
    }
    dec->last_command = 0;
    return result;
}
/* localdecomp:end func_00132708 */

/* localdecomp:start func_00132888 */
/* libmpeg: get n bits through IPU FDEC; 2.9-ee-991111 */
static __inline__ void cmd_132888(S_132428 *dec, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    dec->last_command = cmd & 0xF0000000;
    if (dec->last_command == 0x20000000 || dec->last_command == 0x30000000 || dec->last_command == 0x40000000) {
        dec->refill_needed = 0;
    } else {
        dec->refill_needed = 1;
    }
}

/* Returns the next n bits of the video stream and advances past them. */
u32 mpeg_get_bits(S_132428 *dec, s32 n) {
    u32 bits;

    mpeg_ipu_sync(dec);
    if (dec->refill_needed != 0 || dec->bits_valid < n) {
        cmd_132888(dec, 0x40000000);
        dec->next_bits = mpeg_ipu_wait_result(dec);
    }
    bits = (u32)dec->next_bits >> (0x20 - n);
    dec->bits_valid = 0x20;
    cmd_132888(dec, n | 0x40000000);
    dec->next_bits = mpeg_ipu_wait_result(dec);
    return bits;
}
/* localdecomp:end func_00132888 */

/* localdecomp:start func_00132970 */
extern void mpeg_ipu_sync();
extern long mpeg_ipu_wait_result();

/* Returns the next n bits of the video stream without consuming them, refilling the look-ahead
   word first if needed. */
s32 mpeg_peek_bits_boot(S_132428 *dec, s32 n) {
    u8 *bytes;
    long result;
    volatile s32 *ipu_cmd;
    bytes = (u8 *)dec;
    if (*(s32 *)(bytes + 0x828) != 0 || *(s32 *)(bytes + 0x84C) < n) {
        mpeg_ipu_sync(bytes);
        ipu_cmd = (volatile s32 *)0x10002000; *ipu_cmd = 0x40000000;
        *(s32 *)(bytes + 0x828) = 0;
        *(s32 *)(bytes + 0x82C) = 0x40000000;
        result = mpeg_ipu_wait_result(bytes);
        *(s32 *)(bytes + 0x848) = (s32)result;
        *(s32 *)(bytes + 0x84C) = 0x20;
    }
    return (s32)((u32)*(s32 *)(bytes + 0x848) >> (-n));
}
/* localdecomp:end func_00132970 */

/* localdecomp:start func_00132A00 */
extern void mpeg_ipu_sync();
/* Skips a1 bits of the video stream and fetches the new look-ahead word. */
void mpeg_skip_bits_boot(u8 *dec, s32 bit_count) {
    s32 command_type;
    mpeg_ipu_sync(dec, bit_count);
    bit_count = bit_count | 0x40000000;
    *(volatile u32 *)0x10002000 = bit_count;
    command_type = bit_count & 0xF0000000;
    *(s32 *)(dec + 0x82C) = command_type;
    if (command_type == 0x20000000 || command_type == 0x30000000 || command_type == 0x40000000) {
        *(s32 *)(dec + 0x828) = 0;
    } else {
        *(s32 *)(dec + 0x828) = 1;
    }
    {
        long result = mpeg_ipu_wait_result(dec);
        *(s32 *)(dec + 0x848) = (s32)result;
        *(s32 *)(dec + 0x84C) = 0x20;
    }
}
/* localdecomp:end func_00132A00 */
