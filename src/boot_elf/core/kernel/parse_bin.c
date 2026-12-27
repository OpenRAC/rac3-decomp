#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/parse_bin.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"
#include "structs/sound_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
int DIntr(void);
int EIntr(void);
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);
extern s32 EIntr(void);
void ipu_init_set_to_dma_chcr(int x);
#define IPU_CMD_13A598 (*(volatile u32 *)0x10002000)
#define IPU_CTRL_13A598 (*(volatile s32 *)0x10002010)
#define IPU_IN_13A598 (*(volatile vu0_q *)0x10007010)

/* localdecomp:start func_0013AFF8 */
__asm__(".extern D_1D4B50, 16");
extern u32 *hud_archive;

typedef struct {
    u8 *dst;
    u32 len;
    u32 pad8;
    void *entry;
} ProgramSectionHeader;

/* Copies the sections of a loaded program image to their destination addresses and returns its
   entry point. The image is a run of 16-byte headers, each followed by its data, and ends where
   the entry point changes. */
void *parse_bin(void)
{
    u8 *src;
    u8 *dst;
    ProgramSectionHeader *record;
    ProgramSectionHeader *cursor;
    void *entry;
    u32 *image;

    entry = 0;
    image = hud_archive;
    cursor = (ProgramSectionHeader *)(*image + (u32)image);
    while (record = cursor, cursor = record + 1, src = (u8 *)cursor, dst = record->dst, entry == 0 ? (entry = record->entry, 1) : entry == record->entry) {
        /* Copy by doublewords when everything is aligned, else by words. */
        if ((record->len & 7) == 0 && ((u32)src & 7) == 0 && ((u32)dst & 7) == 0) {
            unsigned long *src64 = (unsigned long *)cursor;
            unsigned long *dst64 = (unsigned long *)dst;
            unsigned long *end64 = (unsigned long *)(dst + record->len);
            while (dst64 != end64) {
                *dst64++ = *src64++;
            }
        } else {
            u8 *end32 = dst + record->len;
            while (dst != end32) {
                *(u32 *)dst = *(u32 *)src;
                dst += 4;
                src += 4;
            }
        }
        cursor = (ProgramSectionHeader *)((u8 *)cursor + record->len);
    }
    return entry;
}
/* localdecomp:end func_0013AFF8 */

/* localdecomp:start func_0013B0C8 */
typedef struct {
    unsigned long a : 1;
    unsigned long b : 1;
    unsigned long c : 1;
    unsigned long d : 11;
    unsigned long e : 11;
    unsigned long language : 3;
    u16 g;
    u16 h;
    u8 pad8[8];
} BootOptionBits;
extern struct DisplayIs50hz display_is_50hz_0013B0C8;
__asm__(".extern D_001D5520, 16");
__asm__(".extern D_1D4D08, 16");
__asm__(".extern D_1D4D0C, 16");
extern u32 video_wide_buffer;
extern u16 gfx_display_dx;
extern u16 gfx_display_dy;
extern char boot_hex_byte_format[];
extern s32 libc_sprintf();
extern s32 libc_strcpy();

/* Writes the current boot settings, including the language, to dst as 16 hex digits: the text
   that follows "BOPT=" on a command line. */
void encode_boot_options(char *dst)
{
    BootOptionBits packed;
    u8 *bytes = (u8 *)&packed;
    char hex[16];
    u32 i;

    packed.b = video_wide_buffer;
    packed.a = display_is_50hz_0013B0C8.unk_AD;
    packed.c = *(u32 *)&display_is_50hz_0013B0C8.unk_08;
    packed.d = *(u32 *)&display_is_50hz_0013B0C8.unk_0C;
    packed.e = *(u32 *)&display_is_50hz_0013B0C8.unk_10;
    packed.language = display_is_50hz_0013B0C8.language;
    packed.g = gfx_display_dx;
    packed.h = gfx_display_dy;
    for (i = 0; i < 8; i++) {
        libc_sprintf(hex, boot_hex_byte_format, bytes[i]);
        libc_strcpy(dst, hex);
        dst += 2;
    }
}
/* localdecomp:end func_0013B0C8 */

/* localdecomp:start func_0013B208 */
__asm__(".extern D_001D5520_0013B208, 16");
__asm__(".extern D_1D4D08_0013B208, 16");
__asm__(".extern D_1D4D0C_0013B208, 16");
typedef union {
    u8 b[8];
    unsigned long q;
    struct { u32 a : 1; } f;
    u16 h[4];
} Cfg;
extern struct DisplayIs50hz display_is_50hz;
extern s32 video_wide_buffer_0013B208;
extern s32 gfx_display_dx_0013B208;
extern s32 gfx_display_dy_0013B208;
/* Parses a string of hex digit pairs (the value of the "BOPT=" argument) into 8 bytes and
   restores the boot settings packed in them, including the language. */
