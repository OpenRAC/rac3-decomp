#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sound/snd_queue_command_2d.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013CC10 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x2D with one word. Returns the result of queuing it. */
s32 snd_queue_command_2d(s32 value) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x2D, 4, data, 0, 0);
}
/* localdecomp:end func_0013CC10 */

/* localdecomp:start func_0013CC40 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x2E with one word. Returns the result of queuing it. */
s32 snd_queue_command_2e(s32 value) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x2E, 4, data, 0, 0);
}
/* localdecomp:end func_0013CC40 */

/* localdecomp:start func_0013CC70 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x30 with one word, passing on a reply callback and its argument.
   Returns the result of queuing it. */
s32 snd_queue_command_30(s32 value, s32 done_callback, long done_arg) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x30, 4, data, done_callback, done_arg);
}
/* localdecomp:end func_0013CC70 */

/* localdecomp:start func_0013CCA0 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x32 with one word, passing on a reply callback and its argument.
   Returns the result of queuing it. */
s32 snd_queue_command_32(s32 value, s32 done_callback, long done_arg) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x32, 4, data, done_callback, done_arg);
}
/* localdecomp:end func_0013CCA0 */

/* localdecomp:start func_0013CCD0 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x4F with one word, passing on a reply callback and its argument.
   Returns the result of queuing it. */
s32 snd_queue_command_4f(s32 value, s32 done_callback, long done_arg) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x4F, 4, data, done_callback, done_arg);
}
/* localdecomp:end func_0013CCD0 */

/* localdecomp:start func_0013CD00 */
extern s32 snd_send_command_sync(s32, s32, void *);
/* Sends sound server command 0x36 with one word and returns its reply. */
s32 snd_send_sync_command_36(s32 value) {
    s32 data[4];
    data[0] = value;
    return snd_send_command_sync(0x36, 4, data);
}
/* localdecomp:end func_0013CD00 */

extern s32 snd_streaming_active;
extern s32 snd_disc_pending;
extern s32 snd_disc_complete;
extern s32 snd_disc_status;
extern s32 snd_disc_error_code_short_0013CD28;
extern u8 snd_disc_status_end;
extern s32 sce_cd_read(void);
extern s32 snd_CheckLoadInProgress(s32);
extern void sync_dcache_range(void *, void *);
extern s32 snd_queue_command();
/* localdecomp:start func_0013CD28 */
/* Ported from rac2-decomp/src/core/001334B8-g8.c (CdStartRead). */
extern s32 snd_streaming_active;
extern s32 snd_disc_pending;
extern s32 snd_disc_complete;
/* Sound-server read status, updated through the IOP transfer and polled by `snd_CheckLoadInProgress`. */
extern volatile s32 snd_disc_status_0013CD28;
extern volatile s32 snd_disc_error_code_0013CD28;
extern u8 snd_disc_status_end;
__asm__(".extern D_1D4980_0013CD28, 16");
__asm__(".extern D_001D4990_0013CD28, 16");
__asm__(".extern D_1D49BF, 16");
/* Starts reading sectors from disc into buf, through the sound server if it owns the drive and
   directly otherwise. Through the server it returns 1 once the request is queued and 0 if a read
   is already running. */
int cd_start_read(int lba, int sectors, void *buf, unsigned char *mode) {
    extern s32 sce_cd_read(void);
    extern s32 snd_CheckLoadInProgress(s32);
    extern void sync_dcache_range(void *, void *);
    extern s32 snd_queue_command(s32, s32, void *, s32, long);
    int data[4];

    if (snd_streaming_active == 0) {
        /* Preserve the owning file's no-argument declaration of the SDK entry. */
        return ((s32 (*)(s32, s32, void *, u8 *))sce_cd_read)(lba, sectors, buf, mode);
    }
    if (snd_CheckLoadInProgress(1) == 1) {
        return 0;
    }
    snd_disc_status_0013CD28 = 1;
    snd_disc_error_code_0013CD28 = 0;
    sync_dcache_range((void *)&snd_disc_status_0013CD28, &snd_disc_status_end);
    data[0] = lba;
    data[1] = sectors;
    data[2] = (int)buf;
    snd_disc_pending = 1;
    snd_disc_complete = 0;
    snd_queue_command(0x38, 0xC, data, 0, 0);
    return 1;
}
/* localdecomp:end func_0013CD28 */

