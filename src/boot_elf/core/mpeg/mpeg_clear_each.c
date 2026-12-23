#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_clear_each.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int kprintf();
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

/* localdecomp:start func_001352E0 */
typedef struct {
    u8 pad0[0x1C0];
    s32 reset_dc;
    u8 pad1C4[0x828 - 0x1C4];
    s32 refill_needed;
} MpegResetState;

/* Resets the decoder's IPU state and stops the IPU and scratchpad DMA channels. */
void mpeg_clear_each(MpegResetState *dec)
{
    extern void sce_ipu_sync();
    s32 interrupts_were_on;

    dec->refill_needed = 1;
    dec->reset_dc = 0;
    interrupts_were_on = DIntr();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = 0;
    *(volatile u32 *)0x1000B400 = 0;
    *(volatile u32 *)0x1000D400 = 0;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_on) {
        EIntr_00133BB8();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000D420 = 0;
    *(volatile u32 *)0x10002010 = 0x40000000;
    sce_ipu_sync(0, 0);
}
/* localdecomp:end func_001352E0 */

/* localdecomp:start func_001353A8 */
typedef struct {
    s32 end_of_sequence;
    u8 pad4[0xA8 - 4];
    s32 i_limit;
    s32 p_limit;
    s32 b_limit;
    s32 i_count;
    s32 p_count;
    s32 b_count;
    u8 padC0[0xE8 - 0xC0];
    s32 first_structure;
    u32 image_address;
    u8 padF0[0x184 - 0xF0];
    s32 picture_structure;
    u8 pad188[0x834 - 0x188];
    s32 f834;
    u8 pad838[0x858 - 0x838];
    s32 is_mpeg2;
    u8 pad85C[0x878 - 0x85C];
    s32 aborted;
} MpegDecodeState;
typedef struct {
    u8 pad0[0x40];
    MpegDecodeState *x40;
} MpegDecodeHandle;
extern char mpeg_image_alignment_message[];
extern char mpeg_reinit_libipu_message[];
extern char mpeg_get_picture_aborted_message[];

/* Decodes pictures until one is output or the sequence ends, decoding or skipping each according
   to the limit for its coding type. Returns 1 on success and -1 on a misaligned image buffer or
   abort. */
s32 mpeg_decode_until_output(MpegDecodeHandle *mpeg)
{
    extern s32 mpeg_read_headers_until_picture();
    extern s32 mpeg_decode_or_skip();
    extern s32 mpeg_output_held_picture();
    MpegDecodeState *dec;
    s32 decode_result;
    s32 coding_type;

    decode_result = 0;
    coding_type = 1;
    dec = mpeg->x40;
    dec->end_of_sequence = 0;
    if (dec->image_address & 0x3F) {
        mpeg_error_format(dec, mpeg_image_alignment_message, dec->image_address);
        return -1;
    }
    if (dec->aborted) {
        kprintf(mpeg_reinit_libipu_message);
        return -1;
    }
    dec->f834 = 0;
    do {
        if (decode_result != -1) {
            do {
                coding_type = mpeg_read_headers_until_picture(dec);
                if (coding_type < 0) {
                    return -1;
                }
                if (coding_type == 0) {
                    break;
                }
                if (dec->picture_structure == dec->first_structure) {
                    break;
                }
            } while (dec->is_mpeg2 != 0);
        }
        switch (coding_type) {
        case 0:
            mpeg_output_held_picture(mpeg);
            dec->end_of_sequence = 1;
            break;
        case 1:
            dec->b_count = 0;
            dec->p_count = 0;
            dec->i_count = 0;
            decode_result = mpeg_decode_or_skip(mpeg, 0, dec->i_limit);
            dec->i_count++;
            break;
        case 2:
            decode_result = mpeg_decode_or_skip(mpeg, dec->p_count, dec->p_limit);
            dec->p_count++;
            break;
        case 3:
        case 4:
            decode_result = mpeg_decode_or_skip(mpeg, dec->b_count, dec->b_limit);
            dec->b_count++;
            break;
        }
        if (dec->aborted) {
            kprintf(mpeg_get_picture_aborted_message);
            return -1;
        }
        if (dec->f834) {
            return 1;
        }
    } while (dec->end_of_sequence == 0);
    return 1;
}
/* localdecomp:end func_001353A8 */

/* localdecomp:start func_00135560 */
typedef struct MpegPictureRecord {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ long pts;
    /* 0x20 */ long dts;
    /* 0x28 */ s32 decoded;
    /* 0x2C */ s32 f2C;
    /* 0x30 */ s32 f30;
    /* 0x34 */ s32 f34;
    /* 0x38 */ s32 f38;
    /* 0x3C */ s32 f3C;
    /* 0x40 */ s32 f40;
    /* 0x44 */ s32 f44;
    /* 0x48 */ s32 f48;
    /* 0x4C */ s32 f4C;
    /* 0x50 */ s32 f50;
    /* 0x54 */ s32 f54;
    /* 0x58 */ s32 f58;
    /* 0x5C */ s32 f5C;
    /* 0x60 */ s32 f60;
} MpegPictureRecord;

