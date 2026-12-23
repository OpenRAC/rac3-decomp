#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_0028D160 (src/mp_core/stream/music.c): 12 -> 15; 250 -> 300; 350 -> 420 */

/* localdecomp:start func_U_0028D120 */
typedef struct { u32 f0; s16 f4; s16 f6; s16 f8; s16 fA; s16 fC; u8 fE[2]; } StreamChannelHeadUs;
typedef struct {
    u32 f0; s16 f4; s16 f6; s16 f8; s16 fA; s16 fC; s16 fE; s16 f10; s16 f12;
    s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24;
} StreamChannelUs;
typedef struct {
    u8 p0[4]; s16 h4; u8 b6; u8 b7; s32 w8; u8 pC[4]; s32 w10; s32 w14;
    void (*w18)(s32, s32); s32 w1C; u8 p20[4]; s32 w24; s32 w28; s16 h2C; u8 p2E[2];
    s32 w30; s32 w34; s32 w38; s16 h3C; s16 h3E; u8 p40[4];
    StreamChannelUs ch[4];
} StreamStateUs;
extern StreamStateUs mp_stream_state_us;
__asm__(".extern D_U_00241240_0028D160, 4");
__asm__(".extern D_U_00240598, 16");
__asm__(".extern D_U_00241241, 16");
__asm__(".extern D_U_00241240, 16");
extern u8 mp_stream_hidden_slot_us;
extern u8 mp_hidden_word_table_us;
extern u8 mp_hidden_word_spare_slot_us;
extern u8 D_U_00241240_0028D160;
typedef union { u32 w[2]; u8 b[8]; } HiddenWordBytesUs;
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
extern void func_U_0028CF10(StreamChannelHeadUs *);
/* the hash helpers in the form of func_L39_006D9328's hide_006D9328: reveal reads a hidden word, hide stores one */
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

