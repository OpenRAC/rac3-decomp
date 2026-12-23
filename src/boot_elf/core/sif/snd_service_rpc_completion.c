#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/snd_service_rpc_completion.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 13AFF8.c's earlier functions */
extern void flush_cache_syscall(s32);
extern s32 snd_quiet_errors;
extern s32 snd_load_pending;
extern s32 snd_load_callback;
extern s32 snd_load_reply;
extern void libc_printf();
extern s32 *snd_reply_buffer;
extern s32 snd_ServiceRpcCompletion(void);
extern void flush_cache_syscall_short(s32);
extern s32 snd_CheckLoadInProgress(s32);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013B808);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013B810);

/* PAL candidate for `snd_ServiceRpcCompletion` (boot_elf, src/boot_elf/core/13ADA8.c).
   Retail builds the address of D_1D4900 with lui/addiu (one macro, adjacent,
   same register), while the sized alias D_1D4900_0013B818 (s32[2]) would be
   reached through $gp.  The per-function alias plus a size hint over 8 keeps
   retail's lui/addiu under the file's own flags (no @ps2as), and the single
   macro also keeps gcc from splitting the pair over two delay slots, which is
   what made it emit bnel instead of retail's beqz. */

/* localdecomp:start func_0013B818 */
__asm__(".extern D_001D4DA0, 4");
__asm__(".extern D_001D4DA4, 4");
__asm__(".extern D_001D4E18, 4");
/* the size hint over 8 keeps the assembler from making this small data:
   retail builds the address with lui/addiu (one macro), not with $gp */
__asm__(".extern D_1D4900_0013B818_l, 16");
extern s32 snd_reply_result_count;
extern s32 *snd_reply_buffer;
extern s32 snd_quiet_errors;
extern s32 snd_command_rpc_client[2];
extern char snd_reply_pending_message[];
extern void flush_cache_syscall(s32);
extern s32 func_00122A10(void *);
extern s32 libc_printf_0013B818(const char *, ...);
/* Polls for the sound server's reply. Returns 1 when none is awaited or it has arrived (the
   first and last words of the reply buffer are both -1), otherwise 0. */
s32 snd_ServiceRpcCompletion(void) {
    s32 *reply;
    flush_cache_syscall(0);
    if (snd_reply_buffer == 0) return 1;
    if (func_00122A10(snd_command_rpc_client) != 0) return 0;
    reply = snd_reply_buffer;
    if ((u32)reply[0] == 0xFFFFFFFF && reply[snd_reply_result_count + 1] == reply[0]) {
        snd_reply_buffer = 0;
        return 1;
    }
    if (snd_quiet_errors == 0) libc_printf_0013B818(snd_reply_pending_message);
    return 0;
}
/* localdecomp:end func_0013B818 */

/* localdecomp:start func_0013B8B0 */
extern s32 snd_reply_result_count;
extern s32 *snd_reply_buffer;
extern void sync_dcache_range(void *, void *);
/* Sets p up as the reply buffer for a request with n results: clears its first and last words,
   flushes both from the data cache and records it as the reply being awaited. */
void snd_SetupDmaTransfer(s32 *reply, s32 result_count) {
    snd_reply_result_count = result_count;
    snd_reply_buffer = reply;
    reply[result_count + 1] = 0;
    reply[0] = 0;
    sync_dcache_range(reply, (u8 *)reply + 3);
    reply = &reply[result_count + 1];
    sync_dcache_range(reply, (u8 *)reply + 3);
}
/* localdecomp:end func_0013B8B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013B910);

extern s32 snd_load_error;
extern s32 snd_load_pending;
extern s32 snd_quiet_errors;
extern s32 snd_load_reply;
extern s32 D_1D4A04;
extern s32 snd_load_request_args;
extern u8 snd_loader_rpc_client[8];
extern char snd_load_already_pending_message[];
extern char snd_load_disc_busy_message[];
extern char snd_bank_load_rpc_fail_message[];
extern char snd_rpc_busy_message[];
extern void libc_printf_0013BAB8(char *);
extern s32 snd_CheckLoadInProgress(s32);
extern void sync_dcache_range(void *, void *);
extern s32 func_00122A10(void *);
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall_short(s32);
/* localdecomp:start func_0013B918 */
__asm__(".extern D_1D4A00_l, 16");
__asm__(".extern D_1D4A04_l, 16");
__asm__(".extern D_1D4A40_l, 16");
__asm__(".extern D_1D49C0_0013BAB8, 16");
extern s32 snd_load_error;
extern s32 snd_load_pending;
extern s32 snd_quiet_errors;
extern s32 snd_load_reply;
extern s32 snd_load_request_args;
extern s32 snd_load_request_offset;
extern u32 snd_load_reply_g;
extern u32 snd_load_reply_l[2];
extern s32 D_1D4A04_l[2];
extern s32 snd_load_request_args_l[2];
extern u8 snd_loader_rpc_client[8];
extern char snd_load_already_pending_message[];
extern char snd_load_disc_busy_message[];
extern char snd_bank_load_rpc_fail_message[];
extern char snd_rpc_busy_message[];
extern void libc_printf_0013BAB8(char *);
extern s32 snd_CheckLoadInProgress(s32);
extern void sync_dcache_range(void *, void *);
extern s32 func_00122A10(void *);
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall_short(s32);
/* Asks the sound server to load a bank (request 3 with two words, probably a disc sector and an
   offset) and waits for it. Returns the server's reply word, or 0 if a load is already pending,
   a disc read is running or the request fails. */
