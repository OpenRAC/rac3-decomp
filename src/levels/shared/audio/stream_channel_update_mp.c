#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/audio/stream_channel_update_mp.h"
#include "structs/audio_types.h"
#include "structs/stream.h"


/* localdecomp:start func_L39_005C1F38 */
extern void sound_stop_handle(s32);
extern void sound_pause_vag(s32);
extern void sound_resume_vag_short(s32);
extern void sound_query_stream_time(s32, void *, unsigned long);
extern void sound_query_stream_remaining(s32, void *, unsigned long);
extern void sound_query_playing(s32, void *, unsigned long);
extern void sound_query_stream_buffered(s32, void *, unsigned long);
extern s32 timer_tick_short(void *);
extern void stream_channel_position_callback(s32, long);
extern void music_remaining_time_callback(s32, long);
extern void stream_poll_callback(s32, long);
extern void music_channel_ready_callback(s32, long);
/* Advances one stream channel's state: stops, pauses or resumes it as requested, asks the sound
   system for its status, and frees it (track -1) once it is idle. */
void stream_channel_update_mp(MpStreamChannelState *channel) {
    s32 handle;
    if (channel->unk_0A != 9 && channel->unk_00 != 0 && channel->unk_00 != 0xFFFFFFFF) {
        if (channel->unk_0A == 5) {
            if (channel->unk_00 == 0) {
                channel->unk_0A = 0;
            } else {
                sound_stop_handle(channel->unk_00);
                channel->unk_0A = 6;
            }
        } else if (channel->unk_0A == 6) {
            if (channel->unk_00 == 0) channel->unk_0A = 0;
        }
        if (channel->unk_00 != 0) {
            if (channel->unk_0C & 0x8000) {
                if (!(channel->unk_0A & 0x8000)) {
                    sound_pause_vag(channel->unk_00);
                    channel->unk_0A |= 0x8000;
                }
                if (timer_tick_short(channel->unk_0E) == 2) channel->unk_0C = 4;
            } else if (channel->unk_0A & 0x8000) {
                sound_resume_vag_short(channel->unk_00);
                channel->unk_0A ^= 0x8000;
            }
            if (!(channel->unk_0A & 0x8000)) {
                if (channel->unk_0A == 1 || channel->unk_0A == 8 || channel->unk_0A == 9) {
                } else if (channel->unk_0A != 2 && channel->unk_0A != 3) {
                    handle = channel->unk_00;
                    channel->unk_00 = 0xFFFFFFFF;
                    sound_query_stream_time(handle, stream_channel_position_callback, (u32)channel);
                    sound_query_stream_remaining(handle, music_remaining_time_callback, (u32)channel);
                    sound_query_playing(handle, stream_poll_callback, (u32)channel);
                } else if (channel->unk_00 != 0xFFFFFFFF && channel->unk_0A == 2) {
                    sound_query_stream_buffered(channel->unk_00, music_channel_ready_callback, (u32)channel);
                }
            }
        }
    } else if (channel->unk_0A == 7 || channel->unk_00 == 0) {
        channel->unk_0A = 0;
    }
    if (channel->unk_0A == 0) channel->unk_04 = -1;
}
/* localdecomp:end func_L39_005C1F38 */

