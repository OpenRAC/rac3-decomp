#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/audio/stream_channel_update_mp.h"

typedef struct { u32 f0; s16 f4; s16 f6; s16 f8; s16 fA; s16 fC; u8 fE[2]; } MpStreamChannelState;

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
    if (channel->fA != 9 && channel->f0 != 0 && channel->f0 != 0xFFFFFFFF) {
        if (channel->fA == 5) {
            if (channel->f0 == 0) {
                channel->fA = 0;
            } else {
                sound_stop_handle(channel->f0);
                channel->fA = 6;
            }
        } else if (channel->fA == 6) {
            if (channel->f0 == 0) channel->fA = 0;
        }
        if (channel->f0 != 0) {
            if (channel->fC & 0x8000) {
                if (!(channel->fA & 0x8000)) {
                    sound_pause_vag(channel->f0);
                    channel->fA |= 0x8000;
                }
                if (timer_tick_short(channel->fE) == 2) channel->fC = 4;
            } else if (channel->fA & 0x8000) {
                sound_resume_vag_short(channel->f0);
                channel->fA ^= 0x8000;
            }
            if (!(channel->fA & 0x8000)) {
                if (channel->fA == 1 || channel->fA == 8 || channel->fA == 9) {
                } else if (channel->fA != 2 && channel->fA != 3) {
                    handle = channel->f0;
                    channel->f0 = 0xFFFFFFFF;
                    sound_query_stream_time(handle, stream_channel_position_callback, (u32)channel);
                    sound_query_stream_remaining(handle, music_remaining_time_callback, (u32)channel);
                    sound_query_playing(handle, stream_poll_callback, (u32)channel);
                } else if (channel->f0 != 0xFFFFFFFF && channel->fA == 2) {
                    sound_query_stream_buffered(channel->f0, music_channel_ready_callback, (u32)channel);
                }
            }
        }
    } else if (channel->fA == 7 || channel->f0 == 0) {
        channel->fA = 0;
    }
    if (channel->fA == 0) channel->f4 = -1;
}
/* localdecomp:end func_L39_005C1F38 */