typedef struct MpegReferenceState {
    /* 0x000 */ u8 pad0[0xB4];
    /* 0x0B4 */ s32 i_count;
    /* 0x0B8 */ s32 p_count;
    /* 0x0BC */ u8 pad1[0xFC - 0xBC];
    /* 0x0FC */ s32 flagFC;
    /* 0x100 */ u8 pad2[0x14C - 0x100];
    /* 0x14C */ s32 f14C;
    /* 0x150 */ u8 pad3[0x158 - 0x150];
    /* 0x158 */ s32 f158;
    /* 0x15C */ s32 f15C;
    /* 0x160 */ s32 coding_type;
    /* 0x164 */ u8 pad4[0x184 - 0x164];
    /* 0x184 */ s32 picture_structure;
    /* 0x188 */ s32 f188;
    /* 0x18C */ u8 pad5[0x194 - 0x18C];
    /* 0x194 */ s32 f194;
    /* 0x198 */ s32 f198;
    /* 0x19C */ s32 f19C;
    /* 0x1A0 */ s32 f1A0;
    /* 0x1A4 */ s32 f1A4;
    /* 0x1A8 */ s32 f1A8;
    /* 0x1AC */ s32 f1AC;
    /* 0x1B0 */ s32 f1B0;
    /* 0x1B4 */ s32 flag1B4;
    /* 0x1B8 */ s32 flag1B8;
    /* 0x1BC */ u8 pad6[0x1C8 - 0x1BC];
    /* 0x1C8 */ MpegPictureRecord *forward_frame;
    /* 0x1CC */ MpegPictureRecord *backward_frame;
    /* 0x1D0 */ MpegPictureRecord *current_frame;
    /* 0x1D4 */ MpegPictureRecord *b_frame;
    /* 0x1D8 */ MpegPictureRecord *forward_top;
    /* 0x1DC */ MpegPictureRecord *backward_top;
    /* 0x1E0 */ MpegPictureRecord *current_top;
    /* 0x1E4 */ MpegPictureRecord *b_top;
    /* 0x1E8 */ MpegPictureRecord *forward_bottom;
    /* 0x1EC */ MpegPictureRecord *backward_bottom;
    /* 0x1F0 */ MpegPictureRecord *current_bottom;
    /* 0x1F4 */ MpegPictureRecord *b_bottom;
    /* 0x1F8 */ u8 pad7[0x838 - 0x1F8];
    /* 0x838 */ long pts;
    /* 0x840 */ long dts;
} MpegReferenceState;

/* Rotates the reference pictures for the new picture, picks the record to decode into and stamps
   it with the header values. Returns 1 if the references it needs are available. second_field
   stops the references rotating again for a field pair. */