s32 func_0013B918(s32 sector, s32 offset) {
    u32 pending;
    snd_load_error = 0;
    if (snd_load_pending != 0) {
        if (snd_quiet_errors == 0) libc_printf_0013BAB8(snd_load_already_pending_message);
        return 0;
    }
    if (snd_CheckLoadInProgress(1) == 1) {
        if (snd_quiet_errors == 0) libc_printf_0013BAB8(snd_load_disc_busy_message);
        return 0;
    }
    snd_load_reply_l[0] = -1u;
    sync_dcache_range(snd_load_reply_l, D_1D4A04_l);
    snd_load_request_args_l[0] = sector;
    snd_load_request_args_l[1] = offset;
    while (func_00122A10(snd_loader_rpc_client) != 0) {
        if (snd_quiet_errors == 0) libc_printf_0013BAB8(snd_rpc_busy_message);
        snd_Pump();
        flush_cache_syscall_short(0);
    }
    if (func_00122810(snd_loader_rpc_client, 3, 1, snd_load_request_args_l, 8, snd_load_reply_l, 4, 0, 0) < 0) {
        if (snd_quiet_errors == 0) libc_printf_0013BAB8(snd_bank_load_rpc_fail_message);
        snd_load_error = 0x106;
        return 0;
    }
    if (snd_load_reply != -1u)
        return snd_load_reply_g;
    pending = -1u;
    for (;;) {
        flush_cache_syscall_short(0);
        if (snd_load_reply_l[0] != pending)
            return snd_load_reply_l[0];
    }
}
/* localdecomp:end func_0013B918 */

extern s32 snd_load_error;
extern s32 snd_load_pending;
extern s32 snd_quiet_errors;
extern s32 snd_load_callback;
extern s32 snd_load_reply;
extern s32 D_1D4A04;
extern s32 snd_load_request_args;
extern s32 snd_load_request_offset;
extern u8 snd_loader_rpc_client[8];
extern char snd_load_already_pending_message[];
extern char snd_load_disc_busy_message[];
extern char snd_bank_load_rpc_fail_message[];
extern char snd_rpc_busy_message[];
extern void libc_printf_0013BAB8(char *);
extern s32 snd_CheckLoadInProgress(s32);
extern void sync_dcache_range(void *, void *);
extern s32 func_00122A10(void *);
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall_short(s32);
/* localdecomp:start func_0013BAB8 */
__asm__(".extern D_1D4A00_0013BAB8, 16");
__asm__(".extern D_1D4A04_0013BAB8, 16");
__asm__(".extern D_1D4A40_0013BAB8, 16");
__asm__(".extern D_1D4A44_0013BAB8, 16");
__asm__(".extern D_001D4DF0_0013BAB8, 16");
extern u32 snd_load_reply_0013BAB8;
extern s32 D_1D4A04_0013BAB8;
extern s32 snd_load_request_args_0013BAB8;
extern s32 snd_load_request_offset_0013BAB8;
extern long snd_load_callback_0013BAB8[1];
/* Starts loading a bank without waiting: sends request 3 with two words and stores cb and arg,
   which the sound server pump calls with the result when it arrives. Does nothing if a load is
   already pending or a disc read is running. */