/* localdecomp:start func_L39_005C2148 */
extern StreamState mp_stream_state_l39;
__asm__(".extern D_001D59B0_sda, 4");
__asm__(".extern D_L39_00240418, 16");
__asm__(".extern D_L39_002410C1, 16");
__asm__(".extern D_L39_002410C0, 16");
extern u8 career_second_stat_slot_mp;
extern u8 mp_scrambled_stat_store;
extern u8 mp_scrambled_stat_free_slot;
extern u8 D_001D59B0_sda;
extern s32 mp_music_range_first;
extern s32 mp_music_range_count;
extern f32 D_001D7D30_sda;
extern f32 D_001D7D34_sda;
extern u32 mp_menu_frame_count;
__asm__(".extern D_L39_0024B9C8, 16");
extern void music_play_mp(s32, s32, s32);
extern s32 rand_int_mp(s32, s32);
extern void music_replace_mp(s32, s32, s32);
extern s32 timer_tick(void *);
extern s32 music_transition_start_mp(s32, s32, s32, s32);
extern void stream_play_at_moby_mp(s32, s32, s32, void *, s32);
extern void music_play_queued_mp(s32, s32, s32);
extern void sound_set_parameters_async(s32, s32, s32, s32, s32, s32, void *, long);
extern void sound_set_parameters(s32, s32, s32, s32, s32, s32);
extern void sound_resume_vag(s32);
extern s32 sound_disc_sync(s32);
extern s32 disc_read_start_mp(s32, s32, s32);
extern int sound_set_volume_mp(unsigned int, int);
extern void stream_channel_update_mp(MpStreamChannelState *);
/* the hash helpers in the form of `mp_player_lookup_account_info`'s hide_006D9328: reveal reads a hidden word, hide stores one */
static __inline__ u32 reveal_005C2148(u8 *slot, s32 step) {
    MpHiddenStatWords b;
    u8 *q = slot;
    u32 v, t;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*slot == 0) {
        return 0;
    }
    k = ((u32)q - *q) & 7;
    m = *q + 1;
    d = b.b;
    for (i = 0; i < step * 8; i += step) {
        s32 o = ((k + i) & 7) * 4;

        *d++ = (&mp_scrambled_stat_store)[m + o];
    }
    b.w[0] ^= (u32)q;
    v = b.w[1] ^ b.w[0];
    t = v >> 16;
    b.w[1] = ~(t | (v ^ t));
    return b.w[1];
}

static __inline__ void hide_005C2148(u8 *slot, u32 v, s32 step) {
    MpHiddenStatWords b;
    u8 *q = slot;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*slot == 0) {
        *slot = D_001D59B0_sda = mp_scrambled_stat_store + 1;
    } else {
        s32 t = *slot;
        *slot = mp_scrambled_stat_free_slot;
        mp_scrambled_stat_free_slot = t;
    }
    v = ~v;
    key = ((u32 *)&mp_scrambled_stat_store)[((u32)slot * mp_menu_frame_count) % 8];
    k = ((u32)q - *q) & 7;
    b.w[0] = (u32)q ^ key;
    b.w[1] = ((v & 0xFFFF) | (v << 16)) ^ key;
    m = *q + 1;
    d = b.b;
    for (i = 0; i < step * 8; i += step) {
        s32 o = ((k + i) & 7) * 4;

        (&mp_scrambled_stat_store)[m + o] = *d++;
    }
}

/* The per-frame music and stream update: restarts or replaces finished tracks, runs the fade to
   a queued track, starts a queued moby sound, applies volumes, updates the four channels and
   runs the disc read's retry or completion callback. */
