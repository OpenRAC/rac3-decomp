#include "common.h"
#include "names/us/frontbin.h"
#include "structs/system_types.h"
#include "structs/stream.h"

/*
 * NTSC-U version of `stream_update` in src/frontbin/audio/sound_bank_load_global.c: 60 Hz timings
 * (12 -> 15, 250 -> 300, 350 -> 420).
 */
/* localdecomp:start func_U_0039CEA8 */
extern StreamState D_001CCFD0_0039CEA8;
__asm__(".extern D_U_001D6DB0, 4");
__asm__(".extern D_U_001D6DB4, 4");
extern f32 stream_music_volume_us;
extern f32 stream_sound_volume_us;
extern s32 timer_tick(void *);
extern void stream_voice_start(s32, s32, s32, s32 *, s32);
extern s32 snd_queue_command_21(s32, s32, s32, s32, s32, s32, void *, long);
extern void snd_queue_command_21_no_callback(s32, s32, s32, s32, s32, s32);
extern s32 sound_set_volume(u32, s32);
extern s32 snd_CheckLoadInProgress(s32);
extern void music_restart_track(s32, s32, s32);
extern void music_queue_next_part(s32, s32, s32);
extern s32 music_start_transition(s32, s32, s32, s32);
extern void stream_poll_callback(s32, long);
extern void music_start_track(s32, s32, s32);
extern void snd_queue_command_2e(s32);
extern void stream_channel_update(void *);
extern s32 disc_read_start(s32, s32, s32);
/* Per-frame update of music and stream sounds: starts or replaces the main music, steps the
   crossfade to a queued track, starts a requested stream sound, applies the volume settings,
   updates the four channels and handles finished or failed disc reads. */