/* localdecomp:start func_L39_005C2148 */
typedef struct {
    u32 f0; s16 f4; s16 f6; s16 f8; s16 fA; s16 fC; s16 fE; s16 f10; s16 f12;
    s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24;
} MpStreamChannel;
typedef struct {
    u8 p0[4]; s16 h4; u8 b6; u8 b7; s32 w8; u8 pC[4]; s32 w10; s32 w14;
    void (*w18)(s32, s32); s32 w1C; u8 p20[4]; s32 w24; s32 w28; s16 h2C; u8 p2E[2];
    s32 w30; s32 w34; s32 w38; s16 h3C; s16 h3E; u8 p40[4];
    MpStreamChannel ch[4];
} MpStreamState;
extern MpStreamState mp_stream_state_l39;
__asm__(".extern D_001D59B0_sda, 4");
__asm__(".extern D_L39_00240418, 16");
__asm__(".extern D_L39_002410C1, 16");
__asm__(".extern D_L39_002410C0, 16");
extern u8 career_second_stat_slot_mp;
extern u8 mp_scrambled_stat_store;
extern u8 mp_scrambled_stat_free_slot;
extern u8 D_001D59B0_sda;
typedef union { u32 w[2]; u8 b[8]; } MpHiddenStatWords;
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
extern void stream_poll_callback(s32, long);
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
    if (mp_stream_state_l39.b7 == 0) {
        if (!(mp_stream_state_l39.ch[0].fC & 0x8000) && !(mp_stream_state_l39.ch[0].fA & 0x8000)) {
            if (mp_stream_state_l39.ch[0].f0 == 0 && (mp_stream_state_l39.ch[0].f8 & 1) && mp_stream_state_l39.h3C == -1) {
                music_play_mp(mp_stream_state_l39.ch[0].f4, mp_stream_state_l39.ch[0].f8, mp_stream_state_l39.ch[0].f6);
            } else if ((mp_stream_state_l39.ch[0].f0 != 0 && mp_stream_state_l39.ch[0].f0 != -1 && mp_stream_state_l39.ch[0].fA == 8)
                       || ((mp_stream_state_l39.ch[0].f8 & 1) && mp_stream_state_l39.ch[0].f18 < 3000 && mp_stream_state_l39.ch[0].f14 < 2)) {
                s32 r = rand_int_mp(1, mp_music_range_count - 2);
                music_replace_mp((mp_stream_state_l39.ch[0].f4 - mp_music_range_first * 2 + r * 2) % (mp_music_range_count * 2) + mp_music_range_first * 2,
                                  mp_stream_state_l39.ch[0].f8, mp_stream_state_l39.ch[0].f6);
            }
        }
        if (timer_tick(&mp_stream_state_l39.w38)) {
            if (mp_stream_state_l39.h3C != -1 && mp_stream_state_l39.h2C == 0) {
                if (mp_stream_state_l39.ch[0].f4 != mp_stream_state_l39.h3C) {
                  if (mp_stream_state_l39.h3E == -1) {
                    if (mp_stream_state_l39.ch[0].fA & 0x8000) {
                        mp_stream_state_l39.h2C = 3;
                        mp_stream_state_l39.ch[0].fA = 5;
                    } else {
                        mp_stream_state_l39.w34 = 12;
                        mp_stream_state_l39.ch[3].f18 = 12;
                        mp_stream_state_l39.h2C = 6;
                    }
                    mp_stream_state_l39.w38 = 0xFA;
                } else if (music_transition_start_mp(mp_stream_state_l39.h3C, mp_stream_state_l39.h3E, mp_stream_state_l39.ch[0].f8, mp_stream_state_l39.ch[0].f6)) {
                    mp_stream_state_l39.w38 = 0x15E;
                  }
                } else {
                    mp_stream_state_l39.h3C = -1;
                }
            }
        }
        if (mp_stream_state_l39.w24 >= 0) {
            if (mp_stream_state_l39.ch[2].f0 == 0) {
                stream_play_at_moby_mp(mp_stream_state_l39.w24, 0, mp_stream_state_l39.w28, &mp_stream_state_l39.ch[2], 0x400);
                mp_stream_state_l39.w28 = 0;
                mp_stream_state_l39.w24 = -1;
            } else if (mp_stream_state_l39.ch[2].fA != 6 && mp_stream_state_l39.ch[2].fA != 7) {
                mp_stream_state_l39.ch[2].fA = 5;
            }
        }
        if (mp_stream_state_l39.ch[0].fA != 9 && mp_stream_state_l39.ch[0].f0 != -1 && !(mp_stream_state_l39.ch[0].fC & 0x8000)
            && !(mp_stream_state_l39.ch[0].fA & 0x8000)
            && (mp_stream_state_l39.h3E == -1 || (!(mp_stream_state_l39.ch[3].fC & 0x8000) && !(mp_stream_state_l39.ch[3].fA & 0x8000)))) {
            switch (mp_stream_state_l39.h2C) {
            case 6: {
                s32 handle = mp_stream_state_l39.ch[0].f0;
                mp_stream_state_l39.ch[0].f0 = -1;
                sound_set_parameters_async(handle, 5, mp_stream_state_l39.ch[0].f6 * mp_stream_state_l39.ch[3].f18 / mp_stream_state_l39.w34, 0, 0, 0,
                            stream_poll_callback, (long)&mp_stream_state_l39.ch[0]);
                if (timer_tick(&mp_stream_state_l39.ch[3].f18)) {
                    mp_stream_state_l39.h2C = 3;
                    mp_stream_state_l39.ch[0].fA = 5;
                }
                break;
            }
            case 2: {
                s32 n = mp_stream_state_l39.ch[0].f6 * (mp_stream_state_l39.w34 - (mp_stream_state_l39.w30 - mp_stream_state_l39.ch[3].f18)) / mp_stream_state_l39.w34;
                if (!(n > 0 && ((mp_stream_state_l39.ch[3].fA == 4 && mp_stream_state_l39.ch[3].f10 != 0) || mp_stream_state_l39.ch[3].f0 != 0)
                    && mp_stream_state_l39.ch[0].f0 != 0)) {
                    mp_stream_state_l39.h2C = 3;
                    mp_stream_state_l39.ch[0].fA = 5;
                } else if (mp_stream_state_l39.ch[0].fA != 9) {
                    s32 handle = mp_stream_state_l39.ch[0].f0;
                    mp_stream_state_l39.ch[0].f0 = -1;
                    sound_set_parameters_async(handle, 5, n, 0, 0, 0, stream_poll_callback, (long)&mp_stream_state_l39.ch[0]);
                }
                break;
            }
            case 3:
                if (mp_stream_state_l39.ch[0].fA == 0) {
                    if (mp_stream_state_l39.ch[3].f10 != 0 || mp_stream_state_l39.ch[3].f0 == 0) {
                        music_play_queued_mp(mp_stream_state_l39.h3C, mp_stream_state_l39.ch[0].f8, mp_stream_state_l39.ch[0].f6);
                        mp_stream_state_l39.h3C = -1;
                        mp_stream_state_l39.h2C = 4;
                    }
                }
                break;
            case 4:
                if (mp_stream_state_l39.ch[0].fA == 3) {
                    if (mp_stream_state_l39.ch[3].f18 < mp_stream_state_l39.w34 || mp_stream_state_l39.ch[3].fA != 4
                        || (mp_stream_state_l39.ch[3].f10 == 0 && mp_stream_state_l39.ch[3].f0 == 0)) {
                        sound_resume_vag(mp_stream_state_l39.ch[0].f0);
                        mp_stream_state_l39.ch[0].fA = 8;
                        mp_stream_state_l39.h2C = 5;
                    }
                }
                break;
            case 5:
                if (mp_stream_state_l39.ch[3].fA != 4 || mp_stream_state_l39.ch[3].f10 == 0) mp_stream_state_l39.h2C = 0;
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
            channel = &mp_stream_state_l39.ch[0];
            v = (s32)(D_001D7D30_sda * 1024.0f);
            if (channel->fA == 4 && channel->f0 != -1)
                sound_set_parameters(channel->f0, 1, v, 0, 0, 0);
            channel = &mp_stream_state_l39.ch[1];
            v = (s32)(D_001D7D34_sda * 1024.0f);
            if (channel->fA == 4 && channel->f0 != -1 && channel->f20 != -1)
                sound_set_volume_mp(channel->f20, v);
        }
        stream_channel_update_mp((MpStreamChannelState *)&mp_stream_state_l39.ch[0]);
        stream_channel_update_mp((MpStreamChannelState *)&mp_stream_state_l39.ch[3]);
        stream_channel_update_mp((MpStreamChannelState *)&mp_stream_state_l39.ch[1]);
        stream_channel_update_mp((MpStreamChannelState *)&mp_stream_state_l39.ch[2]);
        if (mp_stream_state_l39.ch[2].fA == 2 && mp_stream_state_l39.ch[2].f24 < 0) {
            if ((u16)(mp_stream_state_l39.ch[1].fA - 6) >= 2) mp_stream_state_l39.ch[1].fA = 5;
            if ((u16)(mp_stream_state_l39.ch[2].fA - 6) >= 2) mp_stream_state_l39.ch[2].fA = 5;
        } else {
            mp_stream_state_l39.ch[2].f24--;
        }
        if (mp_stream_state_l39.b6) {
            if (sound_disc_sync(1)) return;
            mp_stream_state_l39.h4 = 0;
            mp_stream_state_l39.b6 = 0;
            if (mp_stream_state_l39.w18 == 0) return;
            {
                void (*callback)(s32, s32) = mp_stream_state_l39.w18;
                s32 callback_arg = mp_stream_state_l39.w1C;
                mp_stream_state_l39.w18 = 0;
                mp_stream_state_l39.w1C = 0;
                callback(callback_arg, 0);
            }
        } else {
            read_status = mp_stream_state_l39.h4;
            if (read_status == 2) {
                mp_stream_state_l39.h4 = 0;
                disc_read_start_mp(mp_stream_state_l39.w14, mp_stream_state_l39.w8, mp_stream_state_l39.w10);
                if (mp_stream_state_l39.h4 == 0) mp_stream_state_l39.h4 = read_status;
            }
        }
    }
}
/* localdecomp:end func_L39_005C2148 */
