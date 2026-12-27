#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

void sound_disc_sync_us(s32);

/* localdecomp:start func_L39_00606D90 */
extern s32 D_001DA058_sda_00606D90 __attribute__((section(".sdata")));
extern u8 movie_read_error_message_mp_us[];
extern u8 movie_read_start_failed_message_mp_us[];
extern void mp_flush_cache_us(s32);
extern s32 mp_sce_cd_get_error_us(void);
extern void mp_printf_us(void *);
extern s32 sound_disc_read_us(s32, s32, s32, u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} MovieFileReadMpData;


/* Drives a two-phase sector transfer: on the first call starts a request through `sound_disc_read_us` and
 * sets a busy flag; on later calls polls it, and when finished advances arg0's offset field by
 * arg2/2048 sectors and returns the byte count (else 0). */
s32 movie_file_read_mp_us(MovieFileReadMpData *movie_file, s32 put, s32 arg2) {
    s32 ret = 0;
    u8 buf[3];
    if (D_001DA058_sda_00606D90 != 0) {
        mp_flush_cache_us(2);
        if (((s32 (*)(s32))sound_disc_sync_us)(1) == 0) {
            D_001DA058_sda_00606D90 = 0;
            if (mp_sce_cd_get_error_us() == 0) {
                movie_file->unk_08 += arg2 >> 11;
                ret = (arg2 >> 11) << 11;
            } else {
                mp_printf_us(movie_read_error_message_mp_us);
            }
        }
    } else {
        buf[0] = 100;
        buf[1] = 0;
        buf[2] = 0;
        sound_disc_sync_us(0);
        if (sound_disc_read_us(movie_file->unk_08, arg2 >> 11, put, buf) != 0) {
            D_001DA058_sda_00606D90 = 1;
        } else {
            mp_printf_us(movie_read_start_failed_message_mp_us);
        }
        ret = 0;
    }
    return ret;
}
/* localdecomp:end func_L39_00606D90 */
