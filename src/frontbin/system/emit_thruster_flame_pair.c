#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/emit_thruster_flame_pair.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/system_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


/* localdecomp:start func_003A6790 */
extern void emit_thruster_flame(void *, s32, s32);
/* Runs the flame emitter for the moby's points 1 and 2, without the special setting. */
void emit_thruster_flame_pair(void *moby) {
    emit_thruster_flame(moby, 1, 0);
    emit_thruster_flame(moby, 2, 0);
}
/* localdecomp:end func_003A6790 */

LINKER_REMNANT("asm/remnants", func_003A67D0);

/* localdecomp:start func_003A6808 */
extern CutscenePlayback cutscene_playback;
extern CutsceneChunkToc disc_toc;
extern s32 disc_read_start(s32, s32, s32);
extern s32 disc_read_update(s32);
/* Reads chunk number chunk of the current cutscene from disc into the compressed-data buffer and
   waits for it. Does nothing for an empty chunk; always returns 1. */
s32 read_cutscene_chunk(s32 chunk) {
    s32 slot = cutscene_playback.slot;
    s32 buffer = cutscene_playback.chunk_packed;
    s32 start_sector = disc_toc.e[slot].unk_00[chunk];
    s32 sector_count = disc_toc.e[slot].unk_00[chunk + 1] - start_sector;
    if (sector_count > 0) {
        disc_read_start(buffer, start_sector + disc_toc.unk_1284, sector_count);
        disc_read_update(0);
    }
    return 1;
}
/* localdecomp:end func_003A6808 */
