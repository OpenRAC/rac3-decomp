#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/cpr8.h"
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
int mpeg_get_bits_001345A8(void *s, int n);

/* localdecomp:start func_001360D0 */
typedef struct {
    u8 pad0[0xEC];
    u32 unk_EC;
    u8 padF0[4];
    int unk_F4;
    int unk_F8;
    u8 padFC[0x184 - 0xFC];
    int unk_184;
} MpegDestination;
typedef struct {
    u32 unk_00;
    u8 pad4[0xC - 4];
    int mb_width;
    int mb_height;
} Cpr8MpegCopySource;
int DIntr(void);
int EIntr(void);

/* Copies a decoded picture from the work buffer to the output buffer one macroblock column at a
   time, going through the scratchpad by DMA so the columns can be laid out at the output's
   height. A picture split into two fields is written as two halves. */
void _cpr8(MpegDestination *work, Cpr8MpegCopySource *picture)
{
    u32 src;
    u32 dst;
    int column_bytes;
    int column_qwords;
    int stride;
    int field_count;
    u32 field_dst;
    int field;
    int column;
    int interrupts_were_on;
    u32 next_src;
    u32 next_dst;

    src = picture->unk_00 & 0x0FFFFFFF;
    field_dst = work->unk_EC & 0x0FFFFFFF;
    if (work->unk_184 == 3 || work->unk_F4 == 0) {
        column_bytes = picture->mb_height * 0x180;
        column_qwords = column_bytes >> 4;
        if (work->unk_F4) {
            stride = (work->unk_F4 >> 4) * 0x180;
        } else {
            stride = column_bytes;
        }
        field_count = 1;
    } else {
        stride = (work->unk_F4 >> 4) * 0xC0;
        column_bytes = (picture->mb_height >> 1) * 0x180;
        column_qwords = column_bytes >> 4;
        field_count = 2;
    }
    for (field = 0; field < field_count; field++) {
        dst = field_dst;
        for (column = 0; column < picture->mb_width; column++) {
            interrupts_were_on = DIntr();
            *(volatile u32 *)0x1000D480 = 0;
            *(volatile u32 *)0x1000D410 = src;
            *(volatile u32 *)0x1000D420 = column_qwords;
            /* DMA the column into the scratchpad, then back out to its place in the output. */
            *(volatile u32 *)0x1000D400 = 0x101;
            if (interrupts_were_on) {
                EIntr();
            }
            next_src = src + column_bytes;
            next_dst = dst + stride;
            while (*(volatile u32 *)0x1000D400 & 0x100) {
            }
            interrupts_were_on = DIntr();
            *(volatile u32 *)0x1000D080 = 0;
            *(volatile u32 *)0x1000D010 = dst;
            *(volatile u32 *)0x1000D020 = column_qwords;
            *(volatile u32 *)0x1000D000 = 0x100;
            if (interrupts_were_on) {
                EIntr();
            }
            while (*(volatile u32 *)0x1000D000 & 0x100) {
            }
            while (*(volatile u32 *)0x1000D020) {
            }
            dst = next_dst;
            src = next_src;
        }
        field_dst += work->unk_F8 * 0xC0;
    }
}
/* localdecomp:end func_001360D0 */