void parse_boot_options(char *text) {
    Cfg packed;
    u8 *cursor = text;
    u8 *out = packed.b;
    s32 hi, lo;
    s32 bits_from_1, bits_from_25, bits_from_2, bits_from_3, bits_from_14;
    while (*cursor != 0) {
        hi = -1;
        lo = -1;
        if (*cursor >= '0' && *cursor <= '9') {
            hi = *cursor - '0';
        } else if (*cursor >= 'A' && *cursor <= 'F') {
            hi = *cursor - 'A' + 10;
        }
        if (cursor[1] >= '0' && cursor[1] <= '9') {
            lo = cursor[1] - '0';
        } else if (cursor[1] >= 'A' && cursor[1] <= 'F') {
            lo = cursor[1] - 'A' + 10;
        }
        cursor += 2;
        *out++ = (hi << 4) + lo;
    }
    bits_from_1 = (s32)(packed.q >> 1);
    bits_from_2 = (s32)(packed.q >> 2);
    bits_from_3 = (s32)(packed.q >> 3);
    bits_from_14 = (s32)(packed.q >> 14);
    bits_from_25 = (s32)(packed.q >> 25);
    video_wide_buffer_0013B208 = bits_from_1 & 1;
    display_is_50hz.unk_AD = packed.f.a;
    display_is_50hz.unk_08 = bits_from_2 & 1;
    display_is_50hz.unk_0C = bits_from_3 & 0x7FF;
    display_is_50hz.unk_10 = bits_from_14 & 0x7FF;
    display_is_50hz.language = bits_from_25 & 7;
    gfx_display_dx_0013B208 = packed.h[2];
    gfx_display_dy_0013B208 = packed.h[3];
}
/* localdecomp:end func_0013B208 */

extern u8 boot_recognised_argument_count;
extern char boot_bopt_argument_prefix[];
extern char boot_gooey_argument[];
extern void main(void);
extern s32 libc_strncmp(char *, char *, s32);
extern s32 libc_strcmp(char *, char *);
extern void parse_boot_options(char *);
extern void *parse_bin(void);
extern void flush_cache_syscall(s32);
/* localdecomp:start func_0013B330 */
__asm__(".extern D_001D551D_0013B330, 16");
extern u8 boot_recognised_argument_count_0013B330;

/* The boot program's main loop: reads the BOPT= and gooey arguments, then repeatedly runs a
   program, installs the next one from the loaded image and calls its entry point. The first one
   run is `frontend_run_boot`. Never returns. */
void boot_main(s32 argc, char **argv) {
    extern void frontend_run_boot(void);
    void (*entry)(void);

    main();
    boot_recognised_argument_count = 0;
    if (argc > 0) {
        do {
            if (libc_strncmp(*argv, boot_bopt_argument_prefix, 5) == 0) {
                parse_boot_options(*argv + 5);
                boot_recognised_argument_count_0013B330 = boot_recognised_argument_count + 1;
            } else if (libc_strcmp(*argv, boot_gooey_argument) == 0) {
                boot_recognised_argument_count_0013B330 = boot_recognised_argument_count + 1;
            }
            argv++;
        } while (--argc != 0);
    }
    entry = frontend_run_boot;
    for (;;) {
        entry();
        entry = (void (*)(void))parse_bin();
        /* Probably flushes the data cache and then the instruction cache before running the new
           code. */
        flush_cache_syscall(0);
        flush_cache_syscall(2);
    }
}
/* localdecomp:end func_0013B330 */

extern s32 snd_quiet_errors;
extern s32 *snd_command_buffers[2];
extern s32 snd_command_buffer_free[2];
extern struct SndCommandCallbacks *snd_command_callbacks[2];
extern u8 *snd_batch_reply_buffers[2];
extern s32 snd_load_pending;
extern s32 snd_load_callback;
extern u8 snd_command_buffer_0[];
extern u8 snd_command_buffer_1[];
extern u8 snd_command_callback_table_0[];
extern u8 snd_command_callback_table_1[];
extern u8 snd_batch_reply_buffer_0[];
extern u8 snd_batch_reply_buffer_1[];
extern char snd_bind_rpc_fail_format[];
extern char snd_source_file_name[];
extern void sif_init_rpc(s32);
extern s32 sif_bind_rpc(void *, s32, s32);
extern void libc_printf();
extern s32 snd_send_command_sync(s32, s32, void *);
/* localdecomp:start func_0013B3F8 */
/*
 * Retail (Ps2EeAs) reaches the second slot of each pointer pair, `snd_load_callback_arg`,
 * D_1D4A00, the two RPC client records (0x28 bytes, bound flag) and the two status words
 * with lui while gcc schedules them as small data: per-function aliases with a size hint over 8
 * keep this file's assembler from making them $gp-relative (the method of
 * `snd_ServiceRpcCompletion` in 13B808.c and `cd_start_read` in 13CC10.c).
 */
