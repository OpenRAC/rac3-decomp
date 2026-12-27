#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/audio_types.h"

extern void stream_poll_callback_us(s32, long);

/* localdecomp:start func_L39_005C0100 */
extern StreamStateUs mp_stream_state_level_us;
__asm__(".extern D_001D59B0_sda_005C0100, 4");
__asm__(".extern D_L39_00240598, 16");
__asm__(".extern D_L39_00241241, 16");
__asm__(".extern D_L39_00241240, 16");
extern u8 career_second_stat_slot_mp_us;
extern u8 mp_scrambled_stat_store_us;
extern u8 mp_scrambled_stat_free_slot_us;
extern u8 D_001D59B0_sda_005C0100;
extern s32 D_001D7D28_sda;
extern s32 D_001D7D2C_sda;
extern f32 D_001D7CF0_sda;
extern f32 D_001D7CF4_sda;
extern u32 mp_menu_frame_count_us;
__asm__(".extern D_L39_0024BAC8, 16");
extern void music_play_mp_us(s32, s32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern void music_replace_mp_us(s32, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 music_transition_start_mp_us(s32, s32, s32, s32);
extern void stream_play_at_moby_mp(s32, s32, s32, void *, s32);
extern void stream_start_from_table_us(s32, s32, s32);
extern void sound_set_parameters_async_us(s32, s32, s32, s32, s32, s32, void *, long);
extern void sound_set_parameters_us(s32, s32, s32, s32, s32, s32);
extern void sound_resume_vag_us(s32);
extern s32 sound_disc_sync_us(s32);
extern s32 disc_read_start_mp_us(s32, s32, s32);
extern int sound_set_volume_mp(unsigned int, int);
extern void stream_channel_update_mp_us(MpStreamChannelState *);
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

        *d++ = (&mp_scrambled_stat_store_us)[m + o];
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
        *slot = D_001D59B0_sda_005C0100 = mp_scrambled_stat_store_us + 1;
    } else {
        s32 t = *slot;
        *slot = mp_scrambled_stat_free_slot_us;
        mp_scrambled_stat_free_slot_us = t;
    }
    v = ~v;
    key = ((u32 *)&mp_scrambled_stat_store_us)[((u32)slot * mp_menu_frame_count_us) % 8];
    k = ((u32)q - *q) & 7;
    b.w[0] = (u32)q ^ key;
    b.w[1] = ((v & 0xFFFF) | (v << 16)) ^ key;
    m = *q + 1;
    d = b.b;
    for (i = 0; i < step * 8; i += step) {
        s32 o = ((k + i) & 7) * 4;

        (&mp_scrambled_stat_store_us)[m + o] = *d++;
    }
}

/* The per-frame music and stream update: restarts or replaces finished tracks, runs the fade to a
   queued track, starts a queued moby sound, applies volumes, updates the four channels and runs
   the disc read's retry or completion callback. */
