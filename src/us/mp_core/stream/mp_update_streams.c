#include "common.h"
#include "names/us/mp_core.h"
#include "structs/audio_types.h"
#include "structs/system_types.h"

/* NTSC-U version of func_0028D160 (src/mp_core/stream/music.c): 12 -> 15; 250 -> 300; 350 -> 420 */

/* localdecomp:start func_U_0028D120 */
extern StreamStateUs mp_stream_state_us;
__asm__(".extern D_U_00241240_0028D160, 4");
__asm__(".extern D_U_00240598, 16");
__asm__(".extern D_U_00241241, 16");
__asm__(".extern D_U_00241240, 16");
extern u8 mp_stream_hidden_slot_us;
extern u8 mp_hidden_word_table_us;
extern u8 mp_hidden_word_spare_slot_us;
extern u8 D_U_00241240_0028D160;
typedef union {
    u32 w[2];
    u8 b[8];
} HiddenWordBytesUs;
extern s32 mp_music_first_track_us;
extern s32 mp_music_track_count_us;
extern f32 mp_stream_volume_primary_us;
extern f32 mp_stream_volume_secondary_us;
extern u32 mp_hidden_word_key_multiplier_us;
__asm__(".extern D_U_00244388, 16");
extern void func_U_0028CB38(s32, s32, s32);
extern s32 func_U_0027BD10(s32, s32);
extern void func_U_0028CC30(s32, s32, s32);
extern s32 func_U_002800C8(void *);
extern s32 func_U_0028CD30(s32, s32, s32, s32);
extern void func_U_0028C878(s32, s32, s32, void *, s32);
extern void func_U_0028CA40(s32, s32, s32);
extern void func_U_0028DDE8(s32, long);
extern void func_U_00193FF8(s32, s32, s32, s32, s32, s32, void *, long);
extern void func_U_00193FD8(s32, s32, s32, s32, s32, s32);
extern void func_U_00194978(s32);
extern s32 func_U_00194B28(s32);
extern s32 func_U_0028D938(s32, s32, s32);
extern int func_U_002942F0(unsigned int, int);
extern void func_U_0028CF10(StreamPollChannel *);
/* the hash helpers in the form of `mp_player_lookup_account_info`'s hide_006D9328: reveal reads a hidden word, hide stores one */
static __inline__ u32 reveal_0028D160(u8 *slot, s32 step) {
    HiddenWordBytesUs b;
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

        *d++ = (&mp_hidden_word_table_us)[m + o];
    }
    b.w[0] ^= (u32)q;
    v = b.w[1] ^ b.w[0];
    t = v >> 16;
    b.w[1] = ~(t | (v ^ t));
    return b.w[1];
}

/* Rotate the slot index on subsequent writes. */
static __inline__ void hide_0028D160(u8 *slot, u32 v, s32 step) {
    HiddenWordBytesUs b;
    u8 *q = slot;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*slot == 0) {
        *slot = D_U_00241240_0028D160 = mp_hidden_word_table_us + 1;
    } else {
        s32 t = *slot;
        *slot = mp_hidden_word_spare_slot_us;
        mp_hidden_word_spare_slot_us = t;
    }
    v = ~v;
    key = ((u32 *)&mp_hidden_word_table_us)[((u32)slot * mp_hidden_word_key_multiplier_us) % 8];
    k = ((u32)q - *q) & 7;
    b.w[0] = (u32)q ^ key;
    b.w[1] = ((v & 0xFFFF) | (v << 16)) ^ key;
    m = *q + 1;
    d = b.b;
    for (i = 0; i < step * 8; i += step) {
        s32 o = ((k + i) & 7) * 4;

        (&mp_hidden_word_table_us)[m + o] = *d++;
    }
}

/* Service all four playback channels and any pending disc read. Start queued voices, crossfade
   music and retry or complete reads. */
