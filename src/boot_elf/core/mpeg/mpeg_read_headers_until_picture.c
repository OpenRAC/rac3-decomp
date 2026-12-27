#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_read_headers_until_picture.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot_00133C58(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern u32 mpeg_get_bits();
extern void mpeg_skip_header_bits_boot();
int mpeg_get_bits_001345A8(void *s, int n);

/* localdecomp:start func_00134C08 */
typedef struct {
    u8 pad0[0x160];
    s32 picture_coding_type;
    u8 pad164[0x838 - 0x164];
    long pts;
    long dts;
    u8 pad848[0x868 - 0x848];
    s32 unk_868;
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;
} MpegReadHeadersUntilPictureMpegHeaderState;


extern void mpeg_byte_align_boot_00134C08();
extern s32 mpeg_peek_bits_boot_00134C08();
extern void mpeg_sequence_header();
extern void _groupOfPicturesHeader();
extern void mpeg_picture_header();
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);

/* Parses headers up to the next picture and reports its time stamps through a callback. Returns
   the picture coding type, 0 at the end of the sequence or -1 if aborted. */
s32 mpeg_read_headers_until_picture(MpegReadHeadersUntilPictureMpegHeaderState *dec)
{
    MpegReadHeadersUntilPictureMpegCallbackEvent event;

    for (;;) {
        if (dec->aborted != 0) {
            return -1;
        }
        mpeg_byte_align_boot_00134C08(dec);
        while (mpeg_peek_bits_boot_00134C08(dec, 0x18) != 1 && dec->aborted == 0) {
            mpeg_skip_header_bits_boot(dec, 8);
        }
        switch (mpeg_get_bits(dec, 0x20)) {
        case 0x1B3:
            mpeg_sequence_header(dec);
            break;
        case 0x1B7:
            return 0;
        case 0x1B8:
            _groupOfPicturesHeader(dec);
            break;
        case 0x100:
            mpeg_picture_header(dec);
            event.type = 5;
            event.pts = -1;
            event.dts = -1;
            mpeg_dispatch_callback_boot(dec->unk_868, (s32 *)&event);
            dec->pts = event.pts;
            dec->dts = event.dts;
            return dec->picture_coding_type;
        }
    }
}
/* localdecomp:end func_00134C08 */
