#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/skip_mb0.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 _skipMB0();
/* --- end of declarations from other files --- */

void mpeg_error_format(void *s, char *fmt, int x);
void _getAllRefs(SkipMb0View *s, int x, int y, int flags, int mode, int *mv, int *fs, int *dmvec);
void mpeg_start_reference_fetch();
extern s32 _Error();
int mpeg_decode_slice_boot(void *s, int n);
void mpeg_ipu_sync(void *s);
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);
void mpeg_recover_from_bdec_error(void *s);
void _doMC(void *s, int first);
extern void mpeg_abort_ipu_dma();
extern void mpeg_recover_from_bdec_error();
#define IPU_CMD_131908 ((volatile u32 *)0x10002000)
#define IPU_BP_131908  ((volatile u32 *)0x10002020)
#define IPU_TOP_131908 ((volatile s64 *)0x10002030)
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);
extern void mpeg_abort_ipu_dma(void);

/* localdecomp:start func_00132AD8 */
typedef struct {
    u8 pad[0x1C];
    s32 no_residual;
    u8 pad20[0x120];
} Pic_132AD8;

typedef struct {
    u8 pad[0x160];
    s32 picture_coding_type;
    u8 pad164[0x20];
    s32 picture_structure;
    u8 pad188[0x38];
    s32 reset_dc;
    u8 pad1C4[0x4FC];
    Pic_132AD8 pics[1];
} Dec;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 pad8[8];
    s32 unk_10;
    s32 unk_14;
} Rect;

extern char mpeg_skipped_i_picture_message[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x820];
    /* 0x820 */ s32 unk_820;
} SkipMb0Dec;


/* Sets up a skipped macroblock: no residual, zero forward vectors in P pictures, and frame or
   same-parity field prediction. Returns 0 with an error report if this is an I picture,
   otherwise 1. */
s32 _skipMB0(Dec *dec, Rect *pmv, s32 *motion_type, s32 *field_select, s32 *mb_type) {
    s32 result;
    s32 bottom_field;

    result = 1;
    dec->pics[((SkipMb0Dec *)dec)->unk_820].no_residual = 1;
    dec->reset_dc = 1;
    if (dec->picture_coding_type == 2) {
        pmv->unk_14 = 0;
        pmv->unk_10 = 0;
        pmv->unk_04 = 0;
        pmv->unk_00 = 0;
    }
    if (dec->picture_structure == 3) {
        *motion_type = 2;
    } else {
        *motion_type = 1;
        bottom_field = dec->picture_structure == 2;
        field_select[1] = bottom_field;
        field_select[0] = bottom_field;
    }
    if (dec->picture_coding_type == 1) {
        _Error(dec, mpeg_skipped_i_picture_message);
        result = 0;
    }
    *mb_type &= ~1;
    return result;
}
/* localdecomp:end func_00132AD8 */
