#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_start_reference_fetch.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void mpeg_start_reference_fetch();
/* --- end of declarations from other files --- */

/* declarations of 1301D8.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    u8 pad0[0x184];
    int f184;
    int f188;
} S_130210;
typedef struct {
    int f0;
    u8 pad4[0x10 - 4];
    int f10;
} Pic_130AA0;
typedef struct {
    int f0;
    int pad4;
    int f8;
    int fC;
    int f10;
    u8 pad14[0x140 - 0x14];
} Blk_130AA0;
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x184 - 0x140];
    int f184;
    u8 pad188[0x1D0 - 0x188];
    Pic_130AA0 *f1D0;
    u8 pad1D4[0x1E0 - 0x1D4];
    Pic_130AA0 *f1E0;
    u8 pad1E4[0x1F0 - 0x1E4];
    Pic_130AA0 *f1F0;
    u8 pad1F4[0x6C8 - 0x1F4];
    Blk_130AA0 blk[1];
    u8 pad808[0x820 - 0x808];
    int f820;
} S_130AA0;
extern char mpeg_invalid_motion_type_message[];
void mpeg_error_format(void *s, char *fmt, int x);
void _getAllRefs(S_130AA0 *s, int x, int y, int flags, int mode, int *mv, int *fs, int *dmvec);
typedef struct {
    s32 x00;                        
    s32 x04;                        
    u8 pad08[0x28 - 0x08];
    void (*cbA[4])(void *);         
    void (*cbB[4])(void *);         
    u8 a[4][0x1C];                  
    u8 b[4][0x1C];                  
    s32 x128;                       
    s32 x12C;                       
    s32 x130;                       
    s32 x134;                       
    s32 x138;                       
    s32 x13C;                       
} MpegMacroblock;
typedef struct {
    u8 pad0[0x5A0];
    MpegMacroblock e[2];                  
    u8 pad820[0x830 - 0x820];
    s32 x830;                       
} S_131178;
extern s32 _Error();
extern char mpeg_intra_skipped_mb_message[];
extern void mpeg_add_prediction_idct();
typedef struct {
    u8 pad0[0x13C];
    int f13C;
    int f140;
    u8 pad144[0x184 - 0x144];
    int f184;
    u8 pad188[0x820 - 0x188];
    int f820;
    int f824;
    u8 pad828[0x848 - 0x828];
    int f848;
    int f84C;
    u8 pad850[0x868 - 0x850];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int f878;
} S_131398;
extern char mpeg_skip_picture_message[];
int mpeg_decode_slice_boot(void *s, int n);
void mpeg_ipu_sync_00131398(void *s);
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);
void mpeg_recover_from_bdec_error(void *s);
void _doMC_00131398(void *s, int first);
extern s32 _Error();
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;           
    u8 pad130[0x6DC - 0x130];
    s32 x6DC;           
    u8 pad6E0[0x820 - 0x6E0];
    s32 x820;           
    u8 pad824[0x848 - 0x824];
    s32 x848;           
    s32 x84C;           
    u8 pad850[0x868 - 0x850];
    s32 x868;           
    u8 pad86C[0x878 - 0x86C];
    s32 x878;           
} S_1315D8;
extern s32 mpeg_read_slice_header();
extern void mpeg_ipu_sync();
extern void mpeg_dispatch_nodata_callback_001315D8();
extern void mpeg_abort_ipu_dma();
extern void mpeg_recover_from_bdec_error();
extern s32 mpeg_peek_bits_boot();
extern s32 mpeg_read_mb_address_increment();
extern s32 func_00131ED0();
extern s32 _skipMB0();
extern s32 _motionComp0();
extern void _doMC();
extern s32 _Error();
extern char mpeg_too_many_macroblocks_message[];
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;
    u8 pad1[0x828 - 0x130];
    s32 x828;
    u32 x82C;
    u8 pad2[0x848 - 0x830];
    s32 x848;
    s32 x84C;
} S_131908;
extern void mpeg_ipu_sync_00131908(S_131908 *);
extern u64 mpeg_ipu_wait_result_00131908(S_131908 *);
extern s32 mpeg_get_bits_00131908(S_131908 *, s32);
#define IPU_CMD_131908 ((volatile u32 *)0x10002000)
#define IPU_BP_131908  ((volatile u32 *)0x10002020)
#define IPU_TOP_131908 ((volatile s64 *)0x10002030)
typedef struct {
    s32 x;
    s32 y;
} MpegMotionVector;
extern s32 mpeg_get_bits_00131D30();
extern void mpeg_decode_motion_vector_boot();
typedef struct {
    s32 f0;
    u8 pad4[0x138 - 4];
    s32 f138;
    u8 pad13C[0x140 - 0x13C];
} Blk_131ED0;
typedef struct {
    u8 pad0[0x12C];
    s32 f12C;
    u8 pad130[0x160 - 0x130];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 f184;
    s32 f188;
    s32 f18C;
    s32 f190;
    u8 pad194[0x1C0 - 0x194];
    s32 f1C0;
    s32 f1C4;
    u8 pad1C8[0x5A4 - 0x1C8];
    Blk_131ED0 blk[1];
    u8 pad6E4[0x820 - 0x6E4];
    s32 f820;
    s32 f824;
    s32 f828;
    s32 f82C;
    u8 pad830[0x848 - 0x830];
    s32 f848;
    s32 f84C;
    u8 pad850[0x858 - 0x850];
    s32 f858;
} MpegDecoder;
extern void mpeg_ipu_sync();
extern long mpeg_ipu_wait_result();
extern s32 _Error();
extern s32 mpeg_get_bits_00131ED0();
extern void motion_vectors();
extern void mpeg_decode_motion_vector_boot();
extern void mpeg_flush_bits();
extern void mpeg_start_ipu_output_dma();
extern char mpeg_invalid_mb_type_message[];
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;           
    u8 pad130[0x828 - 0x130];
    s32 x828;           
    s32 x82C;           
    u8 pad830[0x848 - 0x830];
    s32 x848;           
    s32 x84C;           
    u8 pad850[0x858 - 0x850];
    s32 x858;           
} S_132428;
extern void mpeg_ipu_sync_00132428(S_132428 *);
extern long mpeg_ipu_wait_result_00132428(S_132428 *);
extern s32 mpeg_peek_bits_boot(S_132428 *, s32);
extern void mpeg_flush_bits(S_132428 *, s32);
extern void mpeg_error_format_00132428(S_132428 *, char *, s32);
extern char mpeg_invalid_mb_increment_message[];
typedef struct {
    u8 pad0[0x82C];
    int f82C;
    u8 pad830[0x868 - 0x830];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int f878;
} S_1325A0;
int mpeg_dispatch_nodata_callback(int x);
void mpeg_abort_ipu_dma(void);
typedef struct {
    u8 pad0[0x82C];
    s32 f82C;
    u8 pad830[0x868 - 0x830];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} S_132708;
extern s32 mpeg_dispatch_nodata_callback_00132708(s32);
extern void mpeg_abort_ipu_dma(void);
extern void mpeg_ipu_sync();
extern long mpeg_ipu_wait_result();
extern void mpeg_ipu_sync();
typedef struct {
    u8 pad[0x1C];
    s32 x1C;
    u8 pad20[0x120];
} Pic_132AD8;
typedef struct {
    u8 pad[0x160];
    s32 x160;
    u8 pad164[0x20];
    s32 x184;
    u8 pad188[0x38];
    s32 x1C0;
    u8 pad1C4[0x4FC];
    Pic_132AD8 pics[1];
} Dec_132AD8;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[8];
    s32 x10;
    s32 x14;
} Rect_132AD8;
extern char mpeg_skipped_i_picture_message[];
extern s32 _Error();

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
    return ((u64)address << 32) | ((u64)id << 28) | (u64)qwc;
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
