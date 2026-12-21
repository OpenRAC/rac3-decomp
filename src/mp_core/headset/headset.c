#include "structs/mp_voice_rpc.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 headset_rpc_buffer_size;
extern s32 headset_transfer_limit;
extern void *headset_rpc_allocation;
extern VoiceRpc *headset_rpc_buffer;
extern s32 *headset_change_word;
extern s32 headset_rpc_semaphore;
extern VoiceAlloc headset_allocator;
extern VoiceFree headset_deallocator;
extern s32 headset_setup_log_value;
extern u8 headset_rpc_client[];
extern VoiceRpc headset_bootstrap_buffer;
extern s32 headset_async_status;
extern s32 headset_change_buffer[];
extern const char headset_expected_version_text[];
extern const char headset_actual_version_text[];
extern const char headset_bind_error_text[];
extern const char headset_fatal_text[];
extern const char headset_version_error_text[];
extern const char headset_incompatible_text[];
extern const char headset_patch_warning_text[];
extern const char headset_continue_text[];
extern const char headset_allocation_error_text[];
extern const char headset_semaphore_error_text[];
extern const char headset_ready_text[];
extern void *func_0011C7B8(u32);
extern void func_0011C810(void *);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0011E718(const char *, ...);
extern s32 func_00126260(VoiceSema *);
extern void func_00126C58(void *, void *);
extern void sce_sif_init_rpc(s32);
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start mp_headset_init */
/* mp_headset_init: Bind the headset RPC service and register the shared status word. Use allocate
 * and release or the default heap for large transfers. Return 0. Fatal setup errors spin. */
