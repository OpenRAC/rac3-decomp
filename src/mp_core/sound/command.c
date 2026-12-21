#include "common.h"
#include "structs/mp_sound_command.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sound_send_command_sync(s32, s32, void *);
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* --- end of declarations from other files --- */

/* localdecomp:start sound_send_command_sync */
extern s32 sound_quiet_mode;
extern s32 *sound_command_buffers[2];
extern SoundRpcClient sound_command_client;
extern void func_0011E718();
extern s32 *sound_pending_reply;
__asm__(".extern sound_batch_hold, 4");
__asm__(".extern sound_quiet_mode, 4");
__asm__(".extern sound_write_buffer, 4");
__asm__(".extern sound_command_buffers, 8");
__asm__(".extern D_001D4DC8, 8");
__asm__(".extern D_001D4DD0, 8");
__asm__(".extern sound_pending_reply, 4");
extern s32 sound_batch_hold;
extern s32 sound_write_buffer;
extern s32 sound_single_reply[2];
extern u8 sound_command_scratch[];
extern u8 sound_command_payload[];
extern char sound_payload_overflow_text[];
extern char sound_client_busy_text[];
extern s32 sce_sif_check_stat_rpc();
extern s32 sce_sif_call_rpc();
extern s32 sound_pump(void);
extern void func_001264E0(s32);
extern void func_0011D380(void *, void *, s32);
extern s32 sound_reply_ready(void);
extern void sound_submit_batch(void);
/* sound_send_command_sync: Send command with length bytes of data after pending work completes.
 * Wait for the marked reply and return its result word. Resume queued commands if allowed. */
s32 sound_send_command_sync(s32 command, s32 length, void *data) {
    s32 byteIndex;
    s32 result;

    /* Command 0x68 carries a 12-byte header followed by a copy of the pointed-to data. */
    if (command != 0x68) {
        for (byteIndex = 0; byteIndex < length; byteIndex++) sound_command_scratch[byteIndex] = ((u8 *)data)[byteIndex];
    } else {
        if ((u32)(((s32 *)data)[2] + 0xC) > 0x200) {
            func_0011E718(sound_payload_overflow_text);
            for (;;) ;
        }
        for (byteIndex = 0; byteIndex < 0xC; byteIndex++) sound_command_scratch[byteIndex] = ((u8 *)data)[byteIndex];
        func_0011D380(sound_command_payload, ((void **)data)[3], ((s32 *)data)[2]);
    }
    while (sound_pending_reply != 0) {
        sound_pump();
        func_001264E0(0);
    }
    sound_prepare_reply(sound_single_reply, 1);
    while (sce_sif_check_stat_rpc(&sound_command_client) != 0) {
        if (sound_quiet_mode == 0) func_0011E718(sound_client_busy_text);
        sound_pump();
        func_001264E0(0);
    }
    if (length != 0) {
        sce_sif_call_rpc(&sound_command_client, command, 1, sound_command_scratch, length, sound_single_reply, 0xC, 0, 0);
    } else {
        sce_sif_call_rpc(&sound_command_client, command, 1, 0, 0, sound_single_reply, 0xC, 0, 0);
    }
    do {} while (sound_reply_ready() == 0);
    result = sound_single_reply[1];
    if (*sound_command_buffers[sound_write_buffer] != 0 && sound_batch_hold == 0) sound_submit_batch();
    return result;
}
/* localdecomp:end sound_send_command_sync */

