#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_output_frame.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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

/* localdecomp:start func_00136620 */
typedef struct {
    u8 pad0[4];
    int width;
    int height;
    int mb_width;
    int mb_height;
    u8 pad14[4];
    long pts;
    long dts;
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

/* Works out the timestamps and flags to report for a decoded picture. A picture with no PTS may
   get one extrapolated from the previous picture and its field count, and a pending forced PTS
   overrides both. */
static inline void ts_136620(MpegFieldState *work, long *pts, long *dts, long *flags, MpegField *picture)
{
    long t;
    int field_count;
    int carry;
    int odd_count;

    if (work->f8C && picture->pts < 0 && work->f98 >= 0) {
            field_count = work->fA0;
            odd_count = field_count & 1;
            { long q = work->f90 & 1; long r = work->f9C & 1; carry = odd_count & r & q; }
            *pts = work->f98 + ((int)((work->f90 * field_count) >> 1) + carry);
            if (odd_count & work->f90) {
                work->f9C++;
            }
    } else {
        *pts = picture->pts;
    }
    if (work->f108 == 2 && work->f100 >= 0) {
        *pts = work->f100;
        work->f108 = 0;
        work->f100 = -1;
    }
    *dts = picture->dts;
    *flags = (long)picture->f34 << 8 | (long)picture->f38 << 7 | (long)picture->f3C << 6 | (long)picture->f40 << 5 | (long)picture->f30 << 3 | picture->f2C;
}

/* Checks that the picture fits the output buffer (by width and height, or by macroblock count)
   and reports an error if not. Returns nonzero if it fits. */
static inline int chk_136620(MpegFieldState *work, MpegField *picture)
{
    char buf[0x100];
    int fits;

    if (work->fF4) {
        fits = work->fF0 >= picture->width && work->fF4 >= picture->height;
    } else {
        fits = work->fF8 >= picture->mb_width * picture->mb_height;
    }
    if (!fits) {
        ksnprintf(buf, 0x100, mpeg_small_picture_buffer_message, picture->width, picture->height);
        _Error(work, buf);
    }
    return fits;
}

/* Outputs a picture held as two fields: fills in timestamps and flags for both, in an order that
   depends on the current picture structure (flag bit 0x40 is set when it is 2), then converts or
   copies them through the first descriptor as one picture of twice the height. */
void mpeg_output_field_pair(MpegFieldState *work, MpegField *field1, MpegField *field2, int frame_number)
{
    int order_flag;
    MpegField *top;
    MpegField *bot;

    order_flag = 0;
    if (work->f184 == 2) {
        top = field1;
        bot = field2;
        order_flag = 0x40;
    } else {
        top = field2;
        bot = field1;
    }
    ts_136620(work, &work->f868->ts[0].a, &work->f868->ts[0].b, &work->f868->ts[0].c, top);
    work->f98 = work->f868->ts[0].a;
    work->fA0 = 1;
    ts_136620(work, &work->f868->ts[1].a, &work->f868->ts[1].b, &work->f868->ts[1].c, bot);
    work->f98 = work->f868->ts[1].a;
    work->fA0 = 1;
    work->f868->ts[0].c |= order_flag;
    work->f868->ts[1].c |= order_flag;
    work->fE0 = top->f5C;
    work->fE4 = top->f60;
    work->fC8 = top->f44;
    work->fCC = bot->f48;
    work->fD4 = top->f50;
    work->fD8 = bot->f54;
    if (chk_136620(work, field1) && field1->f28 == 1 && field2->f28 == 1) {
        field1->mb_height <<= 1;
        if (work->fC4) {
            mpeg_convert_picture_boot(work, field1);
        } else {
            _cpr8(work, field1);
        }
        field1->mb_height >>= 1;
        if (work->f8 != 2) {
            work->f8 = 2;
            work->fC0 = work->f128;
        }
        work->f834 = 1;
    }
}
/* localdecomp:end func_00136620 */

/* localdecomp:start func_00136A40 */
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

/* Outputs the picture still held by the decoder, if the sequence has started and there is one,
   and updates the handle's frame count. Reports an error instead if a second field is missing.
   Returns 1 if there was a picture. */
int mpeg_output_held_picture(MpegFlushHandle *mpeg)
{
    MpegFlushState *work;
    int had_picture;
    int decoded_count;

    work = mpeg->f40;
    had_picture = 0;
    if (work->f4 != 0 && work->f8 != 0) {
        decoded_count = work->f128;
        if (work->f130) {
            _Error(work, mpeg_missing_second_field_message, decoded_count);
        } else if (work->f184 == 3) {
            mpeg_output_frame_picture(work, work->f1CC, decoded_count - 1);
        } else {
            mpeg_output_field_pair((MpegFieldState *)work, work->f1DC, work->f1EC, decoded_count - 1);
        }
        had_picture = 1;
        work->f130 = 0;
        mpeg->f8 = work->f128 - work->fC0;
        work->f4 = 0;
    }
    return had_picture;
}
/* localdecomp:end func_00136A40 */

/* localdecomp:start func_00136B00 */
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

/* Outputs the picture that is next in display order: the current one for what is probably a B
   picture (coding type 3), otherwise the held reference. Does nothing until a picture is ready. */
void mpeg_output_frame(MpegDisplayOrder *work, s32 decoded_count, s32 pictures_ready) {
    s32 first_picture;
    s32 second_picture;

    if (pictures_ready != 0) {
        if (work->f184 == 3) {
            if (work->f160 == 3) {
                first_picture = work->f1D4;
            } else {
                first_picture = work->f1C8;
            }
            mpeg_output_frame_picture((MpegFlushState *)work, first_picture, decoded_count - 1);
        } else {
            if (work->f160 == 3) {
                first_picture = work->f1E4;
                second_picture = work->f1F4;
            } else {
                first_picture = work->f1D8;
                second_picture = work->f1E8;
            }
            mpeg_output_field_pair((MpegFieldState *)work, (MpegField *)first_picture, (MpegField *)second_picture, decoded_count - 1);
        }
    }
    if (work->f108 == 1) {
        work->f108 = 2;
    }
}
/* localdecomp:end func_00136B00 */
