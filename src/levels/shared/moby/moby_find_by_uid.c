#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/moby/moby_find_by_uid.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} GameModeHandlerLeaveMoby;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} MenuDiscTableView;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    s32 v[12][3];
} OptionsButtonLabels;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockMenuRow;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} S_2EC760_0049E648;

/* declared by functions of L01_004A32E0.c, which this file was cut from */
extern void checkpoint_moby_patches_apply(void);

/* localdecomp:start func_L01_004A3A90 */
/* Ported from rac4-decomp/src/overlays/shared/L00_00665120.c. */
extern GameModeHandlerLeaveMoby *moby_array;
extern GameModeHandlerLeaveMoby *moby_array_end;
__asm__(".extern D_L01_001E001C, 16");
__asm__(".extern D_L01_001E0020, 16");
/* Returns the moby whose halfword at +0xB2 (probably its unique id) equals `uid`, or 0. The
   first argument is not used. */
u8 *moby_find_by_uid(s32 unused, s32 uid) {
    GameModeHandlerLeaveMoby *moby;
    for (moby = moby_array; moby != moby_array_end; moby++) {
        if (moby->fB2 == uid) {
            return (u8 *)moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_004A3A90 */

/* localdecomp:start func_L01_004A3AD0 */


extern u8 *moby_find_by_uid(s32 a, s32 b);
extern void copy_memory_aligned(void *dst, void *src, s32 size);

/* Applies a table of saved patches: each entry finds a moby by id and copies `size` bytes into
   it, or into its pvars when the entry's kind is not 1. Entries whose moby is gone are skipped. */
void moby_patches_apply(GuiLayoutTable *table) {
    s32 i;
    for (i = 0; i < table->count; i++) {
        GuiLayoutEntry *entry = &table->entries[i];
        u8 *moby = moby_find_by_uid(entry->arg0, entry->arg1);
        if (moby != 0) {
            u8 *target;
            if (entry->kind == 1) {
                target = (u8 *)entry->offset + (s32)moby;
            } else {
                target = (u8 *)entry->offset + *(s32 *)(moby + 104);
            }
            copy_memory_aligned(target, &entry->data, entry->size);
        }
    }
}
/* localdecomp:end func_L01_004A3AD0 */

/* localdecomp:start func_L01_004A3B88 */
extern u8 checkpoint_saved_moby_patches[];
extern void moby_patches_apply_004A3B88(void *a0);

/* Applies the moby patch table of the saved checkpoint (`checkpoint_saved_moby_patches`). */
void checkpoint_moby_patches_apply(void) {
    moby_patches_apply_004A3B88(checkpoint_saved_moby_patches);
}
/* localdecomp:end func_L01_004A3B88 */
