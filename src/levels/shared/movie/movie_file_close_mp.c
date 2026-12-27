#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00609468 */
void sound_disc_sync(s32);
void sound_disc_break();

/* Closes the movie file: stops the disc read and waits for it. Returns 1. */
s32 movie_file_close_mp(void) {
    sound_disc_break();
    sound_disc_sync(0);
    return 1;
}
/* localdecomp:end func_L39_00609468 */

/* localdecomp:start func_L39_00609490 */
extern s32 D_001DA058_sda __attribute__((section(".sdata")));
extern u8 movie_read_error_message_mp[];
extern u8 movie_read_start_failed_message_mp[];
extern void mp_flush_cache(s32);
extern s32 mp_sce_cd_get_error(void);
extern void mp_printf(void *);
extern s32 sound_disc_read(s32, s32, s32, u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 lba;
} MovieFileCloseMpFile;


/* Reads the next part of the movie file without blocking. The first call starts a disc read; a
   later call returns the number of bytes read (whole 2048-byte sectors) once it has finished
   without error, and 0 until then. */
s32 movie_file_read_mp(MovieFileCloseMpFile *file, s32 dest, s32 size) {
    s32 bytes_read = 0;
    u8 read_mode[3];
    if (D_001DA058_sda != 0) {
        mp_flush_cache(2);
        if (((s32 (*)(s32))sound_disc_sync)(1) == 0) {
            D_001DA058_sda = 0;
            if (mp_sce_cd_get_error() == 0) {
                file->lba += size >> 11;
                bytes_read = (size >> 11) << 11;
            } else {
                mp_printf(movie_read_error_message_mp);
            }
        }
    } else {
        read_mode[0] = 100;
        read_mode[1] = 0;
        read_mode[2] = 0;
        sound_disc_sync(0);
        if (sound_disc_read(file->lba, size >> 11, dest, read_mode) != 0) {
            D_001DA058_sda = 1;
        } else {
            mp_printf(movie_read_start_failed_message_mp);
        }
        bytes_read = 0;
    }
    return bytes_read;
}
/* localdecomp:end func_L39_00609490 */
