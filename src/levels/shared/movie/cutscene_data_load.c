#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0042C740 */
typedef struct {
    s32 w0;
    s32 w4;
} SceneBlockEntry;

typedef struct {
    s32 a;
    s32 b;
} S_429998p;

typedef struct {
    u8 pad0[0x1284];
    s32 w1284;
    S_429998p e[1];
} S_429998t;

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u8 pad34[0x6C - 0x34];
    SceneBlockEntry *p6C;
    u8 pad70[0x90 - 0x70];
    u32 arr90[68];
} SceneLoadState;

extern S_429998t disc_toc;
extern SceneLoadState playing_scene;
extern void disc_read_start(SceneBlockEntry *a0, s32 a1, s32 a2);
extern void disc_read_update(s32 a0);
extern void fade_to_black(s32 a0);

/* Reads entry idx of the table at `disc_toc`+0x1288 into the buffer at cutscene state +0x6C,
   then fills up to 68 pointers at +0x90 to the blocks listed at its start. A nonzero a1 also
   waits for the read and starts a screen fade of that kind. */
void cutscene_data_load(s32 index, s32 fade) {
    SceneLoadState *cutscene;
    SceneBlockEntry *entry;
    s32 i;

    cutscene = &playing_scene;
    disc_read_start(cutscene->p6C, disc_toc.e[index].a + disc_toc.w1284, disc_toc.e[index].b);
    if (fade != 0) {
        disc_read_update(0);
        fade_to_black(fade);
    }
    cutscene->w30 = index;
    disc_read_update(1);
    entry = cutscene->p6C;
    for (i = 0; i < 68 && entry->w4 != 0; i++, entry++) {
        playing_scene.arr90[i] = (u32)((u8 *)playing_scene.p6C + (entry->w0 + 0x800));
    }
}
/* localdecomp:end func_L01_0042C740 */
