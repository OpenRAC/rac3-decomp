#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/globals_movie.h"
#include "structs/globals_save.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L01_0042C740 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
} SceneBlockEntry;




extern struct DiscToc disc_toc;
extern CutscenePlayback playing_scene;
extern void disc_read_start(SceneBlockEntry *a0, s32 a1, s32 a2);
extern void disc_read_update(s32 a0);
extern void fade_to_black(s32 a0);

/*
 * Reads entry idx of the table at `disc_toc`+0x1288 into the buffer at cutscene state +0x6C, then
 * fills up to 68 pointers to the blocks listed at its start. A nonzero a1 also waits for the read
 * and starts a screen fade of that kind.
 */
void cutscene_data_load(s32 index, s32 fade) {
    CutscenePlayback *cutscene;
    SceneBlockEntry *entry;
    s32 i;

    cutscene = &playing_scene;
    disc_read_start(cutscene->chunk_packed, disc_toc.unk_1288[index].unk_00 + disc_toc.base_1284, disc_toc.unk_1288[index].count);
    if (fade != 0) {
        disc_read_update(0);
        fade_to_black(fade);
    }
    cutscene->slot = index;
    disc_read_update(1);
    entry = cutscene->chunk_packed;
    for (i = 0; i < 68 && entry->unk_04 != 0; i++, entry++) {
        playing_scene.chunk_sources[i] = (u32)((u8 *)playing_scene.chunk_packed + (entry->unk_00 + 0x800));
    }
}
/* localdecomp:end func_L01_0042C740 */
