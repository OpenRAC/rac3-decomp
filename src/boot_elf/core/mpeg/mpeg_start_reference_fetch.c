#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_start_reference_fetch.h"
#include "cpu.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void mpeg_start_reference_fetch();
/* --- end of declarations from other files --- */

typedef struct {
    int unk_00;
    u8 pad4[0x10 - 4];
    int unk_10;
} Pic_130AA0;
typedef struct {
    int unk_00;
    int pad4;
    int unk_08;
    int unk_0C;
    int unk_10;
    u8 pad14[0x140 - 0x14];
} Blk_130AA0;
void mpeg_error_format(void *s, char *fmt, int x);
void _getAllRefs(SkipMb0View *s, int x, int y, int flags, int mode, int *mv, int *fs, int *dmvec);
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

/* localdecomp:start func_00132D48 */
typedef struct {
    int ref_buffer;
    int pad4;
    int ref_mb0[4];
    int ref_mb1[4];
    u8 pad28[0x12C - 0x28];
    int job_count;
    u8 pad130[0x140 - 0x130];
} Blk_132D48;
typedef struct {
    u8 pad0[0x5A0];
    Blk_132D48 blk[2];
    int cur_buffer;
    u8 pad824[0x87C - 0x824];
    int buffer_type;
} S_132D48;
extern u64 mpeg_ref_dma_chain[];
int DIntr(void);
void EIntr(void);

/* Builds a DMA chain tag from an address, a tag id and a quadword count. */
static inline u64 tag_132D48(u32 address, int id, int qwc)
{
    return ((u64)address << 32) | (id << 28) | qwc;
}

/* Builds a DMA chain that copies each queued pair of reference macroblocks into the scratchpad
   buffer and starts it on the to-scratchpad channel. Does nothing unless the work buffers are in
   scratchpad. */
void mpeg_start_reference_fetch(S_132D48 *dec)
{
    u64 *tag;
    int i;
    int job_count;
    int cur;
    int interrupts_were_on;
    int id;

    if (dec->buffer_type == 0) {
        cur = dec->cur_buffer;
        job_count = dec->blk[cur].job_count;
        tag = (u64 *)(((u32)mpeg_ref_dma_chain & 0x0FFFFFFF) | 0x20000000);
        for (i = 0; i < job_count; i++) {
            tag[0] = tag_132D48(dec->blk[cur].ref_mb0[i] & 0x0FFFFFFF, 3, 0x30);
            tag[2] = tag_132D48(dec->blk[cur].ref_mb1[i] & 0x0FFFFFFF, i == job_count - 1 ? 0 : 3, 0x30);
            tag += 4;
        }
        interrupts_were_on = DIntr();
        CpuSync();
        *(volatile u32 *)0x1000D480 = dec->blk[dec->cur_buffer].ref_buffer;
        *(volatile u32 *)0x1000D430 = (u32)mpeg_ref_dma_chain;
        *(volatile u32 *)0x1000D420 = 0;
        *(volatile u32 *)0x1000D400 = 0x105;
        if (interrupts_were_on) {
            EIntr();
        }
    }
}
/* localdecomp:end func_00132D48 */