s32 mp_headset_init(VoiceAlloc allocate, VoiceFree release)
{
    s32 delay;
    s32 version;
    s32 size;
    VoiceSema sema;
    VoiceSema *params;

    sce_sif_init_rpc(0);
    headset_change_word = (s32 *)((u32)headset_change_buffer | 0x20000000);
    *headset_change_word = 0;
    headset_async_status = 0;

    /* Bind to the IOP service, allowing a retry delay until the server is available. */
    for (;;) {
        delay = 0x10000;
        if (sce_sif_bind_rpc(headset_rpc_client, 0x50494C42, 0) < 0) {
            func_0011E718(headset_bind_error_text);
            func_0011E718(headset_fatal_text);
            for (;;) {
            }
        }
        if (((VoiceClient *)headset_rpc_client)->server) {
            break;
        }
        while (delay--) {
        }
    }

    /* Command 16 returns the version in the device field and the buffer size in the payload. */
    headset_bootstrap_buffer.device = 0;
    if (sce_sif_call_rpc(headset_rpc_client, 16, 0, &headset_bootstrap_buffer, 32, &headset_bootstrap_buffer, 48, 0, 0)) {
        func_0011E718(headset_version_error_text);
        func_0011E718(headset_fatal_text);
        for (;;) {
        }
    }
    /* Accept patch differences within version 1.9 and warn if it differs from 1.9.6. */
    if (headset_bootstrap_buffer.device != 0x01090600) {
        if ((headset_bootstrap_buffer.device & 0xFFFF0000) != 0x01090000) {
            func_0011E718(headset_incompatible_text);
            version = headset_bootstrap_buffer.device;
            func_0011E718(headset_expected_version_text, 1, 9, 6);
            func_0011E718(headset_actual_version_text, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
            func_0011E718(headset_fatal_text);
            for (;;) {
            }
        }
        func_0011E718(headset_patch_warning_text);
        version = headset_bootstrap_buffer.device;
        func_0011E718(headset_expected_version_text, 1, 9, 6);
        func_0011E718(headset_actual_version_text, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
        func_0011E718(headset_continue_text);
    }

    if (!allocate) {
        allocate = func_0011C7B8;
    }
    if (!release) {
        release = func_0011C810;
    }
    headset_allocator = allocate;
    headset_deallocator = release;
    if (headset_rpc_allocation && headset_rpc_buffer_size != headset_bootstrap_buffer.payload.size) {
        release(headset_rpc_allocation);
        headset_rpc_allocation = 0;
    }
    if (!headset_rpc_allocation) {
        if ((u32)headset_bootstrap_buffer.payload.size <= 0x170) {
            headset_rpc_buffer = &headset_bootstrap_buffer;
            headset_rpc_buffer_size = 0x170;
            headset_transfer_limit = 0x140;
        } else {
            void **storage = &headset_rpc_allocation;

            size = (headset_bootstrap_buffer.payload.size + 63) & ~63;
            /* Leave room to align the transfer buffer to a cache line. */
            size += 64;
            *storage = allocate(size);
            if (!*storage) {
                func_0011E718(headset_allocation_error_text, size);
                func_0011E718(headset_fatal_text);
                for (;;) {
                }
            }
            headset_rpc_buffer = (VoiceRpc *)(((u32)headset_rpc_allocation + 63) & ~63);
            headset_rpc_buffer_size = headset_bootstrap_buffer.payload.size;
            headset_transfer_limit = headset_bootstrap_buffer.payload.size - 48;
        }
    }

    if (headset_rpc_semaphore == -1) {
        params = &sema;
        func_0011D534(params, 0, sizeof(sema));
        sema.initial = 1;
        sema.option = 1;
        sema.name = 0;
        headset_rpc_semaphore = func_00126260(params);
        if (headset_rpc_semaphore == -1) {
            func_0011E718(headset_semaphore_error_text);
            func_0011E718(headset_fatal_text);
            for (;;) {
            }
        }
    }

    func_00126C58(headset_change_buffer, (u8 *)headset_change_buffer + 63);
    headset_bootstrap_buffer.payload.size = (s32)headset_change_buffer;
    /* Command 23 tells the IOP where to report device changes. */
    sce_sif_call_rpc(headset_rpc_client, 23, 0, &headset_bootstrap_buffer, 48, &headset_bootstrap_buffer, 0, 0, 0);
    func_0011E718(headset_ready_text, headset_setup_log_value, headset_transfer_limit);
    return 0;
}
/* localdecomp:end mp_headset_init */

extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

extern const char headset_missing_handle_text[];
extern const char headset_missing_config_text[];
extern const char headset_missing_mode_text[];
extern const char headset_open_error_text[];

/* localdecomp:start headset_open_stream */
/* headset_open_stream: Open device with the stream formats in config. Write the returned handle
 * and return the device status or an RPC error. */
s32 headset_open_stream(s32 device, VoiceStreamConfig *config, s32 *handle)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    if (!handle) {
        func_0011E718(headset_missing_handle_text);
        return 0x80000004;
    }
    if (!config) {
        func_0011E718(headset_missing_config_text);
        return 0x80000004;
    }
    if (!config->mode) {
        func_0011E718(headset_missing_mode_text);
        return 0x80000004;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->device = device;
    headset_rpc_buffer->payload.config = *config;
    if (sce_sif_call_rpc(headset_rpc_client, 2, 0, headset_rpc_buffer, 48, headset_rpc_buffer, 32, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        *handle = headset_rpc_buffer->handle;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    func_0011E718(headset_open_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_open_stream */

extern const char headset_read_buffer_text[];
extern const char headset_read_size_text[];

extern void *func_0011D380(void *, const void *, u32);
extern const char headset_read_error_text[];

/* localdecomp:start headset_read */
/* headset_read: Read up to size bytes from handle in the selected direction into data. Update
 * size with the count and return device status or an error. */
s32 headset_read(s32 handle, s32 direction, void *data, s32 *size)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011E718(headset_read_buffer_text);
        return 0x80000004;
    }
    if (!size || *size > headset_transfer_limit) {
        func_0011E718(headset_read_size_text);
        return 0x80000004;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    headset_rpc_buffer->payload.size = *size;
    headset_rpc_buffer->direction = direction;
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    if (sce_sif_call_rpc(headset_rpc_client, 8, 0, headset_rpc_buffer, 48, headset_rpc_buffer, ((*size + 63) >> 4) << 4, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        func_0011D380(data, (u8 *)headset_rpc_buffer + 48, headset_rpc_buffer->payload.size);
        *size = headset_rpc_buffer->payload.size;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    *size = 0;
    func_0011E718(headset_read_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_read */

extern const char headset_write_buffer_text[];
extern const char headset_write_size_text[];

extern const char headset_write_error_text[];

/* localdecomp:start headset_write */
/* headset_write: Send size bytes from data to handle in the selected direction. Update size with
 * the accepted count and return device status or an error. */
s32 headset_write(s32 handle, s32 direction, void *data, s32 *size)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011E718(headset_write_buffer_text);
        return 0x80000004;
    }
    if (!size || *size > headset_transfer_limit) {
        func_0011E718(headset_write_size_text);
        return 0x80000004;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    headset_rpc_buffer->payload.size = *size;
    func_0011D380((u8 *)headset_rpc_buffer + 48, data, *size);
    headset_rpc_buffer->direction = direction;
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    if (sce_sif_call_rpc(headset_rpc_client, 9, 0, headset_rpc_buffer, ((*size + 63) >> 4) << 4, headset_rpc_buffer, 48, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        *size = headset_rpc_buffer->payload.size;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    *size = 0;
    func_0011E718(headset_write_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_write */

LINKER_REMNANT("asm/mp_core/remnants", func_0018EF28);

extern VoiceRpc *headset_rpc_buffer;
extern s32 headset_rpc_semaphore;
extern u8 headset_rpc_client[];
extern s32 func_001262A0(s32);
extern s32 func_0011E718(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 headset_transfer_limit;
extern VoiceEvent headset_pending_event;
extern s32 sce_sif_check_stat_rpc(void *);
extern void headset_finish_read(VoiceEvent *);
extern const char headset_async_read_buffer_text[];
extern const char headset_async_read_size_text[];
extern const char headset_read_busy_text[];
extern const char headset_async_read_error_text[];

/* localdecomp:start headset_read_async */
/* headset_read_async: Start a read from handle in direction into data. The completion handler
 * updates size and unlocks the buffer. Return 0 or an error. */
s32 headset_read_async(s32 handle, s32 direction, void *data, s32 *size)
{
    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011E718(headset_async_read_buffer_text);
        return 0x80000004;
    }
    if (!size || *size > headset_transfer_limit) {
        func_0011E718(headset_async_read_size_text);
        return 0x80000004;
    }
    if (sce_sif_check_stat_rpc(headset_rpc_client)) {
        func_0011E718(headset_read_busy_text);
        return 0x80000008;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    headset_rpc_buffer->payload.size = *size;
    headset_rpc_buffer->direction = direction;
    headset_pending_event.data = data;
    headset_pending_event.out = size;
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    /* The nonblocking call keeps the output pointers until completion. */
    if (sce_sif_call_rpc(headset_rpc_client, 8, 1, headset_rpc_buffer, 48,
                      headset_rpc_buffer, ((*size + 63) >> 4) << 4, headset_finish_read, &headset_pending_event)) {
        *size = 0;
        func_0011E718(headset_async_read_error_text);
        return 0x80000000;
    }
    return 0;
}
/* localdecomp:end headset_read_async */

extern void headset_finish_write(VoiceEvent *);
extern void *func_0011D380(void *, const void *, u32);
extern const char headset_async_write_buffer_text[];
extern const char headset_async_write_size_text[];
extern const char headset_write_busy_text[];
extern const char headset_async_write_error_text[];

/* localdecomp:start headset_write_async */
/* headset_write_async: Copy size bytes from data and start a write to handle in direction.
 * Completion updates size and unlocks the buffer. Return 0 or an error. */
s32 headset_write_async(s32 handle, s32 direction, void *data, s32 *size)
{
    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011E718(headset_async_write_buffer_text);
        return 0x80000004;
    }
    if (!size || *size > headset_transfer_limit) {
        func_0011E718(headset_async_write_size_text);
        return 0x80000004;
    }
    if (sce_sif_check_stat_rpc(headset_rpc_client)) {
        func_0011E718(headset_write_busy_text);
        return 0x80000008;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    headset_rpc_buffer->payload.size = *size;
    headset_rpc_buffer->direction = direction;
    headset_pending_event.data = data;
    headset_pending_event.out = size;
    func_0011D380((u8 *)headset_rpc_buffer + 48, data, headset_rpc_buffer->payload.size);
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    if (sce_sif_call_rpc(headset_rpc_client, 9, 1, headset_rpc_buffer, ((*size + 63) >> 4) << 4,
                      headset_rpc_buffer, 48, headset_finish_write, &headset_pending_event)) {
        *size = 0;
        func_0011E718(headset_async_write_error_text);
        return 0x80000000;
    }
    return 0;
}
/* localdecomp:end headset_write_async */

LINKER_REMNANT("asm/mp_core/remnants", func_0018F230);

extern s32 headset_rpc_semaphore;
extern s32 *headset_change_word;
extern const char headset_missing_state_text[];
extern s32 func_0011E718(const char *, ...);

/* localdecomp:start headset_take_changes */
/* headset_take_changes: Read and clear the uncached device change word. Store it in state and
 * return 0 or an error. */
s32 headset_take_changes(s32 *state)
{
    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    if (!state) {
        func_0011E718(headset_missing_state_text);
        return 0x80000004;
    }
    *state = *headset_change_word;
    *headset_change_word = 0;
    return 0;
}
/* localdecomp:end headset_take_changes */

extern VoiceRpc *headset_rpc_buffer;

extern u8 headset_rpc_client[];
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern const char headset_missing_info_text[];
extern const char headset_query_error_text[];

/* localdecomp:start headset_get_device_info */
/* headset_get_device_info: Query device with command 1 and copy its descriptor into info. Return
 * the server status or an error. */
s32 headset_get_device_info(s32 device, void *info)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    if (!info) {
        func_0011E718(headset_missing_info_text);
        return 0x80000004;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->device = device;
    if (sce_sif_call_rpc(headset_rpc_client, 1, 0, headset_rpc_buffer, 32, headset_rpc_buffer, 0x170, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        *(VoiceDeviceInfo *)info = headset_rpc_buffer->payload.info;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    func_0011E718(headset_query_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_get_device_info */

extern const char headset_close_error_text[];

/* localdecomp:start headset_close_stream */
/* headset_close_stream: Close stream handle with command 3. Return the device status or an RPC
 * error. */
s32 headset_close_stream(s32 handle)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    if (sce_sif_call_rpc(headset_rpc_client, 3, 0, headset_rpc_buffer, 32, headset_rpc_buffer, 32, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    func_0011E718(headset_close_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_close_stream */

extern const char headset_capture_error_text[];

/* localdecomp:start headset_start_capture */
/* headset_start_capture: Start capture on handle with command 4 so the game can read input.
 * Return status or an error. */
s32 headset_start_capture(s32 handle)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    if (sce_sif_call_rpc(headset_rpc_client, 4, 0, headset_rpc_buffer, 32, headset_rpc_buffer, 32, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    func_0011E718(headset_capture_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_start_capture */

/* localdecomp:start headset_stop_capture */
/* headset_stop_capture: Stop capture on handle with command 5. Return status or an error. */
s32 headset_stop_capture(s32 handle)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    if (sce_sif_call_rpc(headset_rpc_client, 5, 0, headset_rpc_buffer, 32, headset_rpc_buffer, 32, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    func_0011E718(headset_capture_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_stop_capture */

extern const char headset_playback_error_text[];

/* localdecomp:start headset_start_playback */
/* headset_start_playback: Start output on handle with command 6 before writing samples. Return
 * status or an error. */
s32 headset_start_playback(s32 handle)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    if (sce_sif_call_rpc(headset_rpc_client, 6, 0, headset_rpc_buffer, 32, headset_rpc_buffer, 32, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    func_0011E718(headset_playback_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_start_playback */

extern const char headset_control_error_text[];

/* localdecomp:start headset_stop_playback */
/* headset_stop_playback: Stop output on handle with command 7 before closing the stream. Return
 * status or an error. */
s32 headset_stop_playback(s32 handle)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    if (sce_sif_call_rpc(headset_rpc_client, 7, 0, headset_rpc_buffer, 32, headset_rpc_buffer, 32, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    func_0011E718(headset_control_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_stop_playback */

LINKER_REMNANT("asm/mp_core/remnants", func_0018F850);

extern VoiceRpc *headset_rpc_buffer;
extern s32 headset_rpc_semaphore;
extern u8 headset_rpc_client[];
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);
extern s32 func_0011E718(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern const char headset_control_error_text[];

/* localdecomp:start headset_set_level_13 */
/* headset_set_level_13: Send level for channel on handle with command 13. The game uses 94 at
 * open. Return status or an error. */
s32 headset_set_level_13(s32 handle, u8 channel, u8 level)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    headset_rpc_buffer->channel = channel;
    headset_rpc_buffer->level = level;
    if (sce_sif_call_rpc(headset_rpc_client, 13, 0, headset_rpc_buffer, 32, headset_rpc_buffer, 32, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    func_0011E718(headset_control_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_set_level_13 */

/* localdecomp:start headset_set_level_14 */
/* headset_set_level_14: Send level for channel on handle with command 14. The game uses 21 at
 * open. Return status or an error. */
s32 headset_set_level_14(s32 handle, u8 channel, u8 level)
{
    s32 result;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    func_001262A0(headset_rpc_semaphore);
    headset_rpc_buffer->handle = handle;
    headset_rpc_buffer->channel = channel;
    headset_rpc_buffer->level = level;
    if (sce_sif_call_rpc(headset_rpc_client, 14, 0, headset_rpc_buffer, 32, headset_rpc_buffer, 32, 0, 0) == 0) {
        result = headset_rpc_buffer->result;
        func_00126280(headset_rpc_semaphore);
        return result;
    }
    func_0011E718(headset_control_error_text);
    func_00126280(headset_rpc_semaphore);
    return 0x80000000;
}
/* localdecomp:end headset_set_level_14 */

extern s32 headset_async_status;
extern s32 sce_sif_check_stat_rpc(void *);

/* localdecomp:start headset_sync */
/* headset_sync: Wait for completion when mode is zero or poll once otherwise. Return busy status
 * or an initialization error and optionally write result when complete. */
s32 headset_sync(s32 mode, s32 *result)
{
    s32 busy;

    if (headset_rpc_semaphore == -1) {
        return 0x8000000A;
    }
    /* Zero waits for completion. A nonzero mode polls once. */
    if (!mode) {
        while (sce_sif_check_stat_rpc(headset_rpc_client)) {
        }
        if (result) {
            *result = headset_async_status;
        }
        return 0;
    }
    busy = sce_sif_check_stat_rpc(headset_rpc_client);
    if (!busy && result) {
        *result = headset_async_status;
    }
    return busy;
}
/* localdecomp:end headset_sync */

extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00126290(s32);

/* localdecomp:start headset_finish_read */
/* headset_finish_read: Copy the returned payload into the buffer saved in event. Report the byte
 * count and status and release the transfer semaphore. */
void headset_finish_read(VoiceEvent *event)
{
    func_0011D380(event->data, (u8 *)headset_rpc_buffer + 48, headset_rpc_buffer->payload.size);
    *event->out = headset_rpc_buffer->payload.size;
    event->status = headset_rpc_buffer->result;
    func_00126290(headset_rpc_semaphore);
}
/* localdecomp:end headset_finish_read */

extern VoiceRpc *headset_rpc_buffer;
extern s32 headset_rpc_semaphore;
extern s32 func_00126290(s32);

/* localdecomp:start headset_finish_write */
/* headset_finish_write: Report the accepted byte count and status through event and release the
 * transfer semaphore. */
void headset_finish_write(VoiceEvent *event) {
    *event->out = headset_rpc_buffer->payload.size;
    event->status = headset_rpc_buffer->result;
    func_00126290(headset_rpc_semaphore);
}
/* localdecomp:end headset_finish_write */
