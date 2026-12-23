#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_is_end.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
int mpeg_dispatch_nodata_callback(int x);
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern void EIntr(void);
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    u8 pad1C8[0x878 - 0x1C8];
    int f878;
} MpegSlice;
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot_00133C58(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 _Error();
extern char mpeg_slice_start_code_message[];
extern char mpeg_slice_error_message[];
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x68 - 0x14];
} MpegFrameBuffer;
typedef struct {
    u8 pad0[0x10C];
    u32 f10C;
    u32 f110;
    u32 f114;
    s32 f118[3];
    s32 f124;
    u8 pad128[0x134 - 0x128];
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    u8 pad144[0x14C - 0x144];
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x184 - 0x158];
    s32 f184;
    s32 f188;
    s32 f18C;
    u8 pad190[0x198 - 0x190];
    s32 f198;
    u8 pad19C[0x1F8 - 0x19C];
    MpegFrameBuffer fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 f858;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} MpegSequence;
typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    MpegSequence *q;
} MpegHandle;
extern void arena_rewind();
extern u32 reserve_aligned_buffer_space();
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x1BC - 0x174];
    s32 f1BC;
    u8 pad1C0[0x85C - 0x1C0];
    s32 f85C;
    s32 f860;
    s32 f864;
} MpegPictureHeader;
extern u32 mpeg_get_bits();
extern void mpeg_skip_header_bits_boot();
extern void mpeg_extension_and_user_data();
typedef struct {
    u8 pad0[0x134];
    u32 f134;
    u32 f138;
    u8 pad13C[0x144 - 0x13C];
    int f144;
    int f148;
    int f14C;
    int f150;
    u8 pad154[0x858 - 0x154];
    int f858;
} MpegSequenceExtension;
extern char mpeg_chroma_format_message[];
extern char mpeg_unsupported_profile_message[];
int mpeg_get_bits_001345A8(void *s, int n);
extern s32 _Error();
typedef struct {
    u8 pad0[0x828];
    s32 x828;           
    u32 x82C;           
    u8 pad830[0x850 - 0x830];
    u32 x850;           
    u32 x854;           
} MpegQuantizers;
extern u32 mpeg_get_bits();
extern void mpeg_ipu_wait_if_busy(MpegQuantizers *);
extern s32 _Error();
extern char mpeg_chroma_intra_matrix_message[];
extern char mpeg_chroma_non_intra_matrix_message[];
typedef struct { u8 pad[0x878]; s32 x878; } MpegExtensionState;
typedef struct { void (*f[11])(MpegExtensionState *); } MpegExtensionHandlers;
extern void mpeg_byte_align_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_start_code_boot_001349F8(MpegExtensionState *);
extern void mpeg_skip_header_bits_boot_001349F8(MpegExtensionState *, s32);
extern s32 mpeg_peek_bits_boot_001349F8(MpegExtensionState *, s32);
extern u32 mpeg_get_bits_001349F8(MpegExtensionState *, s32);
extern u8 mpeg_extension_handlers_boot[];
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} MpegHeaderState;
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} MpegCallbackEvent;
extern void mpeg_byte_align_boot_00134C08();
extern void mpeg_skip_header_bits_boot();
extern s32 mpeg_peek_bits_boot_00134C08();
extern u32 mpeg_get_bits();
extern void mpeg_sequence_header();
extern void _groupOfPicturesHeader();
extern void mpeg_picture_header();
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);
extern u32 mpeg_get_bits();
typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} MpegDisplayExtension;
typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 hoff[3];
    s32 voff[3];
} MpegDisplayOffsets;
extern u32 mpeg_get_bits();
typedef struct {
    u8 pad0[0x68];
} Fb_1350A8;
typedef struct {
    Fb_1350A8 *a;
    Fb_1350A8 *b;
    s32 pad;
    Fb_1350A8 *c;
} MpegFrameSet;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x18 - 0x10];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s32 (*f24)();
    u8 pad28[0x30 - 0x28];
    s32 (*f30)();
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x8C - 0x68];
    s32 f8C;
    long f90;
    s32 f98;
    s32 f9C;
    long fA0;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    u8 padB4[0xC0 - 0xB4];
    s32 fC0;
    s32 fC4;
    s32 fC8[14];
    long f100;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118[4];
    u8 pad128[0x1C8 - 0x128];
    MpegFrameSet g[3];
    Fb_1350A8 fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 f85C;
    s32 f860;
    s32 f864;
    void *f868;
} MpegWorkArea;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10 - 0xC];
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    MpegWorkArea *f40;
} MpegCreateHandle;
extern char mpeg_work_area_too_small_message[];
extern char mpeg_bstag_alignment_message[];
extern char mpeg_idct_alignment_message[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 _Error();
extern s32 mpeg_error_format_001350A8(void *, char *, ...);
extern void arena_init();
extern u32 reserve_aligned_buffer_space();
extern void mpeg_assign_work_buffers();
extern s32 mpeg_reset();
extern s32 arena_save_mark();
extern s32 mpeg_stop_ipu_dma();
extern s32 mpeg_restart_ipu_dma();
typedef struct { u8 pad[0xC4]; s32 xC4; u8 pad2[0x24]; s32 xEC; s32 xF0; s32 xF4; s32 xF8; } MpegPictureRequest;
typedef struct { u8 pad[0x40]; MpegPictureRequest *x40; } MpegPictureRequestHandle;
extern void mpeg_decode_until_output(MpegPictureRequestHandle *);
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 pC[0x98 - 0xC];
    s32 x98;
    u8 p9C[0xC0 - 0x9C];
    s32 xC0;
    u8 pC4[0x128 - 0xC4];
    s32 x128;
    u8 p12C[0x858 - 0x12C];
    s32 x858;
    u8 p85C[0x878 - 0x85C];
    s32 x878;
} MpegPlayback;
typedef struct {
    u8 p0[8];
    s32 x8;
    u8 pC[0x40 - 0xC];
    MpegPlayback *x40;
} MpegPlaybackHandle;
extern void mpeg_clear_each(MpegPlayback *);