void stream_update(void) {
    s32 x;
    s16 h;
    if (D_001CCFD0_0039CEA8.suspended != 0) return;
    if (!(D_001CCFD0_0039CEA8.channels[0].control & 0x8000) && !(D_001CCFD0_0039CEA8.channels[0].state & 0x8000)) {
        if (D_001CCFD0_0039CEA8.channels[0].handle == 0 && (D_001CCFD0_0039CEA8.channels[0].flags & 1) && D_001CCFD0_0039CEA8.queued_track == -1) {
            music_restart_track(D_001CCFD0_0039CEA8.channels[0].track, D_001CCFD0_0039CEA8.channels[0].flags, D_001CCFD0_0039CEA8.channels[0].volume);
        } else if (D_001CCFD0_0039CEA8.channels[0].handle != 0 && D_001CCFD0_0039CEA8.channels[0].handle != 0xFFFFFFFF && D_001CCFD0_0039CEA8.channels[0].state == 8) {
            music_queue_next_part(D_001CCFD0_0039CEA8.channels[0].track, D_001CCFD0_0039CEA8.channels[0].flags, D_001CCFD0_0039CEA8.channels[0].volume);
        }
    }
    if (timer_tick(&D_001CCFD0_0039CEA8.change_delay) != 0 && D_001CCFD0_0039CEA8.queued_track != -1 && D_001CCFD0_0039CEA8.track_change_step == 0) {
        if (D_001CCFD0_0039CEA8.channels[0].track != D_001CCFD0_0039CEA8.queued_track) {
        if (D_001CCFD0_0039CEA8.queued_transition == -1) {
            if (D_001CCFD0_0039CEA8.channels[0].state & 0x8000) {
                D_001CCFD0_0039CEA8.track_change_step = 3;
                D_001CCFD0_0039CEA8.channels[0].state = 5;
            } else {
                D_001CCFD0_0039CEA8.fade_length = 15;
                D_001CCFD0_0039CEA8.channels[3].time_left = 15;
                D_001CCFD0_0039CEA8.track_change_step = 6;
            }
            D_001CCFD0_0039CEA8.change_delay = 300;
        } else if (music_start_transition(D_001CCFD0_0039CEA8.queued_track, D_001CCFD0_0039CEA8.queued_transition, D_001CCFD0_0039CEA8.channels[0].flags, D_001CCFD0_0039CEA8.channels[0].volume) != 0) {
            D_001CCFD0_0039CEA8.change_delay = 0x1A4;
        }
        } else D_001CCFD0_0039CEA8.queued_track = -1;
    }
    if (D_001CCFD0_0039CEA8.voice_request >= 0) {
        if (D_001CCFD0_0039CEA8.channels[2].handle == 0) {
            stream_voice_start(D_001CCFD0_0039CEA8.voice_request, 0, D_001CCFD0_0039CEA8.voice_request_moby, &D_001CCFD0_0039CEA8.channels[2].handle, 0x400);
            D_001CCFD0_0039CEA8.voice_request_moby = 0;
            D_001CCFD0_0039CEA8.voice_request = -1;
        } else if (D_001CCFD0_0039CEA8.channels[2].state != 6 && D_001CCFD0_0039CEA8.channels[2].state != 7) {
            D_001CCFD0_0039CEA8.channels[2].state = 5;
        }
    }
    if (D_001CCFD0_0039CEA8.channels[0].state != 9 && D_001CCFD0_0039CEA8.channels[0].handle != 0xFFFFFFFF && !(D_001CCFD0_0039CEA8.channels[0].control & 0x8000) && !(D_001CCFD0_0039CEA8.channels[0].state & 0x8000)
        && (D_001CCFD0_0039CEA8.queued_transition == -1 || (!(D_001CCFD0_0039CEA8.channels[3].control & 0x8000) && !(D_001CCFD0_0039CEA8.channels[3].state & 0x8000)))) {
        switch (D_001CCFD0_0039CEA8.track_change_step) {
        case 6: {
            u32 old = D_001CCFD0_0039CEA8.channels[0].handle;
            D_001CCFD0_0039CEA8.channels[0].handle = 0xFFFFFFFF;
            snd_queue_command_21(old, 5, D_001CCFD0_0039CEA8.channels[0].volume * D_001CCFD0_0039CEA8.channels[3].time_left / D_001CCFD0_0039CEA8.fade_length, 0, 0, 0, stream_poll_callback, (long)&D_001CCFD0_0039CEA8.channels[0].handle);
            if (timer_tick(&D_001CCFD0_0039CEA8.channels[3].time_left) != 0) {
                D_001CCFD0_0039CEA8.track_change_step = 3;
                D_001CCFD0_0039CEA8.channels[0].state = 5;
            }
            break;
        }
        case 2: {
            s32 v = D_001CCFD0_0039CEA8.channels[0].volume * (D_001CCFD0_0039CEA8.fade_length - (D_001CCFD0_0039CEA8.fade_start - D_001CCFD0_0039CEA8.channels[3].time_left)) / D_001CCFD0_0039CEA8.fade_length;
            if (v <= 0 || !((D_001CCFD0_0039CEA8.channels[3].state == 4 && D_001CCFD0_0039CEA8.channels[3].crossfade != 0) || D_001CCFD0_0039CEA8.channels[3].handle != 0) || D_001CCFD0_0039CEA8.channels[0].handle == 0) {
                D_001CCFD0_0039CEA8.track_change_step = 3;
                D_001CCFD0_0039CEA8.channels[0].state = 5;
            } else if (D_001CCFD0_0039CEA8.channels[0].state != 9) {
                u32 old = D_001CCFD0_0039CEA8.channels[0].handle;
                D_001CCFD0_0039CEA8.channels[0].handle = 0xFFFFFFFF;
                snd_queue_command_21(old, 5, v, 0, 0, 0, stream_poll_callback, (long)&D_001CCFD0_0039CEA8.channels[0].handle);
            }
            break;
        }
        case 3:
            if (D_001CCFD0_0039CEA8.channels[0].state == 0 && (D_001CCFD0_0039CEA8.channels[3].crossfade != 0 || D_001CCFD0_0039CEA8.channels[3].handle == 0)) {
                music_start_track(D_001CCFD0_0039CEA8.queued_track, D_001CCFD0_0039CEA8.channels[0].flags, D_001CCFD0_0039CEA8.channels[0].volume);
                D_001CCFD0_0039CEA8.queued_track = -1;
                D_001CCFD0_0039CEA8.track_change_step = 4;
            }
            break;
        case 4:
            if (D_001CCFD0_0039CEA8.channels[0].state == 3 && (D_001CCFD0_0039CEA8.channels[3].time_left < D_001CCFD0_0039CEA8.fade_length || D_001CCFD0_0039CEA8.channels[3].state != 4 || (D_001CCFD0_0039CEA8.channels[3].crossfade == 0 && D_001CCFD0_0039CEA8.channels[3].handle == 0))) {
                snd_queue_command_2e(D_001CCFD0_0039CEA8.channels[0].handle);
                D_001CCFD0_0039CEA8.channels[0].state = 8;
                D_001CCFD0_0039CEA8.track_change_step = 5;
            }
            break;
        case 5:
            if (D_001CCFD0_0039CEA8.channels[3].state != 4 || D_001CCFD0_0039CEA8.channels[3].crossfade == 0) D_001CCFD0_0039CEA8.track_change_step = 0;
            break;
        }
    }
    {
        StreamUpdateChannel *e;
        x = stream_music_volume_us * 1024.0f;
        e = &D_001CCFD0_0039CEA8.channels[0];
        if (e->st == 4 && D_001CCFD0_0039CEA8.channels->handle != 0xFFFFFFFF) snd_queue_command_21_no_callback(D_001CCFD0_0039CEA8.channels->handle, 1, x, 0, 0, 0);
        x = stream_sound_volume_us * 1024.0f;
        e = &D_001CCFD0_0039CEA8.channels[1];
        if (e->st == 4 && e->h != 0xFFFFFFFF && e->slot != -1) sound_set_volume(e->slot, x);
    }
    stream_channel_update(&D_001CCFD0_0039CEA8.channels[0].handle);
    stream_channel_update(&D_001CCFD0_0039CEA8.channels[3].handle);
    stream_channel_update(&D_001CCFD0_0039CEA8.channels[1].handle);
    stream_channel_update(&D_001CCFD0_0039CEA8.channels[2].handle);
    if (D_001CCFD0_0039CEA8.channels[2].state == 2 && D_001CCFD0_0039CEA8.channels[2].timer < 0) {
        if (D_001CCFD0_0039CEA8.channels[1].state != 6 && D_001CCFD0_0039CEA8.channels[1].state != 7) D_001CCFD0_0039CEA8.channels[1].state = 5;
        if (D_001CCFD0_0039CEA8.channels[2].state != 6 && D_001CCFD0_0039CEA8.channels[2].state != 7) D_001CCFD0_0039CEA8.channels[2].state = 5;
    } else {
        D_001CCFD0_0039CEA8.channels[2].timer--;
    }
    if (D_001CCFD0_0039CEA8.read_break != 0) {
        if (snd_CheckLoadInProgress(1) == 0) {
            D_001CCFD0_0039CEA8.read_status = 0;
            D_001CCFD0_0039CEA8.read_break = 0;
            if (D_001CCFD0_0039CEA8.read_callback != 0) {
                void (*fn)(s32, s32) = D_001CCFD0_0039CEA8.read_callback;
                s32 a = D_001CCFD0_0039CEA8.read_callback_arg;
                D_001CCFD0_0039CEA8.read_callback = 0;
                D_001CCFD0_0039CEA8.read_callback_arg = 0;
                fn(a, 0);
            }
        }
    } else {
        h = D_001CCFD0_0039CEA8.read_status;
        if (h == 2) {
            D_001CCFD0_0039CEA8.read_status = 0;
            disc_read_start(D_001CCFD0_0039CEA8.read_dest, D_001CCFD0_0039CEA8.read_sector, D_001CCFD0_0039CEA8.read_count);
            if (D_001CCFD0_0039CEA8.read_status == 0) D_001CCFD0_0039CEA8.read_status = h;
        }
    }
}
/* localdecomp:end func_U_0039CEA8 */