extern s32 snd_streaming_active;
extern s32 snd_disc_complete;
extern s32 snd_disc_status;
extern u8 snd_disc_status_end;
extern s32 sce_cd_sync_s();
extern void func_0011F7C8(void *, void *);
extern s32 snd_Pump(void);
/* localdecomp:start func_0013CDF0 */
extern s32 snd_streaming_active;
extern s32 snd_disc_complete;
extern s32 snd_disc_status __attribute__((section(".data")));
extern u8 snd_disc_status_end __attribute__((section(".data")));

/* Checks the current disc read. Returns 0 once it has finished; while it is running returns 1 if
   wait_mode is 1, and otherwise services the sound server until it finishes. */
int snd_CheckLoadInProgress(int wait_mode) {
    extern s32 sce_cd_sync_s();
    extern void func_0011F7C8(void *, void *);
    extern s32 snd_Pump(void);
    u8 *status_end;
    s32 not_ready;

    if (snd_streaming_active == 0)
        return sce_cd_sync_s(wait_mode);

    status_end = &snd_disc_status_end;
    func_0011F7C8(&snd_disc_status, status_end);
    not_ready = (u32)snd_disc_status < 1;
    snd_disc_complete = not_ready;
    if (not_ready == 1)
        return 0;
    if (wait_mode == 1)
        return 1;
    while (snd_disc_complete == 0) {
        snd_Pump();
        func_0011F7C8(&snd_disc_status, status_end);
        not_ready = (u32)snd_disc_status < 1;
        snd_disc_complete = not_ready;
    }
    return 0;
}
/* localdecomp:end func_0013CDF0 */

/* localdecomp:start func_0013CEB0 */
extern s32 snd_streaming_active;
extern s32 snd_queue_command(s32, s32, void *, s32, long);
extern s32 sce_cd_break(void);
/* Stops the current disc read, directly or with sound server command 0x37. */
s32 CdStopRead(void) {
    if (snd_streaming_active == 0) {
        return sce_cd_break();
    }
    snd_queue_command(0x37, 0, 0, 0, 0);
    return 1;
}
/* localdecomp:end func_0013CEB0 */

/* PAL candidate for `CdGetLoadStatus` (boot_elf, src/boot_elf/core/13C8D0.c).
   Retail reaches `snd_disc_error_code` with one lui/lw pair in one register; the plain
   name is an unsized array, which gcc splits over two registers and lets it
   fall into a branch delay slot.  A constant address keeps gcc's pair
   together (one register, one dependency), as retail has it. */

/* localdecomp:start func_0013CEF8 */
extern s32 snd_disc_error_code[];
extern s32 snd_streaming_active;
extern s32 sce_cd_get_error(void);
/* Returns the disc drive's error code: asked from the drive directly, or read from the word at
   0x1D4990 when the sound server does the reading. */
s32 CdGetLoadStatus(void) {
    if (snd_streaming_active == 0) {
        return sce_cd_get_error();
    }
    return *(s32 *)0x1D4990;
}
/* localdecomp:end func_0013CEF8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013CF30);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013CF38);

/* localdecomp:start func_0013CF40 */
extern s32 snd_streaming_active;
extern s32 snd_disc_callback;
extern s32 cd_set_command_callback(s32);
/* Installs the disc read callback and returns the previous one. */
s32 CdSetReadCallback(s32 callback) {
    s32 previous;
    if (snd_streaming_active == 0) {
        return cd_set_command_callback(callback);
    }
    previous = snd_disc_callback;
    snd_disc_callback = callback;
    return previous;
}
/* localdecomp:end func_0013CF40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013CF70);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013CF78);

/* localdecomp:start func_0013CF80 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x50 with five words. Returns the result of queuing it. */
s32 snd_queue_command_50(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4) {
    s32 data[5];
    data[0] = value0;
    data[1] = value1;
    data[2] = value2;
    data[3] = value3;
    data[4] = value4;
    return snd_queue_command(0x50, 0x14, data, 0, 0);
}
/* localdecomp:end func_0013CF80 */

