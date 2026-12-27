#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/sce_mpeg_get_picture.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
int mpeg_get_bits_001345A8(void *s, int n);


/* localdecomp:start func_00135C10 */
typedef struct {
    /* 0x00 */ u8 pad[0xC4];
    /* 0xC4 */ s32 unk_C4;
    /* 0xC8 */ u8 pad2[0x24];
    /* 0xEC */ s32 image_address;
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ s32 unk_F4;
    /* 0xF8 */ s32 capacity;
} SceMpegGetPictureMpegPictureRequest;
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ SceMpegGetPictureMpegPictureRequest *dec;
} SceMpegGetPictureMpegPictureRequestHandle;
extern s32 mpeg_decode_until_output(SceMpegGetPictureMpegPictureRequestHandle *);
/* Gets the next picture: records the output image address (through the uncached mirror) and b,
   probably the buffer's size in macroblocks, then runs the decode loop. */
void sce_mpeg_get_picture(SceMpegGetPictureMpegPictureRequestHandle *mpeg, u32 image, s32 capacity) {
    SceMpegGetPictureMpegPictureRequest *dec = mpeg->dec;
    dec->unk_C4 = 1;
    dec->image_address = (image & 0x0FFFFFFF) | 0x20000000;
    dec->capacity = capacity;
    dec->unk_F4 = 0;
    dec->unk_F0 = 0;
    mpeg_decode_until_output(mpeg);
}
/* localdecomp:end func_00135C10 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00135C58);
