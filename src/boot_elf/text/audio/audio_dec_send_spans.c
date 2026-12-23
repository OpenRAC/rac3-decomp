#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/audio/audio_dec_send_spans.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B08E8 */
extern s32 iop_dma_send();
/* Copies two source spans into two IOP destination spans, splitting where the first of either
   ends and dropping the excess if the sources are larger than the destinations. Returns the
   number of bytes copied. */
s32 audio_copy_spans(void *dec, s32 dst0, s32 dst0_len, s32 dst1, s32 dst1_len, s32 src0, s32 src0_len, s32 src1, s32 src1_len) {
    s32 excess;
    s32 tail_len;
    if (dst0_len + dst1_len < src0_len + src1_len) {
        excess = src0_len + src1_len - (dst0_len + dst1_len);
        if (src1_len <= excess) {
            src0_len -= excess - src1_len;
            src1_len = 0;
        } else {
            src1_len -= excess;
        }
    }
    if (dst0_len <= src0_len) {
        iop_dma_send(dec, dst0, src0, dst0_len);
        iop_dma_send(dec, dst1, src0 + dst0_len, src0_len - dst0_len);
        iop_dma_send(dec, dst1 + src0_len - dst0_len, src1, src1_len);
    } else if ((tail_len = dst0_len - src0_len) <= src1_len) {
        iop_dma_send(dec, dst0, src0, src0_len);
        iop_dma_send(dec, dst0 + src0_len, src1, tail_len);
        iop_dma_send(dec, dst1, src1 + dst0_len - src0_len, src1_len - tail_len);
    } else {
        iop_dma_send(dec, dst0, src0, src0_len);
        iop_dma_send(dec, dst0 + src0_len, src1, src1_len);
    }
    return src0_len + src1_len;
}
/* localdecomp:end func_003B08E8 */
