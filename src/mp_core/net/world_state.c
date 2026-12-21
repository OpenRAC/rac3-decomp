#include "structs/mp_voice_rpc.h"
#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_world_reporting_enabled(void);
extern s32 net_session_is_open(void);
extern s32 net_can_report_players(void);
extern s32 net_poll_dme(void);
extern s32 net_init_headset(void);
extern s32 net_close_headset(void);
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    u8 active;
    u8 defaultOption;
    u8 pad02[0x10];
    u8 flag12;
    u8 flag13;
    u8 flag14;
    u8 flag15;
    u8 flag16;
    u8 pad17;
    s32 optionWord18;
    s32 optionWord1C;
    u8 reportWorld;
    u8 sessionOpen;
    u8 pad22;
    u8 option;
    char names[4][32];
    s32 selection;
    u8 selectionFlag;
    u8 pada9[0xbc - 0xa9];
    s32 worldId;
    u8 padc0[4];
    s32 worldStatus;
    u8 padc8[0x168 - 0xc8];
    u8 flag168;
    u8 pad169[0x17a - 0x169];
    s16 minPlayers;
    s16 maxPlayers;
    s16 limit17E;
    s16 limit180;
    u8 pad182[6];
} DmeState;
extern DmeState net_world_state;
extern u8 net_world_default_option[];
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 net_initialize_world_state(s16 minPlayers, s16 maxPlayers, s32 option);
extern u8 net_session_open_flag[];
extern MpNetworkState mp_network_state;
extern s32 dme_update(void);
extern u8 net_world_reporting_flag[];
extern s32 net_headset_handle;
extern s32 mp_headset_init(VoiceAlloc allocate, VoiceFree release);

extern s32 net_headset_change;
extern u8 net_headset_info[];
extern s32 headset_close_stream(s32 handle);
extern s32 headset_get_device_info(s32 device, void *info);
extern s32 headset_open_stream(s32 device, VoiceStreamConfig *config, s32 *handle);
extern s32 headset_set_level_13(s32 handle, u8 channel, u8 level);
extern s32 headset_set_level_14(s32 handle, u8 channel, u8 level);
extern s32 headset_sync(s32 target, s32 *status);
extern s32 net_open_headset(void);
extern s32 headset_take_changes(s32 *state);
extern u8 net_headset_present[];
extern s32 net_capture_running;
extern s32 headset_stop_capture(s32 handle);
extern s32 net_playback_running;
extern s32 headset_start_playback(s32 handle);
extern void net_stop_capture(void);
extern s32 headset_stop_playback(s32 handle);
extern s32 net_capture_bytes;
extern s32 headset_read(s32 handle, s32 channels, void *data, s32 *size);
extern s32 net_playback_bytes;
extern s32 net_start_playback(void);
extern s32 headset_write(s32 handle, s32 channels, void *data, s32 *size);
extern s32 voice_transfer_bytes[2];
extern s32 voice_output_bytes[] __attribute__((section(".sdata")));
extern s32 headset_read_async(s32 handle, s32 direction, void *data, s32 *size);
extern s32 headset_write_async(s32 handle, s32 direction, void *data, s32 *size);
extern s32 voice_playback_microseconds;
extern s32 voice_playback_write;
extern s32 voice_playback_read;

/* localdecomp:start net_initialize_world_state */
/* net_initialize_world_state: Clear world state and the four names, set minPlayers, maxPlayers
 * and option, and use -1 for unset IDs. Return 1. */
s32 net_initialize_world_state(s16 minPlayers, s16 maxPlayers, s32 option) {
    DmeState *state = &net_world_state;

    func_0011D534(state, 0, sizeof(*state));
    state->defaultOption = net_world_default_option[0];
    state->flag12 = 0;
    state->flag13 = 0;
    state->flag14 = 0;
    state->flag15 = 0;
    state->flag16 = 0;
    state->reportWorld = 0;
    state->sessionOpen = 0;
    state->optionWord18 = 0;
    state->optionWord1C = 0;
    state->option = option;
    state->names[0][0] = 0;
    state->names[1][0] = 0;
    state->names[2][0] = 0;
    state->names[3][0] = 0;
    state->selection = -1;
    state->selectionFlag = 0;
    state->worldId = -1;
    state->worldStatus = 0;
    state->flag168 = 0;
    state->minPlayers = minPlayers;
    state->maxPlayers = maxPlayers;
    state->limit17E = 0;
    state->limit180 = 0;
    return 1;
}
/* localdecomp:end net_initialize_world_state */

/* localdecomp:start net_setup_world */
/* net_setup_world: Initialize a one-to-eight player world with option. Return 0. The active flag
 * is set only on a zero result from the initializer, which currently returns 1. */