void mp_update_streams_us(void) {
    s16 s;
    if (mp_stream_state_us.unk_07 == 0) {
        if (!(mp_stream_state_us.ch[0].unk_0C & 0x8000) && !(mp_stream_state_us.ch[0].unk_0A & 0x8000)) {
            if (mp_stream_state_us.ch[0].old == 0 && (mp_stream_state_us.ch[0].unk_08 & 1) && mp_stream_state_us.track2 == -1) {
                func_U_0028CB38(mp_stream_state_us.ch[0].track, mp_stream_state_us.ch[0].unk_08, mp_stream_state_us.ch[0].volume);
            } else if ((mp_stream_state_us.ch[0].old != 0 && mp_stream_state_us.ch[0].old != -1 && mp_stream_state_us.ch[0].unk_0A == 8)
                       || ((mp_stream_state_us.ch[0].unk_08 & 1) && mp_stream_state_us.ch[0].unk_18 < 3000 && mp_stream_state_us.ch[0].unk_14 < 2)) {
                s32 r = func_U_0027BD10(1, mp_music_track_count_us - 2);
                func_U_0028CC30((mp_stream_state_us.ch[0].track - mp_music_first_track_us * 2 + r * 2) % (mp_music_track_count_us * 2) + mp_music_first_track_us * 2,
                                  mp_stream_state_us.ch[0].unk_08, mp_stream_state_us.ch[0].volume);
            }
        }
        if (func_U_002800C8(&mp_stream_state_us.unk_38)) {
            if (mp_stream_state_us.track2 != -1 && mp_stream_state_us.state == 0) {
                if (mp_stream_state_us.ch[0].track != mp_stream_state_us.track2) {
                  if (mp_stream_state_us.sound_index == -1) {
                    if (mp_stream_state_us.ch[0].unk_0A & 0x8000) {
                        mp_stream_state_us.state = 3;
                        mp_stream_state_us.ch[0].unk_0A = 5;
                    } else {
                        mp_stream_state_us.unk_34 = 15;
                        mp_stream_state_us.ch[3].unk_18 = 15;
                        mp_stream_state_us.state = 6;
                    }
                    mp_stream_state_us.unk_38 = 0x12C;
                } else if (func_U_0028CD30(mp_stream_state_us.track2, mp_stream_state_us.sound_index, mp_stream_state_us.ch[0].unk_08, mp_stream_state_us.ch[0].volume)) {
                    mp_stream_state_us.unk_38 = 0x1A4;
                  }
                } else {
                    mp_stream_state_us.track2 = -1;
                }
            }
        }
        if (mp_stream_state_us.track >= 0) {
            if (mp_stream_state_us.ch[2].old == 0) {
                func_U_0028C878(mp_stream_state_us.track, 0, mp_stream_state_us.moby, &mp_stream_state_us.ch[2], 0x400);
                mp_stream_state_us.moby = 0;
                mp_stream_state_us.track = -1;
            } else if (mp_stream_state_us.ch[2].unk_0A != 6 && mp_stream_state_us.ch[2].unk_0A != 7) {
                mp_stream_state_us.ch[2].unk_0A = 5;
            }
        }
        if (mp_stream_state_us.ch[0].unk_0A != 9 && mp_stream_state_us.ch[0].old != -1 && !(mp_stream_state_us.ch[0].unk_0C & 0x8000)
            && !(mp_stream_state_us.ch[0].unk_0A & 0x8000)
            && (mp_stream_state_us.sound_index == -1 || (!(mp_stream_state_us.ch[3].unk_0C & 0x8000) && !(mp_stream_state_us.ch[3].unk_0A & 0x8000)))) {
            switch (mp_stream_state_us.state) {
            case 6: {
                s32 old = mp_stream_state_us.ch[0].old;
                mp_stream_state_us.ch[0].old = -1;
                func_U_00193FF8(old, 5, mp_stream_state_us.ch[0].volume * mp_stream_state_us.ch[3].unk_18 / mp_stream_state_us.unk_34, 0, 0, 0,
                            func_U_0028DDE8, (long)&mp_stream_state_us.ch[0]);
                if (func_U_002800C8(&mp_stream_state_us.ch[3].unk_18)) {
                    mp_stream_state_us.state = 3;
                    mp_stream_state_us.ch[0].unk_0A = 5;
                }
                break;
            }
            case 2: {
                s32 n = mp_stream_state_us.ch[0].volume * (mp_stream_state_us.unk_34 - (mp_stream_state_us.unk_30 - mp_stream_state_us.ch[3].unk_18)) / mp_stream_state_us.unk_34;
                if (!(n > 0 && ((mp_stream_state_us.ch[3].unk_0A == 4 && mp_stream_state_us.ch[3].unk_10 != 0) || mp_stream_state_us.ch[3].old != 0)
                    && mp_stream_state_us.ch[0].old != 0)) {
                    mp_stream_state_us.state = 3;
                    mp_stream_state_us.ch[0].unk_0A = 5;
                } else if (mp_stream_state_us.ch[0].unk_0A != 9) {
                    s32 old = mp_stream_state_us.ch[0].old;
                    mp_stream_state_us.ch[0].old = -1;
                    func_U_00193FF8(old, 5, n, 0, 0, 0, func_U_0028DDE8, (long)&mp_stream_state_us.ch[0]);
                }
                break;
            }
            case 3:
                if (mp_stream_state_us.ch[0].unk_0A == 0) {
                    if (mp_stream_state_us.ch[3].unk_10 != 0 || mp_stream_state_us.ch[3].old == 0) {
                        func_U_0028CA40(mp_stream_state_us.track2, mp_stream_state_us.ch[0].unk_08, mp_stream_state_us.ch[0].volume);
                        mp_stream_state_us.track2 = -1;
                        mp_stream_state_us.state = 4;
                    }
                }
                break;
            case 4:
                if (mp_stream_state_us.ch[0].unk_0A == 3) {
                    if (mp_stream_state_us.ch[3].unk_18 < mp_stream_state_us.unk_34 || mp_stream_state_us.ch[3].unk_0A != 4
                        || (mp_stream_state_us.ch[3].unk_10 == 0 && mp_stream_state_us.ch[3].old == 0)) {
                        func_U_00194978(mp_stream_state_us.ch[0].old);
                        mp_stream_state_us.ch[0].unk_0A = 8;
                        mp_stream_state_us.state = 5;
                    }
                }
                break;
            case 5:
                if (mp_stream_state_us.ch[3].unk_0A != 4 || mp_stream_state_us.ch[3].unk_10 == 0) mp_stream_state_us.state = 0;
                break;
            }
        }
        {
            hide_0028D160(&mp_stream_hidden_slot_us, reveal_0028D160(&mp_stream_hidden_slot_us, 5), 5);
        }
        {
            s32 v;
            MpStreamChannel *c;
            c = &mp_stream_state_us.ch[0];
            v = (s32)(mp_stream_volume_primary_us * 1024.0f);
            if (c->unk_0A == 4 && c->old != -1)
                func_U_00193FD8(c->old, 1, v, 0, 0, 0);
            c = &mp_stream_state_us.ch[1];
            v = (s32)(mp_stream_volume_secondary_us * 1024.0f);
            if (c->unk_0A == 4 && c->old != -1 && c->slot != -1)
                func_U_002942F0(c->slot, v);
        }
        func_U_0028CF10((StreamPollChannel *)&mp_stream_state_us.ch[0]);
        func_U_0028CF10((StreamPollChannel *)&mp_stream_state_us.ch[3]);
        func_U_0028CF10((StreamPollChannel *)&mp_stream_state_us.ch[1]);
        func_U_0028CF10((StreamPollChannel *)&mp_stream_state_us.ch[2]);
        if (mp_stream_state_us.ch[2].unk_0A == 2 && mp_stream_state_us.ch[2].timer < 0) {
            if ((u16)(mp_stream_state_us.ch[1].unk_0A - 6) >= 2) mp_stream_state_us.ch[1].unk_0A = 5;
            if ((u16)(mp_stream_state_us.ch[2].unk_0A - 6) >= 2) mp_stream_state_us.ch[2].unk_0A = 5;
        } else {
            mp_stream_state_us.ch[2].timer--;
        }
        if (mp_stream_state_us.unk_06) {
            if (func_U_00194B28(1)) return;
            mp_stream_state_us.read_status = 0;
            mp_stream_state_us.unk_06 = 0;
            if (mp_stream_state_us.unk_18 == 0) return;
            {
                void (*fn)(s32, s32) = mp_stream_state_us.unk_18;
                s32 a = mp_stream_state_us.callback;
                mp_stream_state_us.unk_18 = 0;
                mp_stream_state_us.callback = 0;
                fn(a, 0);
            }
        } else {
            s = mp_stream_state_us.read_status;
            if (s == 2) {
                mp_stream_state_us.read_status = 0;
                func_U_0028D938(mp_stream_state_us.unk_14, mp_stream_state_us.lba, mp_stream_state_us.unk_10);
                if (mp_stream_state_us.read_status == 0) mp_stream_state_us.read_status = s;
            }
        }
    }
}
/* localdecomp:end func_U_0028D120 */