void func_0013BAB8(s32 sector, s32 offset, void (*done_callback)(s32, long), long done_arg) {
    snd_load_error = 0;
    if (snd_load_pending != 0) {
        if (snd_quiet_errors == 0) libc_printf_0013BAB8(snd_load_already_pending_message);
        return;
    }
    if (snd_CheckLoadInProgress(1) == 1) {
        if (snd_quiet_errors == 0) libc_printf_0013BAB8(snd_load_disc_busy_message);
        return;
    }
    snd_load_reply_0013BAB8 = -1u;
    sync_dcache_range(&snd_load_reply_0013BAB8, &D_1D4A04_0013BAB8);
    snd_load_request_args_0013BAB8 = sector;
    snd_load_request_offset_0013BAB8 = offset;
    snd_load_callback = (s32)done_callback;
    snd_load_callback_0013BAB8[1] = done_arg;
    while (func_00122A10(snd_loader_rpc_client) != 0) {
        if (snd_quiet_errors == 0) libc_printf_0013BAB8(snd_rpc_busy_message);
        snd_Pump();
        flush_cache_syscall_short(0);
    }
    snd_load_pending = 1;
    func_00122810(snd_loader_rpc_client, 3, 1, &snd_load_request_args_0013BAB8, 8, &snd_load_reply_0013BAB8, 4, 0, 0);
}
/* localdecomp:end func_0013BAB8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013BC28);

extern s32 snd_load_error;
extern s32 D_1D4A04;
extern s32 snd_load_request_args;
extern char snd_request_57_pending_message[];
extern void sync_dcache_range(void *, void *);
extern char snd_rpc_busy_message[];
extern s32 func_00122A10();
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall(s32);
/* localdecomp:start func_0013BC30 */
/* func_0013BC30: `snd_load_callback` is the callback slot {fn, pad, long arg} (the layout of E_13B620).  The arg
 store goes through a per-function struct alias in .sdata: gcc sees `snd_load_callback_0013BC30`+8 (a CONST,
 address of a small-data symbol), so it neither splits it nor counts it one insn long, and reorg leaves
 the loop-entry b + nop as retail (a plain long scalar was put in the delay slot). */
__asm__(".extern D_1D4A00_l, 16");
__asm__(".extern D_1D4A04_l, 16");
__asm__(".extern D_1D4A40_l, 16");
__asm__(".extern D_1D49C0_0013BAB8, 16");
extern s32 snd_load_error;
extern s32 snd_load_pending;
extern s32 snd_quiet_errors;
extern s32 snd_load_callback;
extern u32 snd_load_reply_l[2];
extern s32 D_1D4A04_l[2];
extern s32 snd_load_request_args_l[2];
extern u8 snd_loader_rpc_client[8];
typedef struct { s32 fn; s32 pad; long arg; } SndLoadCallbackSlot;
extern SndLoadCallbackSlot snd_load_callback_0013BC30 __attribute__((section(".sdata")));
extern char snd_request_57_pending_message[];
extern char snd_rpc_busy_message[];
extern void libc_printf();
extern void sync_dcache_range(void *, void *);
extern s32 func_00122A10();
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall(s32);
/* Sends loader request 0x57 with one word without waiting; b and c are stored as the callback
   and its argument for the reply. Does nothing while another load is pending. */
void func_0013BC30(s32 value, void *done_callback, unsigned long done_arg) {
    snd_load_error = 0;
    if (snd_load_pending != 0) {
        if (snd_quiet_errors == 0) libc_printf(snd_request_57_pending_message);
        return;
    }
    snd_load_reply_l[0] = -1u;
    sync_dcache_range(snd_load_reply_l, D_1D4A04_l);
    snd_load_request_args_l[0] = value;
    snd_load_callback = (s32)done_callback;
    snd_load_callback_0013BC30.arg = done_arg;
    while (func_00122A10(snd_loader_rpc_client) != 0) {
        if (snd_quiet_errors == 0) libc_printf(snd_rpc_busy_message);
        snd_Pump();
        flush_cache_syscall(0);
    }
    snd_load_pending = 1;
    func_00122810(snd_loader_rpc_client, 0x57, 1, snd_load_request_args_l, 4, snd_load_reply_l, 4, 0, 0);
}
/* localdecomp:end func_0013BC30 */

