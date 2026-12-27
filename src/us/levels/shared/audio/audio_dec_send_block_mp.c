#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_00606078 */
extern void mp_flush_cache_us(s32);
extern s32 mp_sif_set_dma_us(s32 *, s32);
extern s32 mp_sif_dma_status_us(s32);
extern void sound_update_movie_adpcm_us(s32, s32);

/* Reads size bytes into buffer from the object's device by queuing a read job and busy-waiting
 * until it finishes, then calls `sound_update_movie_adpcm_us` with size and offset. */
void audio_dec_send_block_mp_us(struct AudioDecSendRecord *object, u8 *buffer, s32 size, s32 offset) {
    s32 descriptor[4];
    s32 job;
    mp_flush_cache_us(0);
    descriptor[0] = (s32)buffer;
    descriptor[1] = object->unk_48;
    descriptor[2] = size;
    descriptor[3] = 0;
    do {
        job = mp_sif_set_dma_us(descriptor, 1);
    } while (job == 0);
    while (mp_sif_dma_status_us(job) >= 0) {
    }
    sound_update_movie_adpcm_us(size, offset);
}
/* localdecomp:end func_L39_00606078 */