/* localdecomp:start func_00135CE0 */
/* Returns the first word of the decoder's work area, which the decode loop sets to 1 when the
   sequence has ended. */
s32 mpeg_is_end(u8 *mpeg) {
    return *(s32 *)(*(u8 **)(mpeg + 0x40));
}
/* localdecomp:end func_00135CE0 */

/* localdecomp:start func_00135CF0 */
/* Returns 1 when the work area's count of decoded pictures is zero, that is, no reference
   picture is held yet. */
s32 mpeg_is_ref_buffer_empty(void *mpeg) {
    u8 *work = *(u8 **)((u8 *)mpeg + 0x40);
    return *(s32 *)(work + 4) == 0;
}
/* localdecomp:end func_00135CF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00135D00);

/* localdecomp:start func_00135D08 */
#include "cpu.h"
typedef s32 (*CallbackFn_135D08)();
typedef struct {
    CallbackFn_135D08 fn;
    s32 arg;
    void *gp;
} MpegCallback;
typedef struct {
    u8 pad[0xC];
    MpegCallback callbacks[1];
} MpegCallbackTable;
typedef struct {
    u8 pad[0x40];
    MpegCallbackTable *table;
} MpegCallbackHandle;

/* Installs a callback and its argument in the decoder's callback slot `index`, saving the
   current $gp to run it with. Returns the callback that was there before. */
CallbackFn_135D08 mpeg_add_callback(MpegCallbackHandle *handle, s32 index, CallbackFn_135D08 callback, s32 arg) {
    MpegCallbackTable *table = handle->table;
    CallbackFn_135D08 old = table->callbacks[index].fn;
    table->callbacks[index].fn = callback;
    table->callbacks[index].arg = arg;
    table->callbacks[index].gp = CpuGetGp();
    return old;
}
/* localdecomp:end func_00135D08 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00135D40);

LINKER_REMNANT("asm/boot_elf/remnants", func_00135D48);

/* localdecomp:start func_00135D50 */
#include "cpu.h"
typedef struct {
    s32 (*fn)();
    s32 arg;
    void *gp;
} E_135D50_00135D50;
typedef struct {
    u8 pad[0xC];
    E_135D50_00135D50 e[1];
} T_135D50_00135D50;
typedef struct {
    u8 pad[0x40];
    T_135D50_00135D50 *x40;
} S_135D50_00135D50;

/* Calls the callback registered for the event type in the first word of `callback_data`, with
   the $gp it was registered with. Returns the callback's result, or 0 if there is none. */
s32 mpeg_dispatch_callback_boot(s32 mpeg, s32 *callback_data)
{
    S_135D50_00135D50 *handle = (S_135D50_00135D50 *)mpeg;
    T_135D50_00135D50 *work;
    void *saved_gp;
    s32 (*callback)();
    s32 result = 0;

    if (handle != 0) {
        work = handle->x40;
        if (work != 0) {
            callback = work->e[*callback_data].fn;
            if (callback != 0) {
                saved_gp = CpuSwapGp(work->e[*callback_data].gp);
                result = callback(mpeg, callback_data, work->e[*callback_data].arg);
                CpuSwapGp(saved_gp);
            }
        }
    }
    return result;
}
/* localdecomp:end func_00135D50 */

/* localdecomp:start func_00135DC8 */
#include "cpu.h"
typedef struct {
    u8 pad0[0x18];
    s32 (*fn)(int, s32 *, s32);
    s32 pad1C;
    s32 gp;
} T_135DC8_00135DC8;

/* Calls the callback in slot 1 with an event of type 1; the decoder does this when the IPU is
   waiting for more input. Always returns 1. */
int mpeg_dispatch_nodata_callback(int mpeg) {
    s32 callback_data[8];
    callback_data[0] = 1;
    if (mpeg != 0) {
        T_135DC8_00135DC8 *work = *(T_135DC8_00135DC8 **)(mpeg + 0x40);
        if (work != 0) {
            s32 (*callback)(int, s32 *, s32) = work->fn;
            if (callback != 0) {
                void *saved_gp;
                s32 result;
                void *previous_gp;
                saved_gp = CpuSwapGp((void *)work->gp);
                result = callback(mpeg, callback_data, *(s32 *)((u8 *)work + callback_data[0] * 12 + 0x10));
                previous_gp = CpuSwapGp(saved_gp);
            }
        }
    }
    return 1;
}
/* localdecomp:end func_00135DC8 */