void stream_update_mp_us(void) {
    s16 s;
    if (mp_stream_state_level_us.unk_07 == 0) {
        if (!(mp_stream_state_level_us.ch[0].unk_0C & 0x8000) && !(mp_stream_state_level_us.ch[0].unk_0A & 0x8000)) {
            if (mp_stream_state_level_us.ch[0].old == 0 && (mp_stream_state_level_us.ch[0].unk_08 & 1) && mp_stream_state_level_us.track2 == -1) {
                music_play_mp_us(mp_stream_state_level_us.ch[0].track, mp_stream_state_level_us.ch[0].unk_08, mp_stream_state_level_us.ch[0].volume);
            } else if ((mp_stream_state_level_us.ch[0].old != 0 && mp_stream_state_level_us.ch[0].old != -1 && mp_stream_state_level_us.ch[0].unk_0A == 8)
                       || ((mp_stream_state_level_us.ch[0].unk_08 & 1) && mp_stream_state_level_us.ch[0].unk_18 < 3000 && mp_stream_state_level_us.ch[0].unk_14 < 2)) {
                s32 r = rand_int_mp_us(1, D_001D7D2C_sda - 2);
                music_replace_mp_us((mp_stream_state_level_us.ch[0].track - D_001D7D28_sda * 2 + r * 2) % (D_001D7D2C_sda * 2) + D_001D7D28_sda * 2,
                                  mp_stream_state_level_us.ch[0].unk_08, mp_stream_state_level_us.ch[0].volume);
            }
        }
        if (timer_tick_us(&mp_stream_state_level_us.unk_38)) {
            if (mp_stream_state_level_us.track2 != -1 && mp_stream_state_level_us.state == 0) {
                if (mp_stream_state_level_us.ch[0].track != mp_stream_state_level_us.track2) {
                  if (mp_stream_state_level_us.sound_index == -1) {
                    if (mp_stream_state_level_us.ch[0].unk_0A & 0x8000) {
                        mp_stream_state_level_us.state = 3;
                        mp_stream_state_level_us.ch[0].unk_0A = 5;
                    } else {
                        mp_stream_state_level_us.unk_34 = 15;
                        mp_stream_state_level_us.ch[3].unk_18 = 15;
                        mp_stream_state_level_us.state = 6;
                    }
                    mp_stream_state_level_us.unk_38 = 0x12C;
                } else if (music_transition_start_mp_us(mp_stream_state_level_us.track2, mp_stream_state_level_us.sound_index, mp_stream_state_level_us.ch[0].unk_08, mp_stream_state_level_us.ch[0].volume)) {
                    mp_stream_state_level_us.unk_38 = 0x1A4;
                  }
                } else {
                    mp_stream_state_level_us.track2 = -1;
                }
            }
        }
        if (mp_stream_state_level_us.track >= 0) {
            if (mp_stream_state_level_us.ch[2].old == 0) {
                stream_play_at_moby_mp(mp_stream_state_level_us.track, 0, mp_stream_state_level_us.moby, &mp_stream_state_level_us.ch[2], 0x400);
                mp_stream_state_level_us.moby = 0;
                mp_stream_state_level_us.track = -1;
            } else if (mp_stream_state_level_us.ch[2].unk_0A != 6 && mp_stream_state_level_us.ch[2].unk_0A != 7) {
                mp_stream_state_level_us.ch[2].unk_0A = 5;
            }
        }
        if (mp_stream_state_level_us.ch[0].unk_0A != 9 && mp_stream_state_level_us.ch[0].old != -1 && !(mp_stream_state_level_us.ch[0].unk_0C & 0x8000)
            && !(mp_stream_state_level_us.ch[0].unk_0A & 0x8000)
            && (mp_stream_state_level_us.sound_index == -1 || (!(mp_stream_state_level_us.ch[3].unk_0C & 0x8000) && !(mp_stream_state_level_us.ch[3].unk_0A & 0x8000)))) {
            switch (mp_stream_state_level_us.state) {
            case 6: {
                s32 old = mp_stream_state_level_us.ch[0].old;
                mp_stream_state_level_us.ch[0].old = -1;
                sound_set_parameters_async_us(old, 5, mp_stream_state_level_us.ch[0].volume * mp_stream_state_level_us.ch[3].unk_18 / mp_stream_state_level_us.unk_34, 0, 0, 0,
                            stream_poll_callback_us, (long)&mp_stream_state_level_us.ch[0]);
                if (timer_tick_us(&mp_stream_state_level_us.ch[3].unk_18)) {
                    mp_stream_state_level_us.state = 3;
                    mp_stream_state_level_us.ch[0].unk_0A = 5;
                }
                break;
            }
            case 2: {
                s32 n = mp_stream_state_level_us.ch[0].volume * (mp_stream_state_level_us.unk_34 - (mp_stream_state_level_us.unk_30 - mp_stream_state_level_us.ch[3].unk_18)) / mp_stream_state_level_us.unk_34;
                if (!(n > 0 && ((mp_stream_state_level_us.ch[3].unk_0A == 4 && mp_stream_state_level_us.ch[3].unk_10 != 0) || mp_stream_state_level_us.ch[3].old != 0)
                    && mp_stream_state_level_us.ch[0].old != 0)) {
                    mp_stream_state_level_us.state = 3;
                    mp_stream_state_level_us.ch[0].unk_0A = 5;
                } else if (mp_stream_state_level_us.ch[0].unk_0A != 9) {
                    s32 old = mp_stream_state_level_us.ch[0].old;
                    mp_stream_state_level_us.ch[0].old = -1;
                    sound_set_parameters_async_us(old, 5, n, 0, 0, 0, stream_poll_callback_us, (long)&mp_stream_state_level_us.ch[0]);
                }
                break;
            }
            case 3:
                if (mp_stream_state_level_us.ch[0].unk_0A == 0) {
                    if (mp_stream_state_level_us.ch[3].unk_10 != 0 || mp_stream_state_level_us.ch[3].old == 0) {
                        stream_start_from_table_us(mp_stream_state_level_us.track2, mp_stream_state_level_us.ch[0].unk_08, mp_stream_state_level_us.ch[0].volume);
                        mp_stream_state_level_us.track2 = -1;
                        mp_stream_state_level_us.state = 4;
                    }
                }
                break;
            case 4:
                if (mp_stream_state_level_us.ch[0].unk_0A == 3) {
                    if (mp_stream_state_level_us.ch[3].unk_18 < mp_stream_state_level_us.unk_34 || mp_stream_state_level_us.ch[3].unk_0A != 4
                        || (mp_stream_state_level_us.ch[3].unk_10 == 0 && mp_stream_state_level_us.ch[3].old == 0)) {
                        sound_resume_vag_us(mp_stream_state_level_us.ch[0].old);
                        mp_stream_state_level_us.ch[0].unk_0A = 8;
                        mp_stream_state_level_us.state = 5;
                    }
                }
                break;
            case 5:
                if (mp_stream_state_level_us.ch[3].unk_0A != 4 || mp_stream_state_level_us.ch[3].unk_10 == 0) mp_stream_state_level_us.state = 0;
                break;
            }
        }
        {
            hide_005C2148(&career_second_stat_slot_mp_us, reveal_005C2148(&career_second_stat_slot_mp_us, 5), 5);
        }
        {
            s32 v;
            MpStreamChannel *c;
            c = &mp_stream_state_level_us.ch[0];
            v = (s32)(D_001D7CF0_sda * 1024.0f);
            if (c->unk_0A == 4 && c->old != -1)
                sound_set_parameters_us(c->old, 1, v, 0, 0, 0);
            c = &mp_stream_state_level_us.ch[1];
            v = (s32)(D_001D7CF4_sda * 1024.0f);
            if (c->unk_0A == 4 && c->old != -1 && c->slot != -1)
                sound_set_volume_mp(c->slot, v);
        }
        stream_channel_update_mp_us((MpStreamChannelState *)&mp_stream_state_level_us.ch[0]);
        stream_channel_update_mp_us((MpStreamChannelState *)&mp_stream_state_level_us.ch[3]);
        stream_channel_update_mp_us((MpStreamChannelState *)&mp_stream_state_level_us.ch[1]);
        stream_channel_update_mp_us((MpStreamChannelState *)&mp_stream_state_level_us.ch[2]);
        if (mp_stream_state_level_us.ch[2].unk_0A == 2 && mp_stream_state_level_us.ch[2].timer < 0) {
            if ((u16)(mp_stream_state_level_us.ch[1].unk_0A - 6) >= 2) mp_stream_state_level_us.ch[1].unk_0A = 5;
            if ((u16)(mp_stream_state_level_us.ch[2].unk_0A - 6) >= 2) mp_stream_state_level_us.ch[2].unk_0A = 5;
        } else {
            mp_stream_state_level_us.ch[2].timer--;
        }
        if (mp_stream_state_level_us.unk_06) {
            if (sound_disc_sync_us(1)) return;
            mp_stream_state_level_us.read_status = 0;
            mp_stream_state_level_us.unk_06 = 0;
            if (mp_stream_state_level_us.unk_18 == 0) return;
            {
                void (*fn)(s32, s32) = mp_stream_state_level_us.unk_18;
                s32 a = mp_stream_state_level_us.callback;
                mp_stream_state_level_us.unk_18 = 0;
                mp_stream_state_level_us.callback = 0;
                fn(a, 0);
            }
        } else {
            s = mp_stream_state_level_us.read_status;
            if (s == 2) {
                mp_stream_state_level_us.read_status = 0;
                disc_read_start_mp_us(mp_stream_state_level_us.unk_14, mp_stream_state_level_us.lba, mp_stream_state_level_us.unk_10);
                if (mp_stream_state_level_us.read_status == 0) mp_stream_state_level_us.read_status = s;
            }
        }
    }
}
/* localdecomp:end func_L39_005C0100 */
