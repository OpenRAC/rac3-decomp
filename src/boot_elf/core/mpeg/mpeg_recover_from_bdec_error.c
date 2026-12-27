#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_recover_from_bdec_error.h"
#include "structs/globals_movie.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 _Error();
void mpeg_recover_from_bdec_error(void *s);
extern void mpeg_recover_from_bdec_error();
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
typedef struct {
    s32 type;
    s32 pad4;
    long unk_08;
    long unk_10;
} MpegRecoverFromBdecErrorMpegCallbackEvent;
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);
typedef struct {
    /* 0x000 */ u8 pad[0x184];
    /* 0x184 */ s32 unk_184;
} T_135E40;
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ T_135E40 *unk_40;
} S_135E40;
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ s32 unk_28;
} C_135E88;
int DIntr(void);
int EIntr(void);
typedef struct {
    long a;
    long b;
    long c;
} TS_136620;
typedef struct {
    u8 pad0[0x10];
    TS_136620 ts[2];
} Out;
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);
typedef struct {
    u64 buf;
    u64 pos;
    u32 unk_10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} BS_137450;
extern s32 EIntr(void);

/* localdecomp:start func_0013A030 */
extern char mpeg_bdec_error_message[];
typedef struct {
    /* 0x000 */ u8 pad[0x868];
    /* 0x868 */ void *mpeg;
} S_0013A030;


/* Recovers from a video bitstream (BDEC) decoding error: reports it, runs the decoder's
   callbacks of type 2 and then 3, resets the IPU between them, and stops both IPU DMA channels. */
void mpeg_recover_from_bdec_error(void *decoder) {
    S_0013A030 *state = decoder;
    MpegRecoverFromBdecErrorMpegCallbackEvent event;
    s32 interrupts_were_enabled;

    ((void (*)(void *, char *))_Error)(state, mpeg_bdec_error_message);
    event.type = 2;
    mpeg_dispatch_callback_boot((s32)state->mpeg, (s32 *)&event);
    *(volatile s32 *)0x10002010 = 0x40000000;   /* IPU_CTRL */
    event.type = 3;
    mpeg_dispatch_callback_boot((s32)state->mpeg, (s32 *)&event);
    interrupts_were_enabled = DIntr();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;   /* D_ENABLEW = D_ENABLER | ... */
    *(volatile s32 *)0x1000B000 = 0;            /* D3_CHCR */
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_enabled != 0) {
        EIntr();
    }
    *(volatile s32 *)0x1000B020 = 0;            /* D4_CHCR */
}
/* localdecomp:end func_0013A030 */

/* localdecomp:start func_0013A0F8 */
typedef struct {
    /* 0x000 */ u8 pad[0xC];
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ u8 pad2[0x858];
    /* 0x868 */ s32 mpeg;
} S_13A0F8;
extern s32 mpeg_print_error_boot(s32);
/* Reports an MPEG error. When the decoder has a callback object and its field at 0xC is set,
   passes the message to the type 0 (error) callback and returns its result; otherwise prints it. */
s32 _Error(S_13A0F8 *decoder, s32 message) {
    s32 mpeg = decoder->mpeg;
    if (mpeg != 0 && decoder != 0 && decoder->unk_0C != 0) {
        s32 event[2];
        event[1] = message;
        event[0] = 0;
        return mpeg_dispatch_callback_boot(mpeg, event);
    }
    return mpeg_print_error_boot(message);
}
/* localdecomp:end func_0013A0F8 */
