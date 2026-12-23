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

/* localdecomp:start func_00130AA0 */
typedef struct {
    int data;
    u8 pad4[0x10 - 4];
    int mb_height;
} Pic_130AA0;
typedef struct {
    int dst;
    int pad4;
    int intra;
    int coded;
    int needs_mc;
    u8 pad14[0x140 - 0x14];
} Blk_130AA0;
typedef struct {
    u8 pad0[0x12C];
    int error;
    u8 pad130[0x13C - 0x130];
    int mb_width;
    u8 pad140[0x184 - 0x140];
    int picture_structure;
    u8 pad188[0x1D0 - 0x188];
    Pic_130AA0 *current_frame;
    u8 pad1D4[0x1E0 - 0x1D4];
    Pic_130AA0 *current_top;
    u8 pad1E4[0x1F0 - 0x1E4];
    Pic_130AA0 *current_bottom;
    u8 pad1F4[0x6C8 - 0x1F4];
    Blk_130AA0 blk[1];
    u8 pad808[0x820 - 0x808];
    int cur_buffer;
} S_130AA0;
extern char mpeg_invalid_motion_type_message[];
void mpeg_error_format(void *s, char *fmt, int x);
void _getAllRefs(S_130AA0 *s, int x, int y, int flags, int mode, int *mv, int *fs, int *dmvec);
void mpeg_start_reference_fetch();

/* Prepares reconstruction of one macroblock: records where it goes in the current picture and,
   unless it is intra, queues its predictions and starts fetching the reference data. Returns 0
   on an invalid motion type, otherwise 1. */
int _motionComp0(S_130AA0 *dec, int mb_address, int mba_increment, int mb_type, int motion_type, int *pmv, int *field_select, int *dmvector)
{
    int intra;
    int mb_x;
    int mb_y;
    Pic_130AA0 *picture;
    int pixel_x;
    int pixel_y;

    intra = mb_type & 1;
    mb_y = mb_address / dec->mb_width;
    mb_x = mb_address % dec->mb_width;
    pixel_x = mb_x << 4;
    pixel_y = mb_y << 4;
    if (intra) {
        /* Waits for the to-scratchpad DMA channel to finish. */
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        dec->blk[dec->cur_buffer].needs_mc = 0;
    } else {
        if ((u32)(motion_type - 1) >= 3) {
            mpeg_error_format(dec, mpeg_invalid_motion_type_message, motion_type);
            dec->error = 1;
            return 0;
        }
        _getAllRefs(dec, pixel_x, pixel_y, mb_type, motion_type, pmv, field_select, dmvector);
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        mpeg_start_reference_fetch(dec);
        dec->blk[dec->cur_buffer].needs_mc = 1;
    }
    if (mba_increment == 1 && (mb_type & 2)) {
        dec->blk[dec->cur_buffer].coded = mba_increment;
    } else {
        dec->blk[dec->cur_buffer].coded = 0;
    }
    dec->blk[dec->cur_buffer].intra = intra;
    if (dec->picture_structure == 3) {
        dec->blk[dec->cur_buffer].dst = dec->current_frame->data + (mb_x * dec->current_frame->mb_height + mb_y) * 0x180;
    } else {
        if (dec->picture_structure == 2) {
            picture = dec->current_bottom;
        } else {
            picture = dec->current_top;
        }
        dec->blk[dec->cur_buffer].dst = picture->data + (mb_x * picture->mb_height + mb_y) * 0x180;
    }
    return 1;
}
/* localdecomp:end func_00130AA0 */