void mp_update_streams_us(void) {
    s16 s;
    if (mp_stream_state_us.b7 == 0) {
        if (!(mp_stream_state_us.ch[0].fC & 0x8000) && !(mp_stream_state_us.ch[0].fA & 0x8000)) {
            if (mp_stream_state_us.ch[0].f0 == 0 && (mp_stream_state_us.ch[0].f8 & 1) && mp_stream_state_us.h3C == -1) {
                func_U_0028CB38(mp_stream_state_us.ch[0].f4, mp_stream_state_us.ch[0].f8, mp_stream_state_us.ch[0].f6);
            } else if ((mp_stream_state_us.ch[0].f0 != 0 && mp_stream_state_us.ch[0].f0 != -1 && mp_stream_state_us.ch[0].fA == 8)
                       || ((mp_stream_state_us.ch[0].f8 & 1) && mp_stream_state_us.ch[0].f18 < 3000 && mp_stream_state_us.ch[0].f14 < 2)) {
                s32 r = func_U_0027BD10(1, mp_music_track_count_us - 2);
                func_U_0028CC30((mp_stream_state_us.ch[0].f4 - mp_music_first_track_us * 2 + r * 2) % (mp_music_track_count_us * 2) + mp_music_first_track_us * 2,
                                  mp_stream_state_us.ch[0].f8, mp_stream_state_us.ch[0].f6);
            }
        }
        if (func_U_002800C8(&mp_stream_state_us.w38)) {
            if (mp_stream_state_us.h3C != -1 && mp_stream_state_us.h2C == 0) {
                if (mp_stream_state_us.ch[0].f4 != mp_stream_state_us.h3C) {
                  if (mp_stream_state_us.h3E == -1) {
                    if (mp_stream_state_us.ch[0].fA & 0x8000) {
                        mp_stream_state_us.h2C = 3;
                        mp_stream_state_us.ch[0].fA = 5;
                    } else {
                        mp_stream_state_us.w34 = 15;
                        mp_stream_state_us.ch[3].f18 = 15;
                        mp_stream_state_us.h2C = 6;
                    }
                    mp_stream_state_us.w38 = 0x12C;
                } else if (func_U_0028CD30(mp_stream_state_us.h3C, mp_stream_state_us.h3E, mp_stream_state_us.ch[0].f8, mp_stream_state_us.ch[0].f6)) {
                    mp_stream_state_us.w38 = 0x1A4;
                  }
                } else {
                    mp_stream_state_us.h3C = -1;
                }
            }
        }
        if (mp_stream_state_us.w24 >= 0) {
            if (mp_stream_state_us.ch[2].f0 == 0) {
                func_U_0028C878(mp_stream_state_us.w24, 0, mp_stream_state_us.w28, &mp_stream_state_us.ch[2], 0x400);
                mp_stream_state_us.w28 = 0;
                mp_stream_state_us.w24 = -1;
            } else if (mp_stream_state_us.ch[2].fA != 6 && mp_stream_state_us.ch[2].fA != 7) {
                mp_stream_state_us.ch[2].fA = 5;
            }
        }
        if (mp_stream_state_us.ch[0].fA != 9 && mp_stream_state_us.ch[0].f0 != -1 && !(mp_stream_state_us.ch[0].fC & 0x8000)
            && !(mp_stream_state_us.ch[0].fA & 0x8000)
            && (mp_stream_state_us.h3E == -1 || (!(mp_stream_state_us.ch[3].fC & 0x8000) && !(mp_stream_state_us.ch[3].fA & 0x8000)))) {
            switch (mp_stream_state_us.h2C) {
            case 6: {
                s32 old = mp_stream_state_us.ch[0].f0;
                mp_stream_state_us.ch[0].f0 = -1;
                func_U_00193FF8(old, 5, mp_stream_state_us.ch[0].f6 * mp_stream_state_us.ch[3].f18 / mp_stream_state_us.w34, 0, 0, 0,
                            func_U_0028DDE8, (long)&mp_stream_state_us.ch[0]);
                if (func_U_002800C8(&mp_stream_state_us.ch[3].f18)) {
                    mp_stream_state_us.h2C = 3;
                    mp_stream_state_us.ch[0].fA = 5;
                }
                break;
            }
            case 2: {
                s32 n = mp_stream_state_us.ch[0].f6 * (mp_stream_state_us.w34 - (mp_stream_state_us.w30 - mp_stream_state_us.ch[3].f18)) / mp_stream_state_us.w34;
                if (!(n > 0 && ((mp_stream_state_us.ch[3].fA == 4 && mp_stream_state_us.ch[3].f10 != 0) || mp_stream_state_us.ch[3].f0 != 0)
                    && mp_stream_state_us.ch[0].f0 != 0)) {
                    mp_stream_state_us.h2C = 3;
                    mp_stream_state_us.ch[0].fA = 5;
                } else if (mp_stream_state_us.ch[0].fA != 9) {
                    s32 old = mp_stream_state_us.ch[0].f0;
                    mp_stream_state_us.ch[0].f0 = -1;
                    func_U_00193FF8(old, 5, n, 0, 0, 0, func_U_0028DDE8, (long)&mp_stream_state_us.ch[0]);
                }
                break;
            }
            case 3:
                if (mp_stream_state_us.ch[0].fA == 0) {
                    if (mp_stream_state_us.ch[3].f10 != 0 || mp_stream_state_us.ch[3].f0 == 0) {
                        func_U_0028CA40(mp_stream_state_us.h3C, mp_stream_state_us.ch[0].f8, mp_stream_state_us.ch[0].f6);
                        mp_stream_state_us.h3C = -1;
                        mp_stream_state_us.h2C = 4;
                    }
                }
                break;
            case 4:
                if (mp_stream_state_us.ch[0].fA == 3) {
                    if (mp_stream_state_us.ch[3].f18 < mp_stream_state_us.w34 || mp_stream_state_us.ch[3].fA != 4
                        || (mp_stream_state_us.ch[3].f10 == 0 && mp_stream_state_us.ch[3].f0 == 0)) {
                        func_U_00194978(mp_stream_state_us.ch[0].f0);
                        mp_stream_state_us.ch[0].fA = 8;
                        mp_stream_state_us.h2C = 5;
                    }
                }
                break;
            case 5:
                if (mp_stream_state_us.ch[3].fA != 4 || mp_stream_state_us.ch[3].f10 == 0) mp_stream_state_us.h2C = 0;
                break;
            }
        }
        {
            hide_0028D160(&mp_stream_hidden_slot_us, reveal_0028D160(&mp_stream_hidden_slot_us, 5), 5);
        }
        {
            s32 v;
            StreamChannelUs *c;
            c = &mp_stream_state_us.ch[0];
            v = (s32)(mp_stream_volume_primary_us * 1024.0f);
            if (c->fA == 4 && c->f0 != -1)
                func_U_00193FD8(c->f0, 1, v, 0, 0, 0);
            c = &mp_stream_state_us.ch[1];
            v = (s32)(mp_stream_volume_secondary_us * 1024.0f);
            if (c->fA == 4 && c->f0 != -1 && c->f20 != -1)
                func_U_002942F0(c->f20, v);
        }
        func_U_0028CF10((StreamChannelHeadUs *)&mp_stream_state_us.ch[0]);
        func_U_0028CF10((StreamChannelHeadUs *)&mp_stream_state_us.ch[3]);
        func_U_0028CF10((StreamChannelHeadUs *)&mp_stream_state_us.ch[1]);
        func_U_0028CF10((StreamChannelHeadUs *)&mp_stream_state_us.ch[2]);
        if (mp_stream_state_us.ch[2].fA == 2 && mp_stream_state_us.ch[2].f24 < 0) {
            if ((u16)(mp_stream_state_us.ch[1].fA - 6) >= 2) mp_stream_state_us.ch[1].fA = 5;
            if ((u16)(mp_stream_state_us.ch[2].fA - 6) >= 2) mp_stream_state_us.ch[2].fA = 5;
        } else {
            mp_stream_state_us.ch[2].f24--;
        }
        if (mp_stream_state_us.b6) {
            if (func_U_00194B28(1)) return;
            mp_stream_state_us.h4 = 0;
            mp_stream_state_us.b6 = 0;
            if (mp_stream_state_us.w18 == 0) return;
            {
                void (*fn)(s32, s32) = mp_stream_state_us.w18;
                s32 a = mp_stream_state_us.w1C;
                mp_stream_state_us.w18 = 0;
                mp_stream_state_us.w1C = 0;
                fn(a, 0);
            }
        } else {
            s = mp_stream_state_us.h4;
            if (s == 2) {
                mp_stream_state_us.h4 = 0;
                func_U_0028D938(mp_stream_state_us.w14, mp_stream_state_us.w8, mp_stream_state_us.w10);
                if (mp_stream_state_us.h4 == 0) mp_stream_state_us.h4 = s;
            }
        }
    }
}
/* localdecomp:end func_U_0028D120 */
