#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005A3D98 */
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x670 - 0x650]; s32 f668; s32 f66C; } HudDiscToc;
extern HudDiscToc disc_toc_mp;
extern s32 *mp_level_chunk_buffer;
extern u8 mp_level_chunk_buffer_end[];
extern s32 disc_read_menu_mp();
/* Reads the level's chunk from disc into a page-rounded buffer just below `mp_level_chunk_buffer_end`; the
   buffer's first word, preset to 0x60, is the offset the data is read to. Returns 1. */
s32 func_L39_005A3D98(void) {
    HudDiscToc *toc = &disc_toc_mp;
    u32 bytes;
    s32 *chunk;
    bytes = ((toc->f66C << 11) + 0x1057) & 0xFFFFF000;
    chunk = (s32 *)((s32)((u32)mp_level_chunk_buffer_end - bytes) & -16);
    mp_level_chunk_buffer = chunk;
    *chunk = 0x60;
    disc_read_menu_mp((s32)mp_level_chunk_buffer + mp_level_chunk_buffer[0], toc->f668 + toc->f64C, toc->f66C);
    return 1;
}
/* localdecomp:end func_L39_005A3D98 */
