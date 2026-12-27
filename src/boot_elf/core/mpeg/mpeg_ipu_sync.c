#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_ipu_sync.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

void mpeg_error_format(void *s, char *fmt, int x);
void _getAllRefs(SkipMb0View *s, int x, int y, int flags, int mode, int *mv, int *fs, int *dmvec);
void mpeg_start_reference_fetch();
int mpeg_decode_slice_boot(void *s, int n);
void mpeg_ipu_sync_00131398(void *s);
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);
void mpeg_recover_from_bdec_error(void *s);
void _doMC(void *s, int first);
extern void mpeg_ipu_sync();
extern void mpeg_abort_ipu_dma();
extern void mpeg_recover_from_bdec_error();
#define IPU_CMD_131908 ((volatile u32 *)0x10002000)
#define IPU_BP_131908  ((volatile u32 *)0x10002020)
#define IPU_TOP_131908 ((volatile s64 *)0x10002030)
extern void mpeg_flush_bits();
extern void mpeg_flush_bits(MpegStartReferenceFetchView *, s32);
typedef struct {
    u8 pad0[0x82C];
    int unk_82C;
    u8 pad830[0x868 - 0x830];
    int unk_868;
    u8 pad86C[0x878 - 0x86C];
    int unk_878;
} S_1325A0;
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);
extern void mpeg_abort_ipu_dma(void);

/* localdecomp:start func_00132A98 */
/* Waits for the IPU only if it is busy and has not flagged an error code. */
void mpeg_ipu_sync(S_1325A0 *dec) {
    if ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        mpeg_ipu_wait_idle(dec);
    }
}
/* localdecomp:end func_00132A98 */

/* localdecomp:start func_00132AD0 */
/* Skips b bits of the video stream. */
void mpeg_flush_bits(MpegStartReferenceFetchView *dec, s32 bit_count) {
    mpeg_skip_bits_boot(dec, bit_count);
}
/* localdecomp:end func_00132AD0 */
