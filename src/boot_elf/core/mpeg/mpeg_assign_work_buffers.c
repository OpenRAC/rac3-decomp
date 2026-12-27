#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_assign_work_buffers.h"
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
extern s32 _Error();
int mpeg_get_bits_001345A8(void *s, int n);

/* localdecomp:start func_00134FD8 */
typedef struct {
    u8 pad0[0x5A0];
    u32 ref_buffer0;
    u32 idct_buffer0;
    u8 pad5A8[0x6E0 - 0x5A8];
    u32 ref_buffer1;
    u32 idct_buffer1;
    u8 pad6E8[0x820 - 0x6E8];
    u32 cur_buffer;
    u8 pad824[0x830 - 0x824];
    u32 pred_buffer;
    u8 pad834[0x87C - 0x834];
    s32 buffer_type;
} MpegWorkBuffers;
extern char mpeg_unknown_buffer_type_message[];

/* Marks the IPU as MPEG-1 and assigns the reference, IDCT and prediction buffers, either at
   fixed scratchpad addresses (type 0) or inside the decoder's work area through uncached
   addresses (type 1). Other types are reported as errors. */
void mpeg_assign_work_buffers(MpegWorkBuffers *dec)
{
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFF7FFFFF) | 0x800000;
    if (dec->buffer_type == 0) {
        u32 ref_buffer = 0x70000000;
        u32 pred_buffer = 0x70003600;
        dec->pred_buffer = pred_buffer;
        dec->ref_buffer0 = ref_buffer;
        dec->idct_buffer0 = 0x70001800;
        dec->ref_buffer1 = 0x70001B00;
        dec->idct_buffer1 = 0x70003300;
        dec->cur_buffer = 0;
    } else if (dec->buffer_type == 1) {
        dec->pred_buffer = (u32)dec + 0xE80;
        dec->idct_buffer0 = (((u32)dec + 0x880) & 0xFFFFFFF) | 0x30000000;
        dec->idct_buffer1 = (((u32)dec + 0xB80) & 0xFFFFFFF) | 0x30000000;
        dec->ref_buffer0 = 0;
        dec->ref_buffer1 = 0;
        dec->cur_buffer = 0;
    } else {
        _Error(dec, mpeg_unknown_buffer_type_message);
    }
}
/* localdecomp:end func_00134FD8 */