/* localdecomp:start func_0013CFC0 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x51 with two words. Returns the result of queuing it. */
s32 snd_queue_command_51(s32 value0, s32 value1) {
    s32 data[4];
    data[0] = value0;
    data[1] = value1;
    return snd_queue_command(0x51, 8, data, 0, 0);
}
/* localdecomp:end func_0013CFC0 */

/* localdecomp:start func_0013CFF8 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x10 with four words. Returns the result of queuing it. */
s32 snd_queue_command_10(s32 value0, s32 value1, s32 value2, s32 value3) {
    s32 data[4];
    data[0] = value0;
    data[1] = value1;
    data[2] = value2;
    data[3] = value3;
    return snd_queue_command(0x10, 0x10, data, 0, 0);
}
/* localdecomp:end func_0013CFF8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013D038);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013D078);

/* localdecomp:start func_0013D080 */
extern s32 snd_send_command_sync(s32, s32, void *);
/* Sends sound server command 0x3B with six words and returns its reply. */
s32 snd_send_sync_command_3b(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5) {
    s32 data[6];
    data[0] = value0;
    data[1] = value1;
    data[2] = value2;
    data[3] = value3;
    data[4] = value4;
    data[5] = value5;
    return snd_send_command_sync(0x3B, 0x18, data);
}
/* localdecomp:end func_0013D080 */

/* localdecomp:start func_0013D0C0 */
extern s32 snd_send_command_sync(s32, s32, void *);
/* Sends sound server command 0x3D with no data and returns its reply. */
s32 snd_send_sync_command_3d(void) {
    return snd_send_command_sync(0x3D, 0, 0);
}
/* localdecomp:end func_0013D0C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013D0E8);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013D0F0);

/* localdecomp:start func_0013D0F8 */
extern s32 snd_send_command_sync(s32, s32, void *);
/* Sends sound server command 0x3C with no data and returns its reply. */
s32 snd_send_sync_command_3c(void) {
    return snd_send_command_sync(0x3C, 0, 0);
}
/* localdecomp:end func_0013D0F8 */

/* localdecomp:start func_0013D120 */
extern s32 snd_send_command_sync(s32, s32, void *);
/* Sends sound server command 0x3E with five words and returns its reply. */
s32 snd_send_sync_command_3e(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4) {
    s32 data[5];
    data[0] = value0;
    data[1] = value1;
    data[2] = value2;
    data[3] = value3;
    data[4] = value4;
    return snd_send_command_sync(0x3E, 0x14, data);
}
/* localdecomp:end func_0013D120 */

/* localdecomp:start func_0013D158 */
extern s32 snd_send_command_sync(s32, s32, void *);
/* Sends sound server command 0x40 with no data and returns its reply. */
s32 snd_send_sync_command_40(void) {
    return snd_send_command_sync(0x40, 0, 0);
}
/* localdecomp:end func_0013D158 */

/* localdecomp:start func_0013D180 */
extern s32 snd_send_command_sync(s32, s32, void *);
/* Sends sound server command 0x5A with two words and returns its reply. */
s32 snd_send_sync_command_5a(s32 value0, s32 value1) {
    s32 data[4];
    data[0] = value0;
    data[1] = value1;
    return snd_send_command_sync(0x5A, 8, data);
}
/* localdecomp:end func_0013D180 */

/* localdecomp:start func_0013D1B0 */
extern s32 snd_send_command_sync(s32, s32, void *);
/* Sends sound server command 0x5B with no data and returns its reply. */
s32 snd_send_sync_command_5b(void) {
    return snd_send_command_sync(0x5B, 0, 0);
}
/* localdecomp:end func_0013D1B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013D1D8);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013D1E0);

/* localdecomp:start func_0013D1E8 */
/* Returns a0 scaled by 1524/741 (about 2.06) with integer division. */
s32 sound_doppler_pitch_mod(s32 value) {
    return value * 0x5F4 / 0x2E5;
}
/* localdecomp:end func_0013D1E8 */