__asm__(".extern D_001D4DC0_0013B3F8, 16");
__asm__(".extern D_001D4DC8_0013B3F8, 16");
__asm__(".extern D_001D4DD0_0013B3F8, 16");
__asm__(".extern D_001D4DD8_0013B3F8, 16");
__asm__(".extern D_001D4DF8_0013B3F8, 16");
__asm__(".extern D_1D4A00_0013B3F8, 16");
__asm__(".extern D_1D4900_0013B3F8, 40");
__asm__(".extern D_1D49C0_0013B3F8, 40");
extern s32 *snd_command_buffers_0013B3F8[2];
extern s32 snd_command_buffer_free_0013B3F8[2];
extern struct SndCommandCallbacks *snd_command_callbacks_0013B3F8[2];
extern u8 *snd_batch_reply_buffers_0013B3F8[2];
extern long snd_load_callback_arg;
extern s32 snd_load_reply;
extern SndRpcClientView snd_command_rpc_client;
extern SndRpcClientView snd_loader_rpc_client;
/* sound-server status words, written by the IOP transfer (as `cd_start_read`) */
extern volatile s32 snd_disc_status;
extern volatile s32 snd_disc_error_code;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} ParseBinSndLoaderRpcClient;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} ParseBinSndCommandRpcClient;


__asm__(".extern D_1D4980_0013B3F8, 16");
__asm__(".extern D_001D4990_0013B3F8, 16");
/* Starts the 989snd sound system: sets up the command and reply buffers, waits until both RPC
   clients are bound to the sound server, then sends it the start command with the address of the
   status word and the flags. Hangs if a bind fails. */
void snd_start_sound_system(s32 flags) {
    s32 i;
    s32 server;
    s32 args[2];

    snd_command_buffers[0] = (s32 *)snd_command_buffer_0;
    snd_command_buffers_0013B3F8[1] = (s32 *)snd_command_buffer_1;
    snd_batch_reply_buffers[0] = snd_batch_reply_buffer_0;
    snd_batch_reply_buffers_0013B3F8[1] = snd_batch_reply_buffer_1;
    snd_command_callbacks[0] = (struct SndCommandCallbacks *)snd_command_callback_table_0;
    snd_command_callbacks_0013B3F8[1] = (struct SndCommandCallbacks *)snd_command_callback_table_1;
    if (flags & 2) snd_quiet_errors = 1;
    else snd_quiet_errors = 0;
    sif_init_rpc(0);
    do {
        if (sif_bind_rpc(&snd_command_rpc_client, 0x123456, 0) < 0) {
            libc_printf(snd_bind_rpc_fail_format, snd_source_file_name, 0xB5);
            for (;;) ;
        }
        server = *(s32 *)&((ParseBinSndCommandRpcClient *)(&snd_command_rpc_client))->unk_24;
        do { for (i = 9999; i != -1; i--) ; } while (0);
    } while (server == 0);
    snd_load_pending = 0;
    snd_load_callback = 0;
    snd_load_callback_arg = 0;
    snd_load_reply = 0;
    do {
        if (sif_bind_rpc(&snd_loader_rpc_client, 0x123457, 0) < 0) {
            libc_printf(snd_bind_rpc_fail_format, snd_source_file_name, 0xCA);
            for (;;) ;
        }
        server = *(s32 *)&((ParseBinSndLoaderRpcClient *)(&snd_loader_rpc_client))->unk_24;
        do { for (i = 9999; i != -1; i--) ; } while (0);
    } while (server == 0);
    snd_command_buffer_free[0] = 0xFFC;
    snd_disc_status = 0;
    *(s32 *)snd_command_buffer_0 = 0;
    *(s32 *)snd_command_buffer_1 = 0;
    snd_command_buffer_free_0013B3F8[1] = 0xFFC;
    args[1] = flags;
    args[0] = (s32)&snd_disc_status;
    snd_disc_error_code = 0;
    snd_send_command_sync(0, 8, args);
}
/* localdecomp:end func_0013B3F8 */