s32 mpeg_update_ref_image(MpegReferenceState *dec, s32 second_field) {
    MpegPictureRecord *picture;
    s32 can_decode;
    s32 refs_needed;
    MpegPictureRecord *tmp;
    MpegPictureRecord *reference;
    s32 structure;
    s32 coding_type;

    picture = 0;
    can_decode = 0;
    structure = dec->picture_structure;
    coding_type = dec->coding_type;
    refs_needed = (structure == 3) ? 2 : 4;
    if (coding_type == 3) {
        dec->current_frame = dec->b_frame;
        dec->current_top = dec->b_top;
        dec->current_bottom = dec->b_bottom;
        if (dec->i_count + dec->p_count >= refs_needed) {
            dec->flagFC = 0;
            dec->flag1B8 = 0;
            dec->flag1B4 = 0;
        }
        if ((dec->flagFC != 0 || dec->flag1B8 != 0) && dec->flag1B4 == 0) {
            MpegPictureRecord *ra = dec->forward_frame;
            MpegPictureRecord *rb = dec->forward_top;
            MpegPictureRecord *rc;
            ra->decoded = 0;
            rc = dec->forward_bottom;
            rb->decoded = 0;
            rc->decoded = 0;
            structure = dec->picture_structure;
        }
        dec->flagFC = 0;
        dec->flag1B8 = 0;
        if (structure == 3) {
            if (dec->forward_frame->decoded == 1 || dec->flag1B4 != 0) {
                if (dec->backward_frame->decoded == 1) {
                    can_decode = 1;
                }
            }
        } else {
            if ((dec->forward_top->decoded == 1 && dec->forward_bottom->decoded == 1) || dec->flag1B4 != 0) {
                if (dec->backward_top->decoded == 1) {
                    if (dec->backward_bottom->decoded == 1) {
                        can_decode = 1;
                    }
                }
            }
        }
    } else {
        if (second_field == 0) {
            tmp = dec->forward_frame;
            dec->forward_frame = dec->backward_frame;
            dec->backward_frame = tmp;
            tmp = dec->forward_top;
            dec->forward_top = dec->backward_top;
            dec->backward_top = tmp;
            tmp = dec->forward_bottom;
            dec->forward_bottom = dec->backward_bottom;
            dec->backward_bottom = tmp;
        }
        dec->current_frame = dec->backward_frame;
        dec->current_top = dec->backward_top;
        dec->current_bottom = dec->backward_bottom;
        if (structure == 3) {
            if (coding_type != 2 || dec->forward_frame->decoded == 1) {
                can_decode = 1;
            }
        } else {
            reference = (structure == 1) ? dec->current_bottom : dec->current_top;
            if (coding_type != 2 || (second_field != 0 && reference->decoded == 1) ||
                (dec->forward_top->decoded == 1 && dec->forward_bottom->decoded == 1)) {
                can_decode = 1;
            }
        }
    }
    switch (structure) {
    case 3:
        picture = dec->current_frame;
        break;
    case 1:
        picture = dec->current_top;
        break;
    case 2:
        picture = dec->current_bottom;
        break;
    }
    picture->decoded = 0;
    {
        long pts = dec->pts;
        s32 coding_type_value = dec->coding_type;
        picture->pts = pts;
        picture->f2C = coding_type_value;
    }
    {
        long dts = dec->dts;
        s32 structure_value = dec->picture_structure;
        picture->dts = dts;
        picture->f30 = structure_value;
    }
    picture->f34 = dec->f14C;
    picture->f38 = dec->f198;
    picture->f3C = dec->f188;
    picture->f40 = dec->f194;
    picture->f44 = dec->f19C;
    picture->f48 = dec->f1A0;
    picture->f4C = dec->f1A4;
    picture->f50 = dec->f1A8;
    picture->f54 = dec->f1AC;
    picture->f58 = dec->f1B0;
    picture->f5C = dec->f158;
    picture->f60 = dec->f15C;
    return can_decode;
}
/* localdecomp:end func_00135560 */

/* localdecomp:start func_00135818 */
typedef struct MpegFrameDecodeState {
    u8 pad0[4];
    s32 f4;
    s32 started;
    u8 padC[0x18 - 0xC];
    s32 (*nodata_callback)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 frame_base;
    u8 padC4[0x128 - 0xC4];
    s32 frame_index;
    s32 pad12C;
    s32 second_field;
    u8 pad134[0x184 - 0x134];
    s32 picture_structure;
    u8 pad188[0x878 - 0x188];
    s32 aborted;
} MpegFrameDecodeState;
typedef struct MpegFrameHandle {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x40 - 0xC];
    MpegFrameDecodeState *ctx;
} MpegFrameHandle;

/* Handles a frame picture: decodes it while count is below limit (or limit is -1), otherwise
   skips it and calls callback 1, then outputs the next frame. Returns whether the picture was
   decoded or, when skipped, could have been. */
s32 mpeg_decode_frame_picture(MpegFrameHandle *mpeg, s32 count, s32 limit) {
    extern s32 mpeg_dec_picture(MpegFrameDecodeState *);
    extern void mpeg_output_frame(MpegFrameDecodeState *, s32, s32);
    MpegFrameDecodeState *dec = mpeg->ctx;
    s32 skipped = 0;
    s32 result;
    s32 event[8];

    if (limit == -1 || count < limit) {
        if (dec->started == 0) {
            mpeg->f8 = 0;
            dec->started = 1;
        }
        {
            s32 v;
            s32 t = mpeg_update_ref_image((MpegReferenceState *)dec, 0);
            v = 0;
            if (t != 0) {
                v = mpeg_dec_picture(dec) != 0;
            }
            result = v;
        }
    } else {
        result = mpeg_update_ref_image((MpegReferenceState *)dec, 0);
        event[0] = 1;
        if (mpeg != 0) {
            MpegFrameDecodeState *t = mpeg->ctx;
            if (t != 0) {
                s32 (*fn)(void *, s32 *, s32) = t->nodata_callback;
                if (fn != 0) {
                    s32 old;
                    s32 cur;
                    s32 r;
                    old = (s32)CpuSwapGp((void *)t->gp);
                    r = fn(mpeg, event, *(s32 *)((u8 *)t + event[0] * 12 + 0x10));
                    cur = (s32)CpuSwapGp((void *)old);
                }
            }
        }
        skipped = 1;
    }
    if (dec->aborted != 0) {
        return 0;
    }
    mpeg_output_frame(dec, dec->frame_index, dec->f4);
    if (dec->picture_structure != 3 && skipped == 0) {
        dec->second_field = dec->second_field == 0;
    }
    mpeg->f8 = dec->frame_index - dec->frame_base;
    if (dec->second_field == 0) {
        dec->frame_index += 1;
        dec->f4 += 1;
    }
    return result;
}
/* localdecomp:end func_00135818 */

