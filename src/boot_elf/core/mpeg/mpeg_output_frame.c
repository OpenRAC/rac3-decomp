#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_output_frame.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
int DIntr(void);
int EIntr(void);

/* localdecomp:start func_00136620 */
extern char mpeg_small_picture_buffer_message[];
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();

/* Works out the timestamps and flags to report for a decoded picture. A picture with no PTS may
   get one extrapolated from the previous picture and its field count, and a pending forced PTS
   overrides both. */
static inline void ts_136620(MpegFieldState *work, long *pts, long *dts, long *flags, MpegDecodedPicture *picture)
{
    long t;
    int field_count;
    int carry;
    int odd_count;

    if (work->unk_8C && picture->pts < 0 && work->unk_98 >= 0) {
            field_count = work->field_count;
            odd_count = field_count & 1;
            { long q = work->unk_90 & 1; long r = work->counter & 1; carry = odd_count & r & q; }
            *pts = work->unk_98 + ((int)((work->unk_90 * field_count) >> 1) + carry);
            if (odd_count & work->unk_90) {
                work->counter++;
            }
    } else {
        *pts = picture->pts;
    }
    if (work->unk_108 == 2 && work->unk_100 >= 0) {
        *pts = work->unk_100;
        work->unk_108 = 0;
        work->unk_100 = -1;
    }
    *dts = picture->dts;
    *flags = (long)picture->unk_34 << 8 | (long)picture->unk_38 << 7 | (long)picture->unk_3C << 6 | (long)picture->unk_40 << 5 | (long)picture->unk_30 << 3 | picture->unk_2C;
}

/* Checks that the picture fits the output buffer (by width and height, or by macroblock count)
   and reports an error if not. Returns nonzero if it fits. */