extern s32 snd_load_error;
extern s32 snd_load_pending;
extern s32 snd_quiet_errors;
extern s32 snd_load_reply;
extern s32 D_1D4A04;
extern s32 snd_load_request_args;
extern char snd_request_59_pending_message[];
extern char snd_request_59_rpc_fail_message[];
extern char snd_rpc_busy_message[];
extern void libc_printf();
extern void sync_dcache_range(void *, void *);
extern s32 func_00122A10();
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall(s32);
/* localdecomp:start func_0013BD58 */
__asm__(".extern D_1D4A00_l, 16");
__asm__(".extern D_1D4A04_l, 16");
__asm__(".extern D_1D4A40_l, 16");
__asm__(".extern D_1D49C0_0013BAB8, 16");
extern s32 snd_load_error;
extern s32 snd_load_pending;
extern s32 snd_quiet_errors;
extern s32 snd_load_reply;
extern s32 snd_load_request_args;
extern u32 snd_load_reply_g;
extern u32 snd_load_reply_l[2];
extern s32 D_1D4A04_l[2];
extern s32 snd_load_request_args_l[2];
extern char snd_request_59_pending_message[];
extern char snd_request_59_rpc_fail_message[];
extern char snd_rpc_busy_message[];
extern void libc_printf();
extern void sync_dcache_range(void *, void *);
extern s32 func_00122A10();
extern s32 func_00122810();
extern s32 snd_Pump(void);
extern void flush_cache_syscall(s32);
/* Sends loader request 0x59 with one word and waits for the reply, which it returns. Returns 0
   if a load is already pending or the request fails. */
s32 func_0013BD58(s32 value) {
    u32 reply;
    u32 busy;
    snd_load_error = 0;
    if (snd_load_pending != 0) {
        if (snd_quiet_errors == 0) libc_printf(snd_request_59_pending_message);
        return 0;
    }
    snd_load_reply_l[0] = -1u;
    sync_dcache_range(snd_load_reply_l, D_1D4A04_l);
    snd_load_request_args = value;
    while (func_00122A10(snd_loader_rpc_client) != 0) {
        if (snd_quiet_errors == 0) libc_printf(snd_rpc_busy_message);
        snd_Pump();
        flush_cache_syscall(0);
    }
    if (func_00122810(snd_loader_rpc_client, 0x59, 1, snd_load_request_args_l, 4, snd_load_reply_l, 4, 0, 0) < 0) {
        if (snd_quiet_errors == 0) libc_printf(snd_request_59_rpc_fail_message);
        snd_load_error = 0x106;
        return 0;
    }
    if (snd_load_reply != -1u)
        return snd_load_reply_g;
    busy = -1u;
    for (;;) {
        flush_cache_syscall(0);
        reply = snd_load_reply_l[0];
        if (reply != busy)
            return reply;
    }
}
/* localdecomp:end func_0013BD58 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013BEB0);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013BEC8);

/* localdecomp:start func_0013BED0 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x8 with no data. Returns the result of queuing it. */
s32 snd_queue_command_08(void) {
    return snd_queue_command(0x8, 0, 0, 0, 0);
}
/* localdecomp:end func_0013BED0 */

/* localdecomp:start func_0013BF00 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x6 with one word. Returns the result of queuing it. */
s32 snd_queue_command_06(s32 value) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x6, 4, data, 0, 0);
}
/* localdecomp:end func_0013BF00 */

/* localdecomp:start func_0013BF30 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x9 with two words. Returns the result of queuing it. */
s32 snd_queue_command_09(s32 value0, s32 value1) {
    s32 data[4];
    data[0] = value0;
    data[1] = value1;
    return snd_queue_command(0x9, 8, data, 0, 0);
}
/* localdecomp:end func_0013BF30 */

/* localdecomp:start func_0013BF68 */
typedef struct { u8 b[0x18]; } SndCommand60Block;
typedef struct { s32 a; SndCommand60Block v; } SndCommand60Data;
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x60 with one word followed by a 0x18-byte block copied from p;
   when p is null the block's first word is -1 instead. Returns the result of queuing it. */
s32 snd_queue_command_60(s32 value, SndCommand60Block *block) {
    SndCommand60Data data;
    data.a = value;
    if (block != 0) {
        data.v = *block;
    } else {
        *(s32 *)&data.v = -1;
    }
    return snd_queue_command(0x60, 0x1C, &data, 0, 0);
}
/* localdecomp:end func_0013BF68 */