ASM_FUNC("asm/boot_elf/handwritten", func_0013D208);

/* localdecomp:start func_0013D258 */
/* Copies n bytes from s to d one at a time. */
void copy_bytes(u8 *dst, u8 *src, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}
/* localdecomp:end func_0013D258 */

extern u8 disc_read_spindle_mode[];
extern s32 cd_start_read(s32, s32, void *, u8 *);
extern s32 snd_Pump(void);
extern s32 snd_CheckLoadInProgress(s32);
/* localdecomp:start func_0013D290 */
extern u8 disc_read_spindle_mode_0013D290;
__asm__(".extern D_001D52E0_0013D290, 16");
/* Reads sectors from disc into buf and waits for the read to finish. The second byte of the read
   mode comes from a global. */
s32 func_0013D290(s32 lba, s32 sectors, void *buf) {
    u8 read_mode[4];
    read_mode[0] = 0x20;
    read_mode[1] = disc_read_spindle_mode_0013D290;
    read_mode[2] = 0;
    read_mode[3] = 0;
    cd_start_read(lba, sectors, buf, read_mode);
    func_0013CA28();
    snd_Pump();
    return snd_CheckLoadInProgress(0);
}
/* localdecomp:end func_0013D290 */

/* localdecomp:start func_0013D2E0 */
extern s32 func_0013D290(s32, s32, void *);
extern u8 disc_toc[];
/* Reads the 16 sectors starting at sector 0x3E9 into `disc_toc`; probably the disc's table of
   contents. */
s32 LoadDiscToc(void) {
    return func_0013D290(0x3E9, 0x10, disc_toc);
}
/* localdecomp:end func_0013D2E0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013D308);

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } DiscTocLevelEntry;
typedef struct { u8 p0[0x7400]; DiscTocLevelEntry e[(0x79A0 - 0x7400) / 0x18]; u8 a79A0[0x60]; u8 a7A00[0x1818]; } DiscTocLevels;
extern DiscTocLevels disc_toc_0013D310;
extern void copy_bytes(u8 *, u8 *, s32);
extern u8 D_169E58[];
/* localdecomp:start func_0013D310 */
/* For entry idx of the table at `disc_toc`+0x7400, reads three runs of sectors through buf and
   copies them to their fixed places (0x60, 0x1818 and 0x26F0 bytes); probably a level's tables
   of contents. */
void func_0013D310(s32 level, void *buf) {
    func_0013D290(disc_toc_0013D310.e[level].f8, 1, buf);
    copy_bytes(disc_toc_0013D310.a79A0, buf, 0x60);
    func_0013D290(disc_toc_0013D310.e[level].f0, 4, buf);
    copy_bytes(disc_toc_0013D310.a7A00, buf, 0x1818);
    func_0013D290(disc_toc_0013D310.e[level].f10, 5, buf);
    copy_bytes(D_169E58, buf, 0x26F0);
}
/* localdecomp:end func_0013D310 */

/* localdecomp:start func_0013D3C0 */
extern s32 boot_screen_step;
/* Stores a0 in `boot_screen_step`; the boot screen loop uses this value as its current step. */
void boot_screen_step_set(s32 step) {
    boot_screen_step = step;
}
/* localdecomp:end func_0013D3C0 */

/* localdecomp:start func_0013D3C8 */
extern s32 boot_screen_step;
/* Returns `boot_screen_step`, the step used by the boot screen loop. */
s32 boot_screen_step_get(void) {
    return boot_screen_step;
}
/* localdecomp:end func_0013D3C8 */

ASM_FUNC("asm/boot_elf/handwritten", func_0013D3D0);

ASM_FUNC("asm/boot_elf/handwritten", func_0013D3E0);