/* localdecomp:start func_00135988 */
typedef struct MpegFieldDecodeState {
    s32 end_of_sequence;
    s32 f4;
    s32 started;
    u8 padC[0x18 - 0xC];
    s32 (*nodata_callback)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 frame_base;
    u8 padC4[0xE8 - 0xC4];
    s32 first_structure;
    u8 padEC[0x128 - 0xEC];
    s32 frame_index;
    s32 pad12C;
    s32 second_field;
    u8 pad134[0x184 - 0x134];
    s32 picture_structure;
    u8 pad188[0x878 - 0x188];
    s32 aborted;
} MpegFieldDecodeState;
typedef struct MpegFieldHandle {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x40 - 0xC];
    MpegFieldDecodeState *ctx;
} MpegFieldHandle;

/* Handles a field picture pair: decodes or skips the first field, parses the second field's
   header, checks it has the opposite parity, does the same for it and outputs the frame. Returns
   -1 on a parity mismatch, otherwise whether the second field was decoded. */
s32 mpeg_decode_field_pictures(MpegFieldHandle *mpeg, s32 count, s32 limit) {
    extern s32 mpeg_dec_picture(MpegFieldDecodeState *);
    extern s32 mpeg_read_headers_until_picture(MpegFieldDecodeState *);
    extern s32 mpeg_output_held_picture(MpegFieldHandle *);
    extern void mpeg_output_frame(MpegFieldDecodeState *, s32, s32);
    MpegFieldDecodeState *dec = mpeg->ctx;
    s32 decode = 0;
    s32 result;
    s32 expected_structure;
    s32 event[8];

    dec->second_field = 0;
    if (limit == -1 || count < limit) {
        decode = 1;
    }
    if (dec->started == 0) {
        mpeg->f8 = 0;
        dec->started = 1;
    }
    if (mpeg_update_ref_image((MpegReferenceState *)dec, 0) != 0 && decode != 0) {
        mpeg_dec_picture(dec);
    }
    if (dec->aborted != 0) {
        return 0;
    }
    dec->second_field = 1;
    if (mpeg_read_headers_until_picture(dec) == 0) {
        mpeg_output_held_picture(mpeg);
        dec->end_of_sequence = 1;
        return 0;
    }
    expected_structure = (dec->first_structure ^ 1) != 0 ? 1 : 2;
    if (dec->picture_structure != expected_structure) {
        return -1;
    }
    {
        s32 t = 0;
        if (mpeg_update_ref_image((MpegReferenceState *)dec, 1) != 0) {
            t = 1;
        }
        result = 0;
        if (t != 0 && decode != 0) {
            if (mpeg_dec_picture(dec) != 0) {
                result = 1;
            }
        }
    }
    if (dec->aborted != 0) {
        return 0;
    }
    mpeg_output_frame(dec, dec->frame_index, dec->f4);
    dec->second_field = 0;
    mpeg->f8 = dec->frame_index - dec->frame_base;
    dec->frame_index += 1;
    dec->f4 += 1;
    if (decode == 0) {
        event[0] = 1;
        if (mpeg != 0) {
            MpegFieldDecodeState *t = mpeg->ctx;
            if (t != 0) {
                s32 (*fn)(void *, s32 *, s32) = t->nodata_callback;
                if (fn != 0) {
                    s32 old;
                    s32 cur;
                    s32 r;
                    old = (s32)CpuSwapGp((void *)t->gp);
                    r = fn(mpeg, event, *(s32 *)((u8 *)t + event[0] * 12 + 0x10));
                    cur = (s32)CpuSwapGp((void *)old);
                }
            }
        }
    }
    return result;
}
/* localdecomp:end func_00135988 */

/* localdecomp:start func_00135B50 */
extern s32 EIntr(void);
extern void sce_ipu_init(void);
/* Stops both IPU DMA channels and initializes the IPU. Always returns 1. */
s32 func_00135B50(void) {
    s32 interrupts_were_on = DIntr();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000B400 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_on) {
        EIntr();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    sce_ipu_init();
    return 1;
}
/* localdecomp:end func_00135B50 */

/* localdecomp:start func_00135C00 */
/* Returns 1. */
s32 mpeg_finish_stub_boot(void) {
    return 1;
}
/* localdecomp:end func_00135C00 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00135C08);