/* localdecomp:start func_0013BFE0 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0xB with one word. Returns the result of queuing it. */
s32 snd_queue_command_0b(s32 value) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0xB, 4, data, 0, 0);
}
/* localdecomp:end func_0013BFE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C010);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C020);

/* localdecomp:start func_0013C028 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x4E with three words. Returns the result of queuing it. */
s32 snd_queue_command_4e(s32 value0, s32 value1, s32 value2) {
    s32 data[4];
    data[0] = value0;
    data[1] = value1;
    data[2] = value2;
    return snd_queue_command(0x4E, 0xC, data, 0, 0);
}
/* localdecomp:end func_0013C028 */

/* localdecomp:start func_0013C068 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x64 with one word. Returns the result of queuing it. */
s32 snd_queue_command_64(s32 value) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x64, 4, data, 0, 0);
}
/* localdecomp:end func_0013C068 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C098);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C0B0);

/* localdecomp:start func_0013C0B8 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x11 with six words, passing on a reply callback and its argument.
   Returns the result of queuing it. */
s32 snd_queue_command_11(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 done_callback, s32 done_arg) {
    s32 data[6];
    data[0] = value0;
    data[1] = value1;
    data[2] = value2;
    data[3] = value3;
    data[4] = value4;
    data[5] = value5;
    return snd_queue_command(0x11, 0x18, data, done_callback, done_arg);
}
/* localdecomp:end func_0013C0B8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C100);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C110);

/* localdecomp:start func_0013C118 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x15 with one word. Returns the result of queuing it. */
s32 snd_queue_command_15(s32 value) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x15, 4, data, 0, 0);
}
/* localdecomp:end func_0013C118 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C148);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C168);

/* localdecomp:start func_0013C170 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x18 with no data. Returns the result of queuing it. */
s32 snd_queue_command_18(void) {
    return snd_queue_command(0x18, 0, 0, 0, 0);
}
/* localdecomp:end func_0013C170 */

/* localdecomp:start func_0013C1A0 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x16 with one word. Returns the result of queuing it. */
s32 snd_queue_command_16(s32 value) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x16, 4, data, 0, 0);
}
/* localdecomp:end func_0013C1A0 */

/* localdecomp:start func_0013C1D0 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x17 with one word. Returns the result of queuing it. */
s32 snd_queue_command_17(s32 value) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x17, 4, data, 0, 0);
}
/* localdecomp:end func_0013C1D0 */

/* localdecomp:start func_0013C200 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x19 with one word, passing on a reply callback and its argument.
   Returns the result of queuing it. */
s32 snd_queue_command_19(s32 value, s32 done_callback, long done_arg) {
    s32 data[4];
    data[0] = value;
    return snd_queue_command(0x19, 4, data, done_callback, done_arg);
}
/* localdecomp:end func_0013C200 */

/* localdecomp:start func_0013C230 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x1B with three words. Returns the result of queuing it. */
s32 snd_queue_command_1b(s32 value0, s32 value1, s32 value2) {
    s32 data[4];
    data[0] = value0;
    data[1] = value1;
    data[2] = value2;
    return snd_queue_command(0x1B, 0xC, data, 0, 0);
}
/* localdecomp:end func_0013C230 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C270);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C298);

/* localdecomp:start func_0013C2A0 */
extern s32 snd_queue_command_21(s32, s32, s32, s32, s32, s32, s32, s32);
/* Queues sound server command 0x21 with six words and no reply callback. */
s32 snd_queue_command_21_no_callback(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5) {
    return snd_queue_command_21(value0, value1, value2, value3, value4, value5, 0, 0);
}
/* localdecomp:end func_0013C2A0 */

/* localdecomp:start func_0013C2C0 */
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound server command 0x21 with six words, passing on a reply callback and its argument.
   Returns the result of queuing it. */
s32 snd_queue_command_21(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 done_callback, s32 done_arg) {
    s32 data[6];
    data[0] = value0;
    data[1] = value1;
    data[2] = value2;
    data[3] = value3;
    data[4] = value4;
    data[5] = value5;
    return snd_queue_command(0x21, 0x18, data, done_callback, done_arg);
}
/* localdecomp:end func_0013C2C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C308);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013C340);
