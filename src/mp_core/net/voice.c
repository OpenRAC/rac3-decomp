#include "common.h"
#include "structs/mp_net_voice.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_configure_voice();
extern void voice_before_network_poll(void);
extern void voice_after_network_poll(void);
extern void net_update_voice(void);
extern void net_stop_voice_timer(void);
extern s32 net_create_voice_thread(void);
extern void net_destroy_voice_thread(void);
extern s32 dme_register_app_handler(s32 *id, s32 (*receive)(void *connection, s32 index, s32 client, void *payload));
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

#include "cpu.h"

/* The interrupt callback receives the thread ID followed by its alarm state.
 * The alarm decrements remaining, which shutdown polls before deleting the thread. */
typedef struct {
    s32 remaining;
    s32 wakeups;
    s32 alarm;
    s32 enabled;
} AlarmState;

typedef struct {
    s32 thread;
    AlarmState alarmState;
} VoiceTimer;

typedef struct {
    s32 status;
    void (*entry)(void *);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    u8 pad18[8];
    u32 options;
    u8 pad24[12];
} ThreadParam;

extern u8 voice_worker_stack[0x800];
extern VoiceBlock voice_playback_blocks[16];
extern VoiceFrame voice_capture_frames[8];
extern VoiceBlock voice_mix_block;
extern s32 voice_decoder_by_client[8];
extern s32 voice_muted_by_client[8];
extern s32 voice_transfer_result[] __attribute__((section(".sdata")));
extern s32 voice_worker_id;
extern AlarmState voice_alarm_state[] __attribute__((section(".sdata")));
extern s32 voice_playback_microseconds;
extern s32 net_vblanks;
/* The second transfer count also has its own linker symbol. */
extern s32 voice_transfer_bytes[2];
extern s32 voice_output_bytes[] __attribute__((section(".sdata")));
extern s32 voice_vblank_id;
extern s32 voice_periodic_six;
extern s32 voice_periodic_eight[] __attribute__((section(".sdata")));
extern s32 voice_timer_installed;
extern s32 voice_worker_running;
extern s32 voice_playback_remaining;
extern s32 voice_playback_read;
extern s32 voice_playback_write;
extern s32 voice_capture_remaining;
extern s32 voice_capture_read;
extern s32 voice_capture_write;
extern s32 voice_output_direction;
extern s32 voice_mix_frames_left[] __attribute__((section(".sdata")));
extern u8 mp_global_pointer[] __attribute__((section(".sdata")));

extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 func_00125F50_0019BEB8(s32 cause, s32 (*handler)(s32, VoiceTimer *), s32 next, void *arg);
extern s32 func_00125F60(s32 cause, s32 handler);
extern s32 func_00126060(ThreadParam *thread);
extern s32 func_00126070(s32 thread);
extern s32 func_001260B0(s32 thread);
extern s32 func_00126180(void);
extern s32 func_00126D00(s32 cause);
extern s32 func_00126D68(s32 cause);
extern s32 func_00127068(s32 thread);
extern s32 thread_start_clean(s32 thread, void *arg);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 timer_ticks_from_time(s32 high, s32 low);
extern s32 alarm_schedule_interrupt(s32 ticks, s32 (*handler)(s32, s32, s32, VoiceTimer *), VoiceTimer *timer);
extern s32 headset_sync(s32 target, s32 *status);
extern s32 net_has_headset(void);
extern s32 net_start_voice_transfer(s32 direction, void *data, s32 size);
extern s32 net_voice_transfer_direction(void);
extern s32 net_voice_alarm_handler(s32 alarm, s32 time, s32 scheduled, VoiceTimer *timer);
extern void net_service_voice_io(void);
extern void voice_clear_decoder_queues(void);

/* localdecomp:start net_vblank_handler */
/* net_vblank_handler: Advance the network frame counter and consume 20 ms of queued audio. Arm
 * the first voice alarm when timer is enabled. Return 0. cause is unused. */
