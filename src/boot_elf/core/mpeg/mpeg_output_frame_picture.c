#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_output_frame_picture.h"
#include "structs/kernel_types.h"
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

/* localdecomp:start func_00136360 */
typedef struct {
    long a;
    long b;
    long flags;
} MpegTimeStampSet;
typedef struct {
    u8 pad0[0x10];
    MpegTimeStampSet ts[2];
} MpegTimeStampOutput;
typedef struct {
    u8 pad0[8];
    int unk_08;
    u8 padC[0x8C - 0xC];
    int unk_8C;
    long unk_90;
    int unk_98;
    int counter;
    long field_count;
    u8 padA8[0xC0 - 0xA8];
    int unk_C0;
    int unk_C4;
    int unk_C8;
    int unk_CC;
    int unk_D0;
    int unk_D4;
    int unk_D8;
    int unk_DC;
    int unk_E0;
    int unk_E4;
    u8 padE8[0xF0 - 0xE8];
    int unk_F0;
    int unk_F4;
    int unk_F8;
    u8 padFC[0x100 - 0xFC];
    long unk_100;
    int unk_108;
    u8 pad10C[0x128 - 0x10C];
    int unk_128;
    u8 pad12C[0x834 - 0x12C];
    int unk_834;
    u8 pad838[0x868 - 0x838];
    MpegTimeStampOutput *unk_868;
} MpegFramePictureState;

/* Works out the timestamps and flags to report for a decoded picture. A picture with no PTS may
   get one extrapolated from the previous picture and its field count, and a pending forced PTS
   overrides both. */
static __inline__ void ts_136360(MpegFramePictureState *work, long *pts, long *dts, long *flags, MpegDecodedPicture *picture)
{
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
static __inline__ int chk_136360(MpegFramePictureState *work, MpegDecodedPicture *picture)
{
    extern s32 ksnprintf();
    extern char mpeg_small_picture_buffer_message[];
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

/* Outputs a decoded frame picture: fills in its timestamps, flags and display fields and, if it
   fits the output buffer, converts or copies it there and records the sequence's first frame
   number. */
void mpeg_output_frame_picture(MpegFramePictureState *work, MpegDecodedPicture *picture)
{
    extern void mpeg_convert_picture_boot();
    extern void _cpr8();
    extern u32 mpeg_display_field_counts[];

    ts_136360(work, &work->unk_868->ts[0].a, &work->unk_868->ts[0].b, &work->unk_868->ts[0].flags, picture);
    work->unk_98 = work->unk_868->ts[0].a;
    work->field_count = mpeg_display_field_counts[(int)(work->unk_868->ts[0].flags >> 5) & 0xF];
    work->unk_E0 = picture->unk_5C;
    work->unk_E4 = picture->unk_60;
    work->unk_C8 = picture->unk_44;
    work->unk_CC = picture->unk_48;
    work->unk_D0 = picture->unk_4C;
    work->unk_D4 = picture->unk_50;
    work->unk_D8 = picture->unk_54;
    work->unk_DC = picture->unk_58;
    if (chk_136360(work, picture) && picture->unk_28 == 1) {
        if (work->unk_C4) {
            mpeg_convert_picture_boot(work, picture);
        } else {
            _cpr8(work, picture);
        }
        if (work->unk_08 != 2) {
            work->unk_08 = 2;
            work->unk_C0 = work->unk_128;
        }
        work->unk_834 = 1;
    }
}
/* localdecomp:end func_00136360 */
