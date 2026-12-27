#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_006062A0 */
extern u8 D_L39_002DD5E0[];
extern u8 audio_dec_send_block_buffer_us[];
extern s32 sound_get_movie_nax_us(void);
extern void audio_dec_send_block_mp_us(void *obj, u8 *buf, s32 size, s32 off);

/* Copies buffered stream data in 0x100 byte blocks into a destination buffer for the object,
 * depending on its mode (1 or 2), and updates its position fields. */
void audio_dec_send_channels_mp_us(void *object) {
    struct AudioDecSendRecord *o = object;
    s32 t = 0;
    s32 next, i, count;
    u8 *src;
    u8 *dst;

    switch (o->object) {
    case 1:
        if (o->unk_3C < 0x1000)
            return;
        t = 0x1000 - o->unk_50;
        break;
    case 2:
        t = (sound_get_movie_nax_us() - o->unk_60) & 0xFFF;
        break;
    case 3:
        return;
    default:
        break;
    }
    while (t >= 0x100 && o->unk_3C >= o->unk_18 * 256) {
        next = t - 0x100;
        for (i = 0; i < o->unk_18; i++) {
            dst = audio_dec_send_block_buffer_us;
            count = 0;
            src = (u8 *)o->unk_34 + (o->unk_38 - o->unk_3C + o->unk_40) % o->unk_40;
            src += i * o->unk_1C;
            do {
                s32 k;
                for (k = 0; k < o->unk_1C; k++) {
                    *dst++ = *src++;
                    count++;
                }
                src += o->unk_1C * (o->unk_18 - 1);
            } while (count < 0x100);
            if (o->unk_60 + 0x100 == 0x1000)
                D_L39_002DD5E0[0x7FF1] = 3;
            if (o->unk_60 == 0) {
                u8 *p = D_L39_002DD5E0 + 0x7F00;
                p[1] = 6;
                p[0x11] = 2;
            }
            audio_dec_send_block_mp_us(o, audio_dec_send_block_buffer_us, 0x100, (i << 12) + o->unk_60);
        }
        t = next;
        o->unk_3C -= o->unk_18 * 256;
        o->unk_60 = (o->unk_60 + 0x100) % 0x1000;
        o->unk_50 += 0x100;
    }
}
/* localdecomp:end func_L39_006062A0 */