/* localdecomp:start sound_queue_command */
extern void func_001264E0(s32);
typedef struct { s32 callback; s32 pad; long context; } SoundCallback;
extern s32 sound_quiet_mode;
extern s32 *sound_command_buffers[2];
extern s32 sound_bytes_free[2];
extern SoundCallback *sound_callback_arrays[2];
extern SoundRpcClient sound_command_client;
extern void func_0011E718();
extern s32 *sound_pending_reply;
extern s32 sound_write_buffer;
extern s32 sound_batch_hold;
extern s32 sce_sif_check_stat_rpc(void *);
extern char sound_client_busy_text[];
extern s32 sce_sif_call_rpc();
extern s32 sound_pump(void);
extern s32 sce_sif_check_stat_rpc();
extern s32 sound_single_reply[2];
extern void func_0011D380(void *, void *, s32);
__asm__(".extern sound_batch_hold, 4");
__asm__(".extern sound_quiet_mode, 4");
__asm__(".extern sound_write_buffer, 4");
__asm__(".extern sound_command_buffers, 8");
__asm__(".extern sound_bytes_free, 8");
__asm__(".extern sound_callback_arrays, 8");
__asm__(".extern sound_pending_reply, 4");
extern char sound_record_overflow_text[];
extern char sound_queue_delay_text[];
extern char sound_queue_full_text[];
extern s32 sound_commit_command(void);
/* sound_queue_command: Append command and length bytes of data to the batch. Save callback and
 * context beside the entry. Return the direct RPC result for an idle empty request or the pump
 * status otherwise. */
s32 sound_queue_command(s32 command, s32 length, void *data, s32 callback, long context) {
    s32 recordBytes, byteIndex, waitCount, restoreHold, bufferIndex;
    u8 *cursor;

    restoreHold = 0;
    if (sound_batch_hold == 0 && sound_pending_reply == 0 && length == 0 && callback == 0) {
        sound_prepare_reply(sound_single_reply, 1);
        while (sce_sif_check_stat_rpc(&sound_command_client) != 0) {
            if (sound_quiet_mode == 0) func_0011E718(sound_client_busy_text);
            sound_pump();
            func_001264E0(0);
        }
        return sce_sif_call_rpc(&sound_command_client, command, 1, 0, 0, sound_single_reply, 0xC, 0, 0);
    }
    /* Two halfwords give the command and length. Round the whole record to a word. */
    recordBytes = length + 4;
    waitCount = 0;
    if (recordBytes % 4) recordBytes += 4 - recordBytes % 4;
    if (recordBytes > 0x200) {
        func_0011E718(sound_record_overflow_text);
        for (;;) ;
    }
    /* Temporarily allow a flush if 256 records or the byte limit fill this buffer. */
    while (*sound_command_buffers[sound_write_buffer] == 0x100 || sound_bytes_free[sound_write_buffer] < recordBytes) {
        if (sound_batch_hold != 0) {
            sound_batch_hold = 0;
            restoreHold = 1;
        }
        sound_pump();
        if (waitCount == 1 && sound_quiet_mode == 0) {
            func_0011E718(sound_queue_full_text, sound_write_buffer, *sound_command_buffers[sound_write_buffer]);
        }
        waitCount++;
    }
    if (waitCount != 0 && sound_quiet_mode == 0) func_0011E718(sound_queue_delay_text, waitCount);
    if (restoreHold) sound_batch_hold = 1;
    bufferIndex = sound_write_buffer;
    cursor = (u8 *)sound_command_buffers[bufferIndex] - (sound_bytes_free[bufferIndex] - 0x1000);
    *(s16 *)cursor = command;
    cursor += 2;
    *(s16 *)cursor = length;
    cursor += 2;
    /* Command 0x68 embeds a copy of the data after its three-word header. */
    if (command != 0x68) {
        for (byteIndex = 0; byteIndex < length; byteIndex++) cursor[byteIndex] = ((u8 *)data)[byteIndex];
    } else {
        for (byteIndex = 0; byteIndex < 0xC; byteIndex++) cursor[byteIndex] = ((u8 *)data)[byteIndex];
        func_0011D380(cursor + 0xC, ((void **)data)[3], ((s32 *)data)[2]);
    }
    sound_bytes_free[sound_write_buffer] -= recordBytes;
    sound_callback_arrays[sound_write_buffer][*sound_command_buffers[sound_write_buffer]].callback = callback;
    sound_callback_arrays[sound_write_buffer][*sound_command_buffers[sound_write_buffer]].context = context;
    return sound_commit_command();
}
/* localdecomp:end sound_queue_command */
