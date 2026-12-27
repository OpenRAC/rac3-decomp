#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/mpeg_is_end.h"
#include "structs/boot_elf_records.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
int mpeg_dispatch_nodata_callback(int x);
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
int mpeg_get_bits_001345A8(void *s, int n);
extern s32 mpeg_dispatch_callback_boot(s32, s32 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} MpegIsEndWork;


/* localdecomp:start func_00135CE0 */
/* Returns the first word of the decoder's work area, which the decode loop sets to 1 when the
   sequence has ended. */
s32 mpeg_is_end(struct VideoDecMpeg *mpeg) {
    return *(s32 *)(mpeg->work);
}
/* localdecomp:end func_00135CE0 */

/* localdecomp:start func_00135CF0 */
/* Returns 1 when the work area's count of decoded pictures is zero, that is, no reference
   picture is held yet. */
s32 mpeg_is_ref_buffer_empty(struct VideoDecMpeg *mpeg) {
    MpegIsEndWork *work = mpeg->work;
    return work->unk_04 == 0;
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
    s32 (*callback)();
    s32 arg;
    void *gp;
} E_135D50;
typedef struct {
    u8 pad[0xC];
    E_135D50 e[1];
} T_135D50;
typedef struct {
    u8 pad[0x40];
    T_135D50 *unk_40;
} S_135D50;

/* Calls the callback registered for the event type in the first word of `callback_data`, with
   the $gp it was registered with. Returns the callback's result, or 0 if there is none. */
s32 mpeg_dispatch_callback_boot(s32 mpeg, s32 *callback_data)
{
    S_135D50 *handle = (S_135D50 *)mpeg;
    T_135D50 *work;
    void *saved_gp;
    s32 (*callback)();
    s32 result = 0;

    if (handle != 0) {
        work = handle->unk_40;
        if (work != 0) {
            callback = work->e[*callback_data].callback;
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
} T_135DC8;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} MpegIsEndWorkView;


/* Calls the callback in slot 1 with an event of type 1; the decoder does this when the IPU is
   waiting for more input. Always returns 1. */
int mpeg_dispatch_nodata_callback(int mpeg) {
    s32 callback_data[8];
    callback_data[0] = 1;
    if (mpeg != 0) {
        T_135DC8 *work = ((struct VideoDecMpeg *)mpeg)->work;
        if (work != 0) {
            s32 (*callback)(int, s32 *, s32) = work->fn;
            if (callback != 0) {
                void *saved_gp;
                s32 result;
                void *previous_gp;
                saved_gp = CpuSwapGp((void *)work->gp);
                result = callback(mpeg, callback_data, ((MpegIsEndWorkView *)((u8 *)work + callback_data[0] * 12))->unk_10);
                previous_gp = CpuSwapGp(saved_gp);
            }
        }
    }
    return 1;
}
/* localdecomp:end func_00135DC8 */