s32 net_setup_world(s32 option) {
    if (net_initialize_world_state(1, 8, option) == 0) {
        net_world_state.active = 1;
    }
    return 0;
}
/* localdecomp:end net_setup_world */

/* localdecomp:start net_can_report_players */
/* net_can_report_players: Return the session flag tested before the frame update sends player
 * statistics. */
s32 net_can_report_players(void) {
    return net_session_open_flag[0];
}
/* localdecomp:end net_can_report_players */

/* localdecomp:start net_world_shutdown_stub */
/* net_world_shutdown_stub: Return 0 without changing state when the lobby shuts down its world
 * services. */
s32 net_world_shutdown_stub(void) {
    return 0;
}
/* localdecomp:end net_world_shutdown_stub */

/* localdecomp:start net_poll_dme */
/* net_poll_dme: Run the DME update and store its result in the network session. Return 0 on
 * success or -12 on failure. */
s32 net_poll_dme(void) {
    MpNetworkState *net = &mp_network_state;

    net->updateStatus = dme_update() ? -12 : 0;
    return net->updateStatus;
}
/* localdecomp:end net_poll_dme */

/* localdecomp:start net_mark_session_open */
/* net_mark_session_open: Set the session flag after the lobby connects. Return 0. */
s32 net_mark_session_open(void) {
    net_session_open_flag[0] = 1;
    return 0;
}
/* localdecomp:end net_mark_session_open */

/* localdecomp:start net_mark_session_closed */
/* net_mark_session_closed: Clear the session flag on logout. Return 0. */
s32 net_mark_session_closed(void) {
    net_session_open_flag[0] = 0;
    return 0;
}
/* localdecomp:end net_mark_session_closed */

/* localdecomp:start net_world_reporting_enabled */
/* net_world_reporting_enabled: Return the flag that enables world reports and the local host
 * connection path. */
s32 net_world_reporting_enabled(void) {
    return net_world_reporting_flag[0];
}
/* localdecomp:end net_world_reporting_enabled */

/* localdecomp:start net_set_world_reporting */
/* net_set_world_reporting: Store enabled when creating or leaving a game to control world
 * reports. */
void net_set_world_reporting(u8 enabled) {
    net_world_reporting_flag[0] = enabled;
}
/* localdecomp:end net_set_world_reporting */

/* localdecomp:start net_session_is_open */
/* net_session_is_open: Return the open session flag used to select the Medius and DME update
 * paths. */
s32 net_session_is_open(void) {
    return net_session_open_flag[0];
}
/* localdecomp:end net_session_is_open */

/* localdecomp:start net_init_headset */
/* net_init_headset: Invalidate the stream handle and initialize headset RPC with the default
 * allocator. Return 0. */
s32 net_init_headset(void) {
    net_headset_handle = -1;
    mp_headset_init(0, 0);
    return 0;
}
/* localdecomp:end net_init_headset */

/* localdecomp:start net_open_headset */
/* net_open_headset: Replace any previous stream with device zero. Set both directions to mono
 * 16-bit audio at 8 kHz and apply the two level settings. Return 0 or 1 on failure. */
s32 net_open_headset(void) {
    VoiceStreamConfig config;

    if (net_headset_handle != -1) {
        headset_close_stream(net_headset_handle);
        net_headset_handle = -1;
    }

    net_headset_change = 2;
    if (headset_get_device_info(0, net_headset_info)) {
        return 1;
    }

    /* Enable capture and playback on the same handle. */
    config.mode = 3;
    config.output.channels = 1;
    config.output.bits = 16;
    config.output.rate = 8000;
    config.output.bufferSize = 2000;
    config.input.channels = 1;
    config.input.bits = 16;
    config.input.rate = 8000;
    config.input.bufferSize = 2000;
    if (headset_open_stream(0, &config, &net_headset_handle)) {
        return 1;
    }
    headset_set_level_13(net_headset_handle, 0, 94);
    headset_set_level_14(net_headset_handle, 0, 21);
    return 0;
}
/* localdecomp:end net_open_headset */

/* localdecomp:start net_poll_headset */
/* net_poll_headset: Skip a busy transfer. Reopen on device change 1 and collect the next change
 * word. Return the transfer or reopen status. */
s32 net_poll_headset(void) {
    s32 status = 0;

    if (headset_sync(1, &status) == 1) {
        return 0;
    }
    if (net_headset_change == 1) {
        status = net_open_headset();
    }
    headset_take_changes(&net_headset_change);
    return status;
}
/* localdecomp:end net_poll_headset */

/* localdecomp:start net_has_headset */
/* net_has_headset: Record and return whether the current headset stream has a valid handle. */
s32 net_has_headset(void) {
    s32 active = net_headset_handle != -1;

    net_headset_present[0] = active;
    return active;
}
/* localdecomp:end net_has_headset */