static inline int chk_136620(MpegFieldState *work, MpegDecodedPicture *picture)
{
    char buf[0x100];
    int fits;

    if (work->unk_F4) {
        fits = work->unk_F0 >= picture->width && work->unk_F4 >= picture->height;
    } else {
        fits = work->unk_F8 >= picture->mb_width * picture->mb_height;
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
void mpeg_output_field_pair(MpegFieldState *work, MpegDecodedPicture *field1, MpegDecodedPicture *field2, int frame_number)
{
    int order_flag;
    MpegDecodedPicture *top;
    MpegDecodedPicture *bot;

    order_flag = 0;
    if (work->unk_184 == 2) {
        top = field1;
        bot = field2;
        order_flag = 0x40;
    } else {
        top = field2;
        bot = field1;
    }
    ts_136620(work, &work->unk_868->ts[0].a, &work->unk_868->ts[0].b, &work->unk_868->ts[0].flags, top);
    work->unk_98 = work->unk_868->ts[0].a;
    work->field_count = 1;
    ts_136620(work, &work->unk_868->ts[1].a, &work->unk_868->ts[1].b, &work->unk_868->ts[1].flags, bot);
    work->unk_98 = work->unk_868->ts[1].a;
    work->field_count = 1;
    work->unk_868->ts[0].flags |= order_flag;
    work->unk_868->ts[1].flags |= order_flag;
    work->unk_E0 = top->unk_5C;
    work->unk_E4 = top->unk_60;
    work->unk_C8 = top->unk_44;
    work->unk_CC = bot->unk_48;
    work->unk_D4 = top->unk_50;
    work->unk_D8 = bot->unk_54;
    if (chk_136620(work, field1) && field1->unk_28 == 1 && field2->unk_28 == 1) {
        field1->mb_height <<= 1;
        if (work->unk_C4) {
            mpeg_convert_picture_boot(work, field1);
        } else {
            _cpr8(work, field1);
        }
        field1->mb_height >>= 1;
        if (work->unk_08 != 2) {
            work->unk_08 = 2;
            work->unk_C0 = work->unk_128;
        }
        work->unk_834 = 1;
    }
}
/* localdecomp:end func_00136620 */

/* localdecomp:start func_00136A40 */
typedef struct {
    u8 pad0[4];
    int unk_04;
    int unk_08;
    u8 padC[0xC0 - 0xC];
    int unk_C0;
    u8 padC4[0x128 - 0xC4];
    int decoded_count;
    u8 pad12C[0x130 - 0x12C];
    int unk_130;
    u8 pad134[0x184 - 0x134];
    int unk_184;
    u8 pad188[0x1CC - 0x188];
    int picture;
    u8 pad1D0[0x1DC - 0x1D0];
    MpegDecodedPicture *unk_1DC;
    u8 pad1E0[0x1EC - 0x1E0];
    MpegDecodedPicture *unk_1EC;
} MpegFlushState;
typedef struct {
    u8 pad0[8];
    int unk_08;
    u8 padC[0x40 - 0xC];
    MpegFlushState *unk_40;
} MpegFlushHandle;
extern char mpeg_missing_second_field_message[];
extern void mpeg_output_frame_picture(MpegFlushState *s, int a, int b);
void mpeg_output_field_pair(MpegFieldState *s, MpegDecodedPicture *a1, MpegDecodedPicture *a2, int n);

/* Outputs the picture still held by the decoder, if the sequence has started and there is one,
   and updates the handle's frame count. Reports an error instead if a second field is missing.
   Returns 1 if there was a picture. */
int mpeg_output_held_picture(MpegFlushHandle *mpeg)
{
    MpegFlushState *work;
    int had_picture;
    int decoded_count;

    work = mpeg->unk_40;
    had_picture = 0;
    if (work->unk_04 != 0 && work->unk_08 != 0) {
        decoded_count = work->decoded_count;
        if (work->unk_130) {
            _Error(work, mpeg_missing_second_field_message, decoded_count);
        } else if (work->unk_184 == 3) {
            mpeg_output_frame_picture(work, work->picture, decoded_count - 1);
        } else {
            mpeg_output_field_pair((MpegFieldState *)work, work->unk_1DC, work->unk_1EC, decoded_count - 1);
        }
        had_picture = 1;
        work->unk_130 = 0;
        mpeg->unk_08 = work->decoded_count - work->unk_C0;
        work->unk_04 = 0;
    }
    return had_picture;
}
/* localdecomp:end func_00136A40 */

/* localdecomp:start func_00136B00 */
typedef struct {
    u8 pad0[0x108];
    s32 unk_108;
    u8 pad10C[0x160 - 0x10C];
    s32 unk_160;
    u8 pad164[0x184 - 0x164];
    s32 unk_184;
    u8 pad188[0x1C8 - 0x188];
    s32 unk_1C8;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 unk_1D4;
    u8 pad1D8[0x1D8 - 0x1D8];
    s32 unk_1D8;
    u8 pad1DC[0x1E4 - 0x1DC];
    s32 unk_1E4;
    u8 pad1E8[0x1E8 - 0x1E8];
    s32 second_picture;
    u8 pad1EC[0x1F4 - 0x1EC];
    s32 second_picture2;
} MpegDisplayOrder;

/* Outputs the picture that is next in display order: the current one for what is probably a B
   picture (coding type 3), otherwise the held reference. Does nothing until a picture is ready. */
void mpeg_output_frame(MpegDisplayOrder *work, s32 decoded_count, s32 pictures_ready) {
    s32 first_picture;
    s32 second_picture;

    if (pictures_ready != 0) {
        if (work->unk_184 == 3) {
            if (work->unk_160 == 3) {
                first_picture = work->unk_1D4;
            } else {
                first_picture = work->unk_1C8;
            }
            mpeg_output_frame_picture((MpegFlushState *)work, first_picture, decoded_count - 1);
        } else {
            if (work->unk_160 == 3) {
                first_picture = work->unk_1E4;
                second_picture = work->second_picture2;
            } else {
                first_picture = work->unk_1D8;
                second_picture = work->second_picture;
            }
            mpeg_output_field_pair((MpegFieldState *)work, (MpegDecodedPicture *)first_picture, (MpegDecodedPicture *)second_picture, decoded_count - 1);
        }
    }
    if (work->unk_108 == 1) {
        work->unk_108 = 2;
    }
}
/* localdecomp:end func_00136B00 */