s32 net_vblank_handler(s32 cause, VoiceTimer *timer) {
    /* The PAL vblank advances the playback clock by 20 ms. */
    if ((net_vblanks & 7) == 0) {
        voice_periodic_six = 6;
        voice_periodic_eight[0] = 8;
        voice_output_direction = 1;
    }
    net_vblanks++;
    voice_playback_microseconds -= 20000;
    if (voice_playback_microseconds < 0) {
        voice_playback_microseconds = 0;
    }

    if (timer->alarmState.enabled) {
        timer->alarmState.remaining = timer->alarmState.wakeups - 1;
        timer->alarmState.alarm = alarm_schedule_interrupt(0, net_voice_alarm_handler, timer);
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end net_vblank_handler */

/* localdecomp:start net_voice_thread */
/* net_voice_thread: Sleep until an alarm wakes the voice worker, then service a headset transfer.
 * Repeat indefinitely. threadArg is unused. */
void net_voice_thread(void *threadArg) {
    for (;;) {
        func_00126180();
        net_service_voice_io();
    }
}
/* localdecomp:end net_voice_thread */

/* localdecomp:start net_voice_alarm_handler */
/* net_voice_alarm_handler: Wake the worker in timer and schedule the remaining wakeups for this
 * frame. Return 0. The alarm ID and timing arguments are unused. */
s32 net_voice_alarm_handler(s32 alarm, s32 time, s32 scheduled, VoiceTimer *timer) {
    if (timer->alarmState.enabled) {
        func_00127068(timer->thread);
        if (timer->alarmState.remaining) {
            timer->alarmState.remaining--;
            timer->alarmState.alarm =
                /* Space wakeups across 16666 microseconds even though the playback counter uses 20 ms. */
                alarm_schedule_interrupt(timer_ticks_from_time(0, 16666 / timer->alarmState.wakeups),
                              net_voice_alarm_handler, timer);
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end net_voice_alarm_handler */

/* localdecomp:start voice_reserve_playback_block */
/* voice_reserve_playback_block: Return the next block for six mixed frames and advance the
 * producer in the 16-block ring. */
VoiceBlock *voice_reserve_playback_block(void) {
    VoiceBlock *block = &voice_playback_blocks[voice_playback_write];
    s32 nextWrite = voice_playback_write + 1;

    voice_playback_write = nextWrite < 0 ? 16 : (nextWrite == 16 ? 0 : nextWrite);
    return block;
}
/* localdecomp:end voice_reserve_playback_block */

/* localdecomp:start voice_take_capture_frame */
/* voice_take_capture_frame: Return the next 320-byte microphone frame and advance the reader in
 * the eight-frame ring. Return null when empty. */
VoiceFrame *voice_take_capture_frame(void) {
    VoiceFrame *frame = 0;

    if (voice_capture_read != voice_capture_write) {
        s32 nextRead = voice_capture_read + 1;

        frame = &voice_capture_frames[voice_capture_read];
        voice_capture_read = nextRead < 0 ? 8 : (nextRead == 8 ? 0 : nextRead);
    }
    return frame;
}
/* localdecomp:end voice_take_capture_frame */

/* localdecomp:start voice_reset_stream_buffers */
/* voice_reset_stream_buffers: Unassign the eight clients, clear decoder queues and reset the
 * capture and playback rings, transfer sizes and mix block. */
void voice_reset_stream_buffers(void) {
    s32 index;

    for (index = 0; index < 8; index++) {
        voice_decoder_by_client[index] = -1;
    }
    voice_clear_decoder_queues();
    func_0011D534(&voice_mix_block, 0, sizeof(VoiceBlock));
    voice_mix_frames_left[0] = 6;
    voice_capture_read = 0;
    voice_capture_write = 0;
    voice_playback_read = 0;
    voice_playback_write = 0;
    for (index = 0; index < 16; index++) {
        func_0011D534(&voice_playback_blocks[index], 0, sizeof(VoiceBlock));
    }
    voice_capture_remaining = sizeof(VoiceFrame);
    voice_playback_remaining = sizeof(VoiceBlock);
    voice_transfer_bytes[0] = 0;
    voice_output_bytes[0] = 0;
}
/* localdecomp:end voice_reset_stream_buffers */

/* localdecomp:start net_start_voice_timer */
/* net_start_voice_timer: Reset the voice buffers and install the vertical blank handler. A
 * nonzero wakeups count enables that many worker alarms per frame. */
void net_start_voice_timer(s32 wakeups) {
    voice_reset_stream_buffers();
    if (wakeups) {
        voice_alarm_state[0].wakeups = wakeups;
        voice_alarm_state[0].enabled = 1;
    }
    voice_vblank_id = func_00125F50_0019BEB8(2, net_vblank_handler, -1, &voice_worker_id);
    func_00126D68(2);
    voice_timer_installed = 1;
}
/* localdecomp:end net_start_voice_timer */

/* localdecomp:start net_stop_voice_timer */
/* net_stop_voice_timer: Remove the vertical blank handler and wait for pending alarms before
 * clearing the timer and handler ID. */
void net_stop_voice_timer(void) {
    volatile s32 *remainingAlarms;

    if (voice_timer_installed) {
        if (func_00126D00(2) == 1) {
            func_00125F60(2, voice_vblank_id);
        }
        func_0012CD60();
        func_0012CDB0();
        if (voice_alarm_state[0].enabled) {
            func_0012CD60();
            remainingAlarms = &voice_alarm_state[0].remaining;
            func_0012CDB0();
            if (*remainingAlarms) {
                while (*remainingAlarms) {
                }
            }
            voice_alarm_state[0].wakeups = 0;
            voice_alarm_state[0].remaining = 0;
            voice_alarm_state[0].alarm = 0;
            voice_alarm_state[0].enabled = 0;
        }
        voice_timer_installed = 0;
        voice_vblank_id = -1;
    }
}
/* localdecomp:end net_stop_voice_timer */

/* localdecomp:start net_create_voice_thread */
/* net_create_voice_thread: Start the priority 1 audio worker once and clear all eight mute flags.
 * Return 1 if running or 0 when creation fails. */
s32 net_create_voice_thread(void) {
    ThreadParam threadConfig;
    s32 client;

    if (!voice_worker_running) {
        func_0011D534(voice_worker_stack, 0, sizeof(voice_worker_stack));
        threadConfig.entry = net_voice_thread;
        threadConfig.stackSize = sizeof(voice_worker_stack);
        threadConfig.stack = voice_worker_stack;
        threadConfig.gp = mp_global_pointer;
        threadConfig.priority = 1;
        threadConfig.options = 0;
        voice_worker_id = func_00126060(&threadConfig);
        if (voice_worker_id == -1) {
            return 0;
        }
        thread_start_clean(voice_worker_id, 0);
        for (client = 0; client < 8; client++) {
            voice_muted_by_client[client] = 0;
        }
        voice_worker_running = 1;
    }
    return 1;
}
/* localdecomp:end net_create_voice_thread */

/* localdecomp:start net_destroy_voice_thread */
/* net_destroy_voice_thread: Wait for the last alarm, terminate and delete the voice worker and
 * invalidate its ID. */
void net_destroy_voice_thread(void) {
    volatile s32 *remainingAlarms;

    if (voice_worker_running) {
        func_0012CD60();
        remainingAlarms = &voice_alarm_state[0].remaining;
        func_0012CDB0();
        if (*remainingAlarms) {
            while (*remainingAlarms) {
            }
        }
        func_001260B0(voice_worker_id);
        func_00126070(voice_worker_id);
        voice_worker_running = 0;
        voice_worker_id = -1;
    }
}
/* localdecomp:end net_destroy_voice_thread */

/* localdecomp:start net_service_voice_io */
/* net_service_voice_io: Poll for completion and start the next microphone or playback transfer.
 * Advance the corresponding ring only when a full frame or block has transferred. */
void net_service_voice_io(void) {
    s32 direction;
    void *data;
    s32 size;
    s32 nextCapture, nextPlayback;
    s32 capturedBytes, playedBytes;

    if (!net_has_headset()) {
        return;
    }
    if (headset_sync(1, voice_transfer_result) == 1) {
        return;
    }
    direction = net_voice_transfer_direction();
    if (direction == -1) {
        return;
    }

    /* Capture advances before the transfer. Playback still uses the current block. */
    /* Input fills one 320-byte frame. Output drains a six-frame block. */
    if (direction == 0) {
        capturedBytes = voice_transfer_bytes[0];
        voice_transfer_bytes[0] = 0;
        voice_capture_remaining -= capturedBytes;
        if (voice_capture_remaining == 0) {
            nextCapture = voice_capture_write + 1;
            voice_capture_write = nextCapture < 0 ? 8 : (nextCapture == 8 ? 0 : nextCapture);
            voice_capture_remaining = sizeof(VoiceFrame);
        }
        data = &voice_capture_frames[voice_capture_write];
        size = voice_capture_remaining;
    } else {
        data = &voice_playback_blocks[voice_playback_read];
        playedBytes = voice_transfer_bytes[voice_output_direction];
        voice_transfer_bytes[voice_output_direction] = 0;
        voice_playback_remaining -= playedBytes;
        if (voice_playback_remaining == 0) {
            nextPlayback = voice_playback_read + 1;
            voice_playback_read = nextPlayback < 0 ? 16 : (nextPlayback == 16 ? 0 : nextPlayback);
            voice_playback_remaining = sizeof(VoiceBlock);
        }
        size = voice_playback_remaining;
    }

    net_start_voice_transfer(direction, data, size);
    if (direction == 1) {
        /* Each 160-sample frame represents 20 ms at 8 kHz. */
        voice_playback_microseconds += (size / 320) * 20000;
    }
}
/* localdecomp:end net_service_voice_io */

LINKER_REMNANT("asm/mp_core/remnants", func_0019C2B8);

typedef struct {
    u8 pad00[4];
    void *connection;
    u8 pad08[0x120 - 8];
    s32 state;
    u8 pad124[0x168 - 0x124];
    u8 host;
    u8 pad169[3];
    s32 hostClient;
    u8 pad170[8];
    u8 resetPending;
} VoiceNetwork;

typedef struct {
    u8 pad00[0x19e];
    u8 talking;
} VoiceSettings;

typedef struct {
    s32 codec;
    s32 client;
    u8 *data;
    u32 size;
    u32 consumed;
} ReceivedVoice;

typedef struct {
    s32 codec;
    void *data;
    s32 capacity;
    s32 size;
} OutgoingVoice;

typedef struct {
    s32 version;
    s32 enabled;
    s32 mode;
    s32 streamOption;
    s32 codecOption;
    s32 inputChannels;
    s32 inputBits;
    s32 inputRate;
    s32 outputChannels;
    s32 outputBits;
    s32 outputRate;
    void (*send)(OutgoingVoice *);
    s32 callbackWord;
    void (*receive)(ReceivedVoice *);
} VoiceConfig;

typedef struct {
    s32 state;
    s32 received;
    s32 codec;
    s32 client;
    s32 duration;
    s32 stream;
} VoiceState;

extern VoiceNetwork mp_network_state;
extern VoiceBlock voice_mix_block;
extern VoiceState net_voice_state[] __attribute__((section(".sdata")));
/* The suffixed externs are the gp-relative accesses to the same words. */
extern s32 net_voice_state_0019C2C0;
extern s32 net_talking_channel[] __attribute__((section(".sdata")));
extern s32 voice_decoder_by_client[8];
extern s32 voice_muted_by_client[8];
/* Linker symbol for the first byte of the outgoing voice buffer. */
extern u8 voice_outgoing_packet;
extern s32 voice_stream_status[] __attribute__((section(".sdata")));
extern s32 voice_transmit_status[] __attribute__((section(".sdata")));
extern s32 voice_transmit_status_0019C2C0;
extern VoiceSettings *net_game_settings;
/* Updated by the vblank interrupt in func_0019BC10. */
extern volatile s32 voice_playback_microseconds_0019C2C0[] __attribute__((section(".sdata")));
extern volatile s32 net_vblanks_0019C2C0[] __attribute__((section(".sdata")));
extern s32 voice_update_count;
extern s32 voice_local_activity;
extern s32 voice_mix_frames_left_0019C2C0;
extern s32 net_voice_codec;
extern s32 voice_capture_started;
extern s32 voice_start_time;
extern s32 voice_current_time;
extern u8 voice_was_active;
extern s32 voice_last_mix_vblank;
extern s32 voice_outgoing_size;
extern s16 voice_frame_activity;

extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void dme_send_app(s32 kind, void *connection, s32 client, s32 channel, s32 size, void *payload);
extern s32 dme_get_local_time(s32 *time);
extern void dme_default_voice_config(VoiceConfig *config);
extern s32 dme_get_stream(void *connection, s32 stream, s32 *status);
extern s32 dme_stop_stream(void *connection, s32 codec);
extern s32 dme_get_voice_status(void *connection, s32 *status);
extern s32 net_poll_headset(void);
extern s32 net_has_headset(void);
extern s32 net_start_capture(s32 *started);
extern s32 net_read_voice_pcm(void *data, s32 size);
extern s32 net_write_voice_pcm(void *data, s32 size);
extern VoiceBlock *voice_reserve_playback_block(void);
extern VoiceFrame *voice_take_capture_frame(void);
extern void net_service_voice_io(void);
extern s32 voice_encode_capture_frame(s32 encoder, VoiceFrame *frame, u8 *dst, s16 *active);
extern s32 voice_mix_ready(void);
extern s32 voice_mix_network_frame(s32 decoder, u8 *frame);
extern s32 voice_queue_packet(s32 decoder, u8 *data);
extern s32 voice_find_free_decoder(void);
extern s32 voice_decoder_idle(s32 decoder);
extern void voice_tick_decoders(void);

/* localdecomp:start net_update_voice */
/* net_update_voice: Poll the headset and DME, advance capture state, mix remote packets and
 * retire drained decoders. Report headset availability to the host every 60 vertical blanks. */
void net_update_voice(void) {
    s32 captureActive;
    s32 client;

    net_voice_state[0].received = 0;
    voice_update_count++;
    net_poll_headset();
    dme_get_stream(mp_network_state.connection, net_voice_state[0].stream, voice_stream_status);
    dme_get_voice_status(mp_network_state.connection, voice_transmit_status);
    if (!voice_capture_started) {
        net_start_capture(&voice_capture_started);
    }
    if (voice_local_activity && voice_capture_started && net_has_headset()) {
        captureActive = 1;
    } else {
        captureActive = 0;
    }

    /* A new active period enters state 2. A second active update starts state 1. */
    if (!voice_was_active && captureActive) {
        if (!net_voice_state_0019C2C0 && voice_transmit_status_0019C2C0 == 1 && net_has_headset()) {
            net_voice_state_0019C2C0 = 2;
        }
    } else if (voice_was_active && captureActive) {
        if (voice_capture_started == 1 && net_voice_state_0019C2C0 == 2) {
            dme_get_local_time(&voice_start_time);
            net_voice_state_0019C2C0 = 1;
        }
    } else if (voice_was_active && !captureActive) {
        if (net_voice_state[0].state == 1) {
            dme_stop_stream(mp_network_state.connection, net_voice_state[0].codec);
            net_voice_state[0].duration = 0;
            net_voice_state_0019C2C0 = 0;
            voice_start_time = 0;
        } else if (net_voice_state[0].state == 2) {
            net_voice_state_0019C2C0 = 0;
            net_voice_state[0].duration = 0;
            voice_start_time = 0;
        }
    } else if (net_voice_state_0019C2C0) {
        net_voice_state[0].state = 0;
        net_voice_state[0].duration = 0;
        voice_start_time = 0;
    }

    dme_get_local_time(&voice_current_time);
    if (voice_update_count % 30 == 0 && net_voice_state[0].state == 1) {
        net_voice_state[0].duration++;
    }
    voice_was_active = captureActive;

    /* Mix once per vertical blank while less than 120 ms of audio is queued. */
    if (voice_last_mix_vblank != net_vblanks_0019C2C0[0] && voice_playback_microseconds_0019C2C0[0] < 120000 && voice_mix_ready()) {
        s32 framesToMix;
        u8 *frame = voice_mix_block.frame[6 - voice_mix_frames_left_0019C2C0];

        voice_last_mix_vblank = net_vblanks_0019C2C0[0];
        /* Decode one 320-byte frame per update and queue six at a time. */
        framesToMix = 1;
        while (framesToMix) {
            framesToMix--;
            voice_mix_network_frame(net_voice_codec, frame);
            if (--voice_mix_frames_left_0019C2C0 == 0) {
                goto queueBlock;
            }
        }
        goto voiceReady;
    queueBlock:
        {
            VoiceBlock *block = voice_reserve_playback_block();
            if (block) {
                *block = voice_mix_block;
                voice_mix_frames_left_0019C2C0 = 6;
            }
        }
    voiceReady:
        mp_network_state.resetPending = 1;
    }

    voice_tick_decoders();
    for (client = 0; client < 8; client++) {
        if (voice_decoder_by_client[client] != -1 && voice_decoder_idle(voice_decoder_by_client[client]) == 1) {
            voice_decoder_by_client[client] = -1;
        }
    }
    net_service_voice_io();

    /* Publish the talking flag once every 60 vblanks. */
    if (net_vblanks_0019C2C0[0] % 60 == 0) {
        s32 talking = net_has_headset();

        if (mp_network_state.host) {
            if (net_game_settings) {
                s32 mask = 1 << mp_network_state.hostClient;

                if (talking) {
                    net_game_settings->talking |= mask;
                } else {
                    net_game_settings->talking &= ~mask;
                }
            }
        } else {
            s32 payload = talking;

            dme_send_app(0x50, mp_network_state.connection, mp_network_state.hostClient,
                          net_talking_channel[0], sizeof(payload), &payload);
        }
    }
}
/* localdecomp:end net_update_voice */

/* localdecomp:start net_receive_voice */
/* net_receive_voice: Consume packet for playback. Assign codec 1 data to one of three decoder
 * queues unless the client is muted. Send other formats directly to the headset. Record bytes
 * consumed. */
void net_receive_voice(ReceivedVoice *packet) {
    u32 offset;
    u8 *data;
    s32 decoder;
    s32 client;

    /* PAL consumes the packet immediately when the stream is closed. */
    if (!net_has_headset()) {
        packet->consumed = packet->size;
        return;
    }
    if (!packet || !packet->size) {
        return;
    }

    if (packet->codec == 1) {
        offset = 0;
        data = packet->data;
        decoder = -1;
        if (voice_muted_by_client[packet->client]) {
            packet->consumed = packet->size;
            return;
        }

        /* An unassigned speaker needs a decoder from the shared pool. */
        if (voice_decoder_by_client[packet->client] != decoder) {
            decoder = voice_decoder_by_client[packet->client];
        } else {
            s32 freeDecoder = voice_find_free_decoder();

            /* Remove the old client mapping before assigning the free decoder. */
            if (freeDecoder != -1) {
                /* A recycled decoder can still be assigned to a previous speaker. */
                for (client = 0; client < 8; client++) {
                    if (voice_decoder_by_client[client] == freeDecoder) {
                        voice_decoder_by_client[client] = -1;
                    }
                }
                voice_decoder_by_client[packet->client] = freeDecoder;
                decoder = voice_decoder_by_client[packet->client];
            } else {
                packet->consumed = packet->size;
                return;
            }
        }
        while (offset < packet->size) {
            voice_queue_packet(decoder, data + offset);
            offset += 8;
        }
        packet->consumed = offset;
    } else {
        net_voice_state[0].received = 1;
        packet->consumed = net_write_voice_pcm(packet->data, packet->size);
        net_voice_state[0].client = packet->client;
    }
}
/* localdecomp:end net_receive_voice */

/* localdecomp:start net_send_voice */
/* net_send_voice: Fill packet with encoded microphone data or direct PCM once joined. Codec 1
 * accumulates four active eight-byte frames before publishing a payload. */
void net_send_voice(OutgoingVoice *packet) {
    void *payload;
    VoiceFrame *frame;
    s32 encodedBytes;

    if (!packet || mp_network_state.state < 10) {
        return;
    }
    packet->size = 0;
    packet->codec = net_voice_state[0].codec;
    if (packet->codec == 1) {
        payload = packet->data;
        frame = voice_take_capture_frame();
        if (frame) {
            encodedBytes = voice_encode_capture_frame(net_voice_codec, frame, &voice_outgoing_packet + voice_outgoing_size, &voice_frame_activity);
            voice_local_activity = voice_frame_activity;
            if (voice_local_activity) {
                voice_outgoing_size += encodedBytes;
            }
        }
        /* Keep the partial packet until four active frames have accumulated. */
        if (voice_outgoing_size < 32) {
            mp_network_state.resetPending = 1;
            return;
        }
        func_0011D380(payload, &voice_outgoing_packet, voice_outgoing_size);
        packet->size = voice_outgoing_size;
        mp_network_state.resetPending = 1;
        voice_outgoing_size = 0;
    } else {
        packet->size = net_read_voice_pcm(packet->data, packet->capacity);
    }
}
/* localdecomp:end net_send_voice */

/* localdecomp:start net_configure_voice */
/* net_configure_voice: Initialize config for duplex mono 16-bit audio at 8 kHz and install the
 * send and receive callbacks. */
void net_configure_voice(VoiceConfig *config) {
    dme_default_voice_config(config);
    config->streamOption = 4;
    config->mode = 3;
    config->receive = net_receive_voice;
    config->send = net_send_voice;
    config->codecOption = 1;
    config->enabled = 1;
    config->inputChannels = 1;
    config->inputBits = 16;
    config->inputRate = 8000;
    config->outputChannels = 1;
    config->outputBits = 16;
    config->outputRate = 8000;
}
/* localdecomp:end net_configure_voice */

/* localdecomp:start voice_before_network_poll */
extern s32 * voice_reset_before_poll_0019C9E8();
/* voice_before_network_poll: Prepare the voice vector unit state before the network update can
 * run stream callbacks. */
void voice_before_network_poll(void) {
    voice_reset_before_poll_0019C9E8();
}
/* localdecomp:end voice_before_network_poll */

/* localdecomp:start voice_after_network_poll */
extern void voice_poll_complete_stub(void);
/* voice_after_network_poll: Call the empty voice completion hook after polling DME status. */
void voice_after_network_poll(void) {
    voice_poll_complete_stub();
}
/* localdecomp:end voice_after_network_poll */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[12];
    s32 team;
} Session;

extern Session mp_network_state_0019CA28;

typedef struct {
    u8 pad0[0xD0];
    s16 team[8];
    s16 client[8];
} VoiceTeamSettings;

typedef struct {
    s32 state;
    s32 received;
    s32 codec;
    s32 client;
    s32 duration;
    s32 channel;
} VoiceRoute;

extern VoiceTeamSettings *net_game_settings_0019CA28[] __attribute__((section(".sdata")));
extern VoiceRoute net_voice_state_0019CA28[] __attribute__((section(".sdata")));
extern s32 dme_configure_voice(void *, s32);

extern s32 voice_muted_by_client[8];
extern s32 voice_decoder_by_client[8];
extern s32 voice_local_activity;

/* localdecomp:start voice_set_team_route */
/* voice_set_team_route: Look up the local team in game settings. Use channel zero for allTeams or
 * switch from zero to the team number plus one for team chat. */
void voice_set_team_route(s32 allTeams)
{
    s32 slot;

    if (net_game_settings_0019CA28[0]) {
        for (slot = 0; slot < 8; slot++) {
            if (net_game_settings_0019CA28[0]->client[slot] == mp_network_state_0019CA28.client) {
                mp_network_state_0019CA28.team = net_game_settings_0019CA28[0]->team[slot];
                break;
            }
        }
        if (allTeams) {
            if (net_voice_state_0019CA28[0].channel) {
                net_voice_state_0019CA28[0].channel = 0;
                dme_configure_voice(mp_network_state_0019CA28.connection, 0);
            }
        } else if (!net_voice_state_0019CA28[0].channel) {
            net_voice_state_0019CA28[0].channel = mp_network_state_0019CA28.team + 1;
            dme_configure_voice(mp_network_state_0019CA28.connection, net_voice_state_0019CA28[0].channel);
        }
    }
}
/* localdecomp:end voice_set_team_route */

/* localdecomp:start voice_set_client_muted */
/* voice_set_client_muted: Set the mute flag for client from muted. Ignore IDs outside the eight
 * client slots. */
void voice_set_client_muted(s32 client, s32 muted)
{
    if ((u32)client < 8) {
        voice_muted_by_client[client] = muted != 0;
    }
}
/* localdecomp:end voice_set_client_muted */

/* localdecomp:start voice_client_active */
/* voice_client_active: Return local speech activity for this client or decoder assignment for a
 * remote client. Return 0 for an invalid ID. */
s32 voice_client_active(s32 client)
{
    s32 active = 0;

    if ((u32)client < 8) {
        if (client == mp_network_state_0019CA28.client) {
            active = voice_local_activity;
        } else {
            active = voice_decoder_by_client[client] != -1;
        }
    }
    return active;
}
/* localdecomp:end voice_client_active */

/* localdecomp:start voice_reset_before_poll */
extern s32 * voice_reset_program_cache();
/* voice_reset_before_poll: Invalidate the cached voice program before processing network streams. */
void voice_reset_before_poll(void) {
    voice_reset_program_cache();
}
/* localdecomp:end voice_reset_before_poll */