extern s32 headset_start_capture(s32 handle);

/* localdecomp:start net_start_capture */
/* net_start_capture: Start microphone capture if needed. Write 1 to ready only on a new start.
 * Return 0 if running or 1 on failure. */
s32 net_start_capture(s32 *ready) {
    *ready = 0;
    if (net_headset_handle == -1) {
        return 1;
    }
    if (net_capture_running == 1) {
        /* FAKEMATCH: dead branch, both arms return 0; it loads D_002416B8 where retail does (permuter find) */
        if (net_headset_handle || ready) {
            return 0;
        } else {
            return 0;
        }
    }
    if (headset_start_capture(net_headset_handle) == 0) {
        net_capture_running = *ready = 1;
        return 0;
    }
    return 1;
}
/* localdecomp:end net_start_capture */

/* localdecomp:start net_stop_capture */
/* net_stop_capture: Stop active microphone capture and clear the running flag when the stream is
 * open. */
void net_stop_capture(void) {
    if (net_capture_running == 1 && net_headset_handle != -1) {
        headset_stop_capture(net_headset_handle);
        net_capture_running = 0;
    }
}
/* localdecomp:end net_stop_capture */

/* localdecomp:start net_start_playback */
/* net_start_playback: Start headset playback once. Return 0 on success or the high error bit if
 * the stream is missing or the command fails. */
s32 net_start_playback(void) {
    if (net_headset_handle == -1) {
        return 0x80000000;
    }
    if (net_playback_running != 1) {
        if (headset_start_playback(net_headset_handle)) {
            return 0x80000000;
        }
        net_playback_running = 1;
    }
    return 0;
}
/* localdecomp:end net_start_playback */

/* localdecomp:start net_close_headset */
/* net_close_headset: Stop capture and playback and invalidate the open stream handle. Return 0. */
s32 net_close_headset(void) {
    if (net_headset_handle != -1) {
        net_stop_capture();
        if (net_playback_running == 1) {
            headset_stop_playback(net_headset_handle);
            net_playback_running = 0;
        }
        headset_close_stream(net_headset_handle);
        net_headset_handle = -1;
    }
    return 0;
}
/* localdecomp:end net_close_headset */

LINKER_REMNANT("asm/mp_core/remnants", func_0019BA88);

/* localdecomp:start net_read_voice_pcm */
/* net_read_voice_pcm: Read up to size bytes into data during capture. Return the saved byte
 * count, zero on read error or the previous count when no read runs. */
s32 net_read_voice_pcm(void *data, s32 size) {
    if (net_capture_running == 1 && size > 0 && data != 0) {
        net_capture_bytes = size;
        if (headset_read(net_headset_handle, 1, data, &net_capture_bytes)) {
            net_capture_bytes = 0;
        }
    }
    return net_capture_bytes;
}
/* localdecomp:end net_read_voice_pcm */

/* localdecomp:start net_write_voice_pcm */
/* net_write_voice_pcm: Start playback if necessary and submit size bytes from data. Return the
 * transfer count or 0 if playback is inactive. */
s32 net_write_voice_pcm(void *data, s32 size) {
    s32 bytesWritten = 0;

    if (net_playback_running == 0) {
        net_start_playback();
    }
    if (net_playback_running == 1) {
        net_playback_bytes = size;
        headset_write(net_headset_handle, 1, data, &net_playback_bytes);
        bytesWritten = net_playback_bytes;
    }
    return bytesWritten;
}
/* localdecomp:end net_write_voice_pcm */

/* localdecomp:start net_start_voice_transfer */
/* net_start_voice_transfer: Submit size bytes at data for asynchronous input in direction 0 or
 * output in direction 1. Return 1 if submitted or 0 on error. */
s32 net_start_voice_transfer(s32 direction, void *data, s32 size) {
    voice_transfer_bytes[direction] = size;
    if (direction == 0) {
        if (headset_read_async(net_headset_handle, 0, data, &voice_transfer_bytes[0]) < 0) {
            return 0;
        }
    } else if (direction == 1) {
        if (headset_write_async(net_headset_handle, 1, data, voice_output_bytes) < 0) {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end net_start_voice_transfer */

/* localdecomp:start net_voice_transfer_direction */
/* net_voice_transfer_direction: Return 1 for pending playback below 100 ms of queued audio.
 * Otherwise select capture with 0. */
s32 net_voice_transfer_direction(void) {
    if (voice_playback_microseconds < 100000 && voice_playback_write != voice_playback_read) {
        return 1;
    }
    return 0;
}
/* localdecomp:end net_voice_transfer_direction */
