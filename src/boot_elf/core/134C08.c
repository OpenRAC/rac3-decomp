#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/134c08.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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

/* localdecomp:start func_00134C08 */
typedef struct {
    u8 pad0[0x160];
    s32 picture_coding_type;
    u8 pad164[0x838 - 0x164];
    long pts;
    long dts;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;
} MpegHeaderState;

typedef struct {
    s32 type;
    s32 pad4;
    long pts;
    long dts;
} MpegCallbackEvent;

extern void mpeg_byte_align_boot_00134C08();
extern void mpeg_skip_header_bits_boot();
extern s32 mpeg_peek_bits_boot_00134C08();
extern u32 mpeg_get_bits();
extern void mpeg_sequence_header();
extern void _groupOfPicturesHeader();
extern void mpeg_picture_header();
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);

/* Parses headers up to the next picture and reports its time stamps through a callback. Returns
   the picture coding type, 0 at the end of the sequence or -1 if aborted. */
s32 mpeg_read_headers_until_picture(MpegHeaderState *dec)
{
    MpegCallbackEvent event;

    for (;;) {
        if (dec->aborted != 0) {
            return -1;
        }
        mpeg_byte_align_boot_00134C08(dec);
        while (mpeg_peek_bits_boot_00134C08(dec, 0x18) != 1 && dec->aborted == 0) {
            mpeg_skip_header_bits_boot(dec, 8);
        }
        switch (mpeg_get_bits(dec, 0x20)) {
        case 0x1B3:
            mpeg_sequence_header(dec);
            break;
        case 0x1B7:
            return 0;
        case 0x1B8:
            _groupOfPicturesHeader(dec);
            break;
        case 0x100:
            mpeg_picture_header(dec);
            event.type = 5;
            event.pts = -1;
            event.dts = -1;
            mpeg_dispatch_callback_boot(dec->f868, (s32 *)&event);
            dec->pts = event.pts;
            dec->dts = event.dts;
            return dec->picture_coding_type;
        }
    }
}
/* localdecomp:end func_00134C08 */
