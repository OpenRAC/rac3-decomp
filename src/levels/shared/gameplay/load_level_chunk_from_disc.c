#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_005A3D98 */
extern struct DiscTocMp disc_toc_mp;
extern s32 *mp_level_chunk_buffer;
extern u8 mp_level_chunk_buffer_end[];
extern s32 disc_read_menu_mp();
/* Reads the level's chunk from disc into a page-rounded buffer just below `mp_level_chunk_buffer_end`; the
   buffer's first word, preset to 0x60, is the offset the data is read to. Returns 1. */
s32 load_level_chunk_from_disc(void) {
    struct DiscTocMp *toc = &disc_toc_mp;
    u32 bytes;
    s32 *chunk;
    bytes = ((toc->unk_674 << 11) + 0x1057) & 0xFFFFF000;
    chunk = (s32 *)((s32)(mp_level_chunk_buffer_end - bytes) & -16);
    mp_level_chunk_buffer = chunk;
    *chunk = 0x60;
    disc_read_menu_mp((s32)mp_level_chunk_buffer + mp_level_chunk_buffer[0], toc->unk_670 + toc->unk_64C, toc->unk_674);
    return 1;
}
/* localdecomp:end func_L39_005A3D98 */