void stream_update_mp(void) {
    s16 read_status;
    if (mp_stream_state_l39.suspended == 0) {
        if (!(mp_stream_state_l39.channels[0].control & 0x8000) && !(mp_stream_state_l39.channels[0].state & 0x8000)) {
            if (mp_stream_state_l39.channels[0].handle == 0 && (mp_stream_state_l39.channels[0].flags & 1) && mp_stream_state_l39.queued_track == -1) {
                music_play_mp(mp_stream_state_l39.channels[0].track, mp_stream_state_l39.channels[0].flags, mp_stream_state_l39.channels[0].volume);
            } else if ((mp_stream_state_l39.channels[0].handle != 0 && mp_stream_state_l39.channels[0].handle != -1 && mp_stream_state_l39.channels[0].state == 8)
                       || ((mp_stream_state_l39.channels[0].flags & 1) && mp_stream_state_l39.channels[0].time_left < 3000 && mp_stream_state_l39.channels[0].position < 2)) {
                s32 r = rand_int_mp(1, mp_music_range_count - 2);
                music_replace_mp((mp_stream_state_l39.channels[0].track - mp_music_range_first * 2 + r * 2) % (mp_music_range_count * 2) + mp_music_range_first * 2,
                                  mp_stream_state_l39.channels[0].flags, mp_stream_state_l39.channels[0].volume);
            }
        }
        if (timer_tick(&mp_stream_state_l39.change_delay)) {
            if (mp_stream_state_l39.queued_track != -1 && mp_stream_state_l39.track_change_step == 0) {
                if (mp_stream_state_l39.channels[0].track != mp_stream_state_l39.queued_track) {
                  if (mp_stream_state_l39.queued_transition == -1) {
                    if (mp_stream_state_l39.channels[0].state & 0x8000) {
                        mp_stream_state_l39.track_change_step = 3;
                        mp_stream_state_l39.channels[0].state = 5;
                    } else {
                        mp_stream_state_l39.fade_length = 12;
                        mp_stream_state_l39.channels[3].time_left = 12;
                        mp_stream_state_l39.track_change_step = 6;
                    }
                    mp_stream_state_l39.change_delay = 0xFA;
                } else if (music_transition_start_mp(mp_stream_state_l39.queued_track, mp_stream_state_l39.queued_transition, mp_stream_state_l39.channels[0].flags, mp_stream_state_l39.channels[0].volume)) {
                    mp_stream_state_l39.change_delay = 0x15E;
                  }
                } else {
                    mp_stream_state_l39.queued_track = -1;
                }
            }
        }
        if (mp_stream_state_l39.voice_request >= 0) {
            if (mp_stream_state_l39.channels[2].handle == 0) {
                stream_play_at_moby_mp(mp_stream_state_l39.voice_request, 0, mp_stream_state_l39.voice_request_moby, &mp_stream_state_l39.channels[2], 0x400);
                mp_stream_state_l39.voice_request_moby = 0;
                mp_stream_state_l39.voice_request = -1;
            } else if (mp_stream_state_l39.channels[2].state != 6 && mp_stream_state_l39.channels[2].state != 7) {
                mp_stream_state_l39.channels[2].state = 5;
            }
        }
        if (mp_stream_state_l39.channels[0].state != 9 && mp_stream_state_l39.channels[0].handle != -1 && !(mp_stream_state_l39.channels[0].control & 0x8000)
            && !(mp_stream_state_l39.channels[0].state & 0x8000)
            && (mp_stream_state_l39.queued_transition == -1 || (!(mp_stream_state_l39.channels[3].control & 0x8000) && !(mp_stream_state_l39.channels[3].state & 0x8000)))) {
            switch (mp_stream_state_l39.track_change_step) {
            case 6: {
                s32 handle = mp_stream_state_l39.channels[0].handle;
                mp_stream_state_l39.channels[0].handle = -1;
                sound_set_parameters_async(handle, 5, mp_stream_state_l39.channels[0].volume * mp_stream_state_l39.channels[3].time_left / mp_stream_state_l39.fade_length, 0, 0, 0,
                            stream_poll_callback, (long)&mp_stream_state_l39.channels[0]);
                if (timer_tick(&mp_stream_state_l39.channels[3].time_left)) {
                    mp_stream_state_l39.track_change_step = 3;
                    mp_stream_state_l39.channels[0].state = 5;
                }
                break;
            }
            case 2: {
                s32 n = mp_stream_state_l39.channels[0].volume * (mp_stream_state_l39.fade_length - (mp_stream_state_l39.fade_start - mp_stream_state_l39.channels[3].time_left)) / mp_stream_state_l39.fade_length;
                if (!(n > 0 && ((mp_stream_state_l39.channels[3].state == 4 && mp_stream_state_l39.channels[3].crossfade != 0) || mp_stream_state_l39.channels[3].handle != 0)
                    && mp_stream_state_l39.channels[0].handle != 0)) {
                    mp_stream_state_l39.track_change_step = 3;
                    mp_stream_state_l39.channels[0].state = 5;
                } else if (mp_stream_state_l39.channels[0].state != 9) {
                    s32 handle = mp_stream_state_l39.channels[0].handle;
                    mp_stream_state_l39.channels[0].handle = -1;
                    sound_set_parameters_async(handle, 5, n, 0, 0, 0, stream_poll_callback, (long)&mp_stream_state_l39.channels[0]);
                }
                break;
            }
            case 3:
                if (mp_stream_state_l39.channels[0].state == 0) {
                    if (mp_stream_state_l39.channels[3].crossfade != 0 || mp_stream_state_l39.channels[3].handle == 0) {
                        music_play_queued_mp(mp_stream_state_l39.queued_track, mp_stream_state_l39.channels[0].flags, mp_stream_state_l39.channels[0].volume);
                        mp_stream_state_l39.queued_track = -1;
                        mp_stream_state_l39.track_change_step = 4;
                    }
                }
                break;
            case 4:
                if (mp_stream_state_l39.channels[0].state == 3) {
                    if (mp_stream_state_l39.channels[3].time_left < mp_stream_state_l39.fade_length || mp_stream_state_l39.channels[3].state != 4
                        || (mp_stream_state_l39.channels[3].crossfade == 0 && mp_stream_state_l39.channels[3].handle == 0)) {
                        sound_resume_vag(mp_stream_state_l39.channels[0].handle);
                        mp_stream_state_l39.channels[0].state = 8;
                        mp_stream_state_l39.track_change_step = 5;
                    }
                }
                break;
            case 5:
                if (mp_stream_state_l39.channels[3].state != 4 || mp_stream_state_l39.channels[3].crossfade == 0) mp_stream_state_l39.track_change_step = 0;
                break;
            }
        }
        {
            /* Re-scrambles a hidden stored value without changing it. */
            hide_005C2148(&career_second_stat_slot_mp, reveal_005C2148(&career_second_stat_slot_mp, 5), 5);
        }
        {
            s32 v;
            MpStreamChannel *channel;
            channel = &mp_stream_state_l39.channels[0];
            v = (s32)(D_001D7D30_sda * 1024.0f);
            if (channel->unk_0A == 4 && channel->old != -1)
                sound_set_parameters(channel->old, 1, v, 0, 0, 0);
            channel = &mp_stream_state_l39.channels[1];
            v = (s32)(D_001D7D34_sda * 1024.0f);
            if (channel->unk_0A == 4 && channel->old != -1 && channel->slot != -1)
                sound_set_volume_mp(channel->slot, v);
        }
        stream_channel_update_mp((MpStreamChannelState *)&mp_stream_state_l39.channels[0]);
        stream_channel_update_mp((MpStreamChannelState *)&mp_stream_state_l39.channels[3]);
        stream_channel_update_mp((MpStreamChannelState *)&mp_stream_state_l39.channels[1]);
        stream_channel_update_mp((MpStreamChannelState *)&mp_stream_state_l39.channels[2]);
        if (mp_stream_state_l39.channels[2].state == 2 && mp_stream_state_l39.channels[2].timer < 0) {
            if ((u16)(mp_stream_state_l39.channels[1].state - 6) >= 2) mp_stream_state_l39.channels[1].state = 5;
            if ((u16)(mp_stream_state_l39.channels[2].state - 6) >= 2) mp_stream_state_l39.channels[2].state = 5;
        } else {
            mp_stream_state_l39.channels[2].timer--;
        }
        if (mp_stream_state_l39.read_break) {
            if (sound_disc_sync(1)) return;
            mp_stream_state_l39.read_status = 0;
            mp_stream_state_l39.read_break = 0;
            if (mp_stream_state_l39.read_callback == 0) return;
            {
                void (*callback)(s32, s32) = mp_stream_state_l39.read_callback;
                s32 callback_arg = mp_stream_state_l39.read_callback_arg;
                mp_stream_state_l39.read_callback = 0;
                mp_stream_state_l39.read_callback_arg = 0;
                callback(callback_arg, 0);
            }
        } else {
            read_status = mp_stream_state_l39.read_status;
            if (read_status == 2) {
                mp_stream_state_l39.read_status = 0;
                disc_read_start_mp(mp_stream_state_l39.read_dest, mp_stream_state_l39.read_sector, mp_stream_state_l39.read_count);
                if (mp_stream_state_l39.read_status == 0) mp_stream_state_l39.read_status = read_status;
            }
        }
    }
}
/* localdecomp:end func_L39_005C2148 */
